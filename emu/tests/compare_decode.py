#!/usr/bin/env python3
"""Compare every objdump row, preserving unknown/data ambiguity.

Raw disassembly offsets are used as PCs: reference branch operands have no VMA
adjustment. JSONL contains every mismatch; inventory includes all mnemonics.
"""
import collections
import ctypes as C
import json
import re
from common import ROOT, EMU, BUILD

ROW = re.compile(r'^\s*([0-9a-fA-F]+):\s*((?:[0-9a-fA-F]{2}\s+)+)\s*(\S+)(?:\s+(.*))?$')

def rows(path):
    with path.open() as src:
        for line in src:
            m=ROW.match(line.rstrip())
            if m:
                yield int(m[1],16),bytes.fromhex(m[2]),m[3],(m[4] or '').split('!')[0].strip()

def normal(text):
    text=text.lower().split('!')[0].strip()
    # Symbol annotations and formatting are not semantic differences.
    text=re.sub(r'<[^>]*>','',text)
    for alias,index in [('ta',15),('p0',26),('p1',27),('fp',28),('gp',29),('lp',30),('sp',31)]:
        text=re.sub(r'\$'+alias+r'\b', '$r'+str(index),text)
    text=re.sub(r'(?<![\w])(-?0x[0-9a-f]+|-?\d+)',lambda m:str(int(m[0],16) if 'x' in m[0] else int(m[0])),text)
    return re.sub(r'[\s#]','',text)

def category(addr, raw, image):
    # Classification describes evidence, never proves unreachable data/code.
    if raw and all(x==0 for x in raw):return 'unknown_zero_padding_candidate'
    if raw and all(x==255 for x in raw):return 'unknown_ff_padding_candidate'
    window=image[max(0,addr-8):addr+16]
    if window and sum(32<=x<127 for x in window)*4>=len(window)*3:return 'unknown_printable_data_candidate'
    return 'unknown_ambiguous'

def compare():
    BUILD.mkdir(exist_ok=True)
    image=(ROOT/'work/gp50-v1.1.0/sec_62.bin').read_bytes()
    inventory=collections.Counter();categories=collections.Counter();counts=collections.Counter()
    library=None; decode=None
    decoded_names=set();matched_names=set();reference_names=set();unsupported_names=collections.Counter()
    header=EMU/'decode.h'
    if header.exists() and (EMU/'libnds32.so').exists():
        # ABI is checked against the actual header before binding.
        h=header.read_text()
        if not re.search(r'name\s*\[32\]',h) or not re.search(r'operands\s*\[160\]',h):
            raise RuntimeError('decode.h ABI changed; update test binding')
        class Decoded(C.Structure):
            _fields_=[('name',C.c_char*32),('operands',C.c_char*160),('size',C.c_uint),('opcode',C.c_uint32)]
        library=C.CDLL(str(EMU/'libnds32.so'))
        # Bind the signature verified against decode.h.
        decode=bind_decoder(library,h,Decoded)
    with (BUILD/'decode-mismatches.jsonl').open('w') as out:
        for addr,raw,name,operands in rows(ROOT/'work/gp50-v1.1.0/sec_62.dis'):
            counts['rows']+=1;inventory[name]+=1
            if image[addr:addr+len(raw)]!=raw:counts['reference_byte_mismatches']+=1
            unknown=name=='*unknown*' or name.startswith('.')
            categories[category(addr,raw,image) if unknown else 'objdump_decodable_not_proven_code']+=1
            if decode is None:counts['uncovered']+=1;continue
            actual=decode(addr,raw)
            if unknown:
                counts['unknown_rows']+=1
                counts['unknown_decoder_accepts' if actual[0] else 'unknown_decoder_rejects']+=1
                continue
            counts['compared']+=1
            reference_names.add(name)
            if actual[3]==-1:
                counts['unsupported']+=1;unsupported_names[name]+=1
            elif actual[3]==0:
                counts['invalid']+=1
            else:
                decoded_names.add(actual[0])
            reasons=[]
            if actual[0]!=name:reasons.append('mnemonic')
            if normal(actual[1])!=normal(operands):reasons.append('operands')
            if actual[2]!=len(raw):reasons.append('size')
            if reasons:
                counts['failed']+=1
                if actual[3]>0:counts['divergent']+=1
                for reason in reasons:counts[reason+'_mismatches']+=1
                out.write(json.dumps({'offset':addr,'bytes':raw.hex(),'expected':[name,operands,len(raw)],'actual':actual,'reasons':reasons})+'\n')
            else:
                counts['passed']+=1;matched_names.add(name)
    (BUILD/'inventory.json').write_text(json.dumps({'mnemonics':dict(sorted(inventory.items())),'classification':dict(categories)},indent=2))
    for key in ['passed','failed','uncovered']:counts[key]+=0
    for key in ['unsupported','invalid','divergent']:counts[key]+=0
    counts['reference_mnemonics']=len(reference_names)
    counts['decoded_mnemonics']=len(decoded_names)
    counts['matched_mnemonics']=len(matched_names)
    (BUILD/'decode-mnemonic-coverage.json').write_text(json.dumps({'reference':sorted(reference_names),'decoded':sorted(decoded_names),'matched':sorted(matched_names),'unsupported':dict(unsupported_names)},indent=2))
    counts['inventory_mnemonics']=len(inventory)
    counts.update(categories)
    (BUILD/'decode-report.json').write_text(json.dumps(dict(counts),indent=2))
    return dict(counts)

def bind_decoder(library,header,Decoded):
    fn=library.nds32_decode
    fn.argtypes=[C.c_uint32,C.POINTER(C.c_uint8),C.c_size_t,C.POINTER(Decoded)]
    fn.restype=C.c_int
    def decode(pc,raw):
        buf=(C.c_uint8*len(raw)).from_buffer_copy(raw)
        result=Decoded()
        status=fn(pc,buf,len(raw),C.byref(result))
        name=result.name.decode(errors='replace') if status>0 else ''
        return [name,result.operands.decode(errors='replace'),int(result.size),status]
    return decode

if __name__=='__main__':print(json.dumps(compare(),sort_keys=True))
