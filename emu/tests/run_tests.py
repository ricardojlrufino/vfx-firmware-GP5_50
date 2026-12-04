#!/usr/bin/env python3
"""Differential Andes tests. stdout and report.json contain numeric JSON summaries."""
import argparse
import importlib.util
import json
import re
import struct
import sys
from common import HERE, EMU, ROOT, BUILD, tool, command, checked

ALIASES = {'ta':15,'p0':26,'p1':27,'fp':28,'gp':29,'lp':30,'sp':31}

def snapshot(text):
    regs = {}
    for label, value in re.findall(r'(?<![\w])((?:r\d+)|(?:\d{2})|ta|p0|p1|fp|gp|lp|sp)\s+([0-9a-fA-F]{8})\b', text):
        index = ALIASES[label] if label in ALIASES else int(label.lstrip('r'))
        if index < 32: regs[index] = int(value, 16)
    pc = re.search(r'^pc\s+([0-9a-fA-F]{8})', text, re.M)
    if len(regs) != 32 or not pc:
        raise ValueError('simulator did not provide complete register snapshot')
    return [regs[i] for i in range(32)], int(pc[1],16)

def symbols(elf):
    return {m[2]:int(m[1],16) for m in re.finditer(r'^([0-9a-fA-F]+)\s+\w\s+(\S+)$', checked([tool('nm'),elf]),re.M)}

def segments(elf):
    data=elf.read_bytes()
    if data[:6] != b'\x7fELF\x01\x01': raise ValueError('expected ELF32 little endian')
    phoff=struct.unpack_from('<I',data,28)[0]
    entsize,count=struct.unpack_from('<HH',data,42)
    for i in range(count):
        kind,off,vaddr,_,filesz,memsz,_,_=struct.unpack_from('<8I',data,phoff+i*entsize)
        if kind==1 and memsz: yield vaddr,memsz,data[off:off+filesz]

def load_cpu(elf, CPU):
    cpu=CPU()
    # One flat arena includes stack and every ELF load segment; avoids overlap maps.
    parts=list(segments(elf)); lo=min(p[0] for p in parts); hi=max(p[0]+p[1] for p in parts)
    image=bytearray(hi-lo)
    for addr,_,data in parts: image[addr-lo:addr-lo+len(data)]=data
    cpu.map(lo,hi-lo,data=bytes(image));cpu.pc=symbols(elf)['_start']
    return cpu

def build(name):
    fixture=HERE/'fixtures'/name
    elf=BUILD/(name+'.elf')
    if fixture.suffix=='.S':
        obj=BUILD/(name+'.o')
        flags=['-mfpu-dp-ext'] if name=='hard_double.S' else []
        checked([tool('as'),*flags,'-o',obj,fixture])
        checked([tool('ld'),'-Ttext=0x10000','-e','_start','-o',elf,obj])
    else:
        checked([tool('gcc'),'-O1','-g','-fno-builtin','-fno-common','-nostartfiles',
                 '-Wl,-Ttext=0x10000','-Wl,-e,_start',HERE/'fixtures/start.S',fixture,'-o',elf])
    return elf

def differential(name, CPU, timeout):
    elf=build(name);sym=symbols(elf)
    ref=command([tool('run'),'--watch-cycles-int','2000000',elf],timeout)
    (BUILD/(name+'.simulator.txt')).write_text(ref['stdout']+ref['stderr'])
    if ref['timeout']: raise RuntimeError('reference simulator timeout')
    regs,pc=snapshot(ref['stdout']+ref['stderr'])
    if pc != sym['test_done']:
        return {'passed':0,'failed':0,'uncovered':1,'reference_trap_pc':pc,'expected_pc':sym['test_done']}
    (BUILD/(name+'.reference.json')).write_text(json.dumps({'pc':pc,'registers':regs,'result_words':regs[8:20]},indent=2))
    expected_mem=b''.join(struct.pack('<I',regs[i]) for i in range(8,20))
    if CPU is None: return {'passed':0,'failed':0,'uncovered':1,'reference_validated':1}
    cpu=load_cpu(elf,CPU);cpu.stop(sym['test_done']);cpu.run(2000000)
    actual=[int(x) for x in cpu.r]
    differences=[i for i in range(32) if actual[i]!=regs[i]]
    mem=bytes(cpu.read(sym['result']+i,1) for i in range(48))
    badmem=sum(a!=b for a,b in zip(mem,expected_mem))
    passed=int(cpu.pc==pc and not differences and not badmem)
    detail={'passed':passed,'failed':1-passed,'uncovered':0,'registers_compared':32,
            'register_mismatches':len(differences),'memory_bytes_compared':48,
            'memory_byte_mismatches':badmem,'pc':int(cpu.pc),'expected_pc':pc,
            'instructions':int(cpu.instructions),'status':int(cpu.status)}
    (BUILD/(name+'.comparison.json')).write_text(json.dumps({'summary':detail,'reference_registers':regs,'actual_registers':actual,'mismatched_registers':differences},indent=2))
    return detail

def smoke(CPU):
    if CPU is None:return {'passed':0,'failed':0,'uncovered':1}
    data=(ROOT/'work/gp50-v1.1.0/sec_62.bin').read_bytes()
    cpu=CPU();cpu.map(0x10000,len(data),rom=True,data=data);cpu.map(0x20000000,0x20000)
    dest=0x20001001; sentinel=0x2001f000
    for i in range(66):cpu.write(dest-1+i,1,0xa5)
    cpu.r[0]=dest;cpu.r[1]=0x3c;cpu.r[2]=64;cpu.r[30]=sentinel;cpu.r[31]=0x2001e000
    cpu.pc=0xd0c6c;cpu.stop(sentinel);cpu.run(100000)
    mismatches=sum(cpu.read(dest+i,1)!=0x3c for i in range(64))
    guards=int(cpu.read(dest-1,1)!=0xa5)+int(cpu.read(dest+64,1)!=0xa5)
    ok=int(cpu.pc==sentinel and cpu.r[0]==dest and not mismatches and not guards)
    return {'passed':ok,'failed':1-ok,'uncovered':0,'memory_bytes_compared':66,'memory_byte_mismatches':mismatches+guards,'pc':int(cpu.pc),'status':int(cpu.status)}

def snprintf_smoke(CPU):
    cases=[('literal',16,b'GP50',[],b'GP50'),
           ('truncated',4,b'GP50',[],b'GP50'),
           ('zero',0,b'GP50',[],b'GP50'),
           ('signed',64,b'%d',[-123],b'-123'),
           ('unsigned_hex',64,b'%u %x',[123,0xabcd],b'123 abcd'),
           ('string',64,b'%s',[0x20003000],b'hello')]
    if CPU is None:return {'passed':0,'failed':0,'uncovered':len(cases)}
    data=(ROOT/'work/gp50-v1.1.0/sec_62.bin').read_bytes()
    passed=0;details=[]
    for name,size,format_bytes,args,full in cases:
        with CPU() as cpu:
            cpu.map(0x10000,len(data),rom=True,data=data);cpu.map(0x20000000,0x20000)
            dest=0x20001000;fmt=0x20002000;sentinel=0x2001f000
            cpu.write_bytes(fmt,format_bytes+b'\0');cpu.write_bytes(0x20003000,b'hello\0')
            for i,value in enumerate(args):cpu.write(0x2001e000+4*i,4,value)
            for i in range(66):cpu.write(dest-1+i,1,0xa5)
            cpu.r[29]=0x20010000;cpu.r[0]=dest;cpu.r[1]=size;cpu.r[2]=fmt;cpu.r[30]=sentinel;cpu.r[31]=0x2001e000
            cpu.pc=0xd0d3c;cpu.stop(sentinel);cpu.run(200000)
            expected=(full[:size-1]+b'\0') if size else b''
            mismatch=sum(cpu.read(dest+i,1)!=value for i,value in enumerate(expected))
            mismatch+=int(cpu.read(dest-1,1)!=0xa5)+int(cpu.read(dest+len(expected),1)!=0xa5)
            ok=int(cpu.pc==sentinel and cpu.r[0]==len(full) and mismatch==0);passed+=ok
            details.append({'name':name,'size':size,'passed':ok,'pc':cpu.pc,'status':cpu.status,'return':int(cpu.r[0]),'memory_mismatches':mismatch})
    (BUILD/'snprintf-details.json').write_text(json.dumps(details,indent=2))
    return {'passed':passed,'failed':len(cases)-passed,'uncovered':0}

def api_checks(timeout):
    result=command([sys.executable,EMU/'check_api.py'],timeout)
    (BUILD/'api-subprocess.txt').write_text(result['stdout']+result['stderr'])
    if result['timeout']:raise RuntimeError('API test timeout')
    # Consume this invocation's stdout, never a stale api-report.json.
    data=json.loads(result['stdout'])
    if result['returncode'] not in (0,1):raise RuntimeError('API test subprocess failed')
    return {'passed':data['passed'],'failed':data['failed'],'uncovered':0}

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--reference-only',action='store_true');parser.add_argument('--timeout',type=float,default=20);parser.add_argument('--skip-decode',action='store_true');args=parser.parse_args()
    BUILD.mkdir(exist_ok=True)
    CPU=None;errors={};report={}
    if not args.reference_only:
        try:
            sys.path.insert(0,str(EMU));from nds32 import CPU
        except Exception as exc:errors['wrapper']=str(exc)
    for name in ['arithmetic.c','loops.c','memory.c','double.c','special.S','unaligned.c','compact.S','push_layout.S','fpu_moves.S','reg4.S','gp_signed.S','compact_bits.S','hard_double.S']:
        try:report[name]=differential(name,CPU,args.timeout)
        except Exception as exc:
            report[name]={'passed':0,'failed':1,'uncovered':0};errors[name]=str(exc)
    try:report['firmware_memset']=smoke(CPU)
    except Exception as exc:report['firmware_memset']={'passed':0,'failed':1,'uncovered':0};errors['firmware_memset']=str(exc)
    if not args.skip_decode:
        try:
            from compare_decode import compare
            report['decode']=compare()
        except Exception as exc:report['decode']={'passed':0,'failed':1,'uncovered':0};errors['decode']=str(exc)
    try:report['firmware_snprintf']=snprintf_smoke(CPU)
    except Exception as exc:report['firmware_snprintf']={'passed':0,'failed':1,'uncovered':0};errors['firmware_snprintf']=str(exc)
    if not args.reference_only:
        try:report['api']=api_checks(args.timeout)
        except Exception as exc:report['api']={'passed':0,'failed':1,'uncovered':0};errors['api']=str(exc)
    totals={key:sum(v.get(key,0) for v in report.values()) for key in ['passed','failed','uncovered']}
    result={'totals':totals,'tests':report}
    (BUILD/'errors.json').write_text(json.dumps(errors,indent=2))
    (BUILD/'report.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,sort_keys=True))
    return int(bool(totals['failed'] or (totals['uncovered'] and not args.reference_only)))
if __name__=='__main__':sys.exit(main())
