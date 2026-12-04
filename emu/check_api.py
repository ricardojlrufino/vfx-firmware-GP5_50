"""Independent public-API checks; all writes stay below emu/."""
import json
from pathlib import Path
from nds32 import CPU

results = []
def test(name, fn):
    try:
        fn()
        results.append({'name':name, 'status':'passed'})
    except Exception as error:
        results.append({'name':name, 'status':'failed', 'error':str(error)})
def equal(a,b):
    assert a == b, (a,b)
def memory():
    with CPU() as c:
        c.map(0x1000,64)
        c.write(0x1001,4,0x89abcdef)
        equal(c.read_bytes(0x1001,4),bytes.fromhex('efcdab89'))
        equal(c.read(0x1002,2),0xabcd)
def overlap():
    with CPU() as c:
        c.map(0x1000,64)
        try: c.map(0x103f,2)
        except ValueError: return
        raise AssertionError('overlap accepted')
def rom():
    with CPU() as c:
        c.map(0x1000,4,True,b'abcd')
        c.write(0x1000,1,0)
        equal(c.status,CPU.MEMORY)
        equal(c.read_bytes(0x1000,4),b'abcd')
def fault():
    with CPU() as c:
        c.read(0xffffffff,4)
        equal(c.status,CPU.MEMORY)
        assert 'ffffffff' in c.error
def mmio():
    with CPU() as c:
        calls=[]
        c.map_mmio(0x40010000,64,lambda a,s:0x42,lambda a,s,v:calls.append((a,s,v)))
        equal(c.read(0x40010004,4),0x42)
        c.write(0x40010004,4,0x123)
        equal(calls,[(0x40010004,4,0x123)])
def mmio_width():
    with CPU() as c:
        calls=[]
        c.map_mmio(0x40010000,64,lambda a,s:0xffffffff,lambda a,s,v:calls.append(v))
        equal(c.read(0x40010000,1),255)
        equal(c.read(0x40010000,2),65535)
        c.write(0x40010000,1,0x1234)
        equal(calls,[0x34])
def hook():
    with CPU() as c:
        c.pc=0x1000;c.r[30]=0x2000
        c.hook(0x1000,lambda cpu:cpu.r.__setitem__(0,123))
        equal(c.step(),CPU.OK);equal(c.pc,0x2000);equal(c.r[0],123);equal(c.instructions,1)
def redirect():
    with CPU() as c:
        c.pc=0x1000;c.r[30]=0x2000
        c.hook(0x1000,lambda cpu:setattr(cpu,'pc',0x3000))
        c.step();equal(c.pc,0x3000)
def budget():
    with CPU() as c:
        c.map(0x1000,2,True,bytes.fromhex('d500'));c.pc=0x1000
        equal(c.run(10000),CPU.OK);equal(c.instructions,10000);equal(c.pc,0x1000)
def stop():
    with CPU() as c:
        c.pc=0x1000;c.stop(0x1000)
        equal(c.run(1),CPU.STOP);equal(c.instructions,0)
def unknown():
    with CPU() as c:
        c.map(0x1000,2,True,bytes.fromhex('ff00'));c.pc=0x1000
        equal(c.step(),CPU.UNKNOWN);equal(c.pc,0x1000);equal(c.instructions,0)
        assert 'ff 00' in c.error
def trace():
    with CPU() as c:
        c.map(0x1000,2,True,bytes.fromhex('8401'));c.pc=0x1000
        events=[];c.trace(lambda *args:events.append(args));c.step()
        equal(events,[(0x1000,0x8401,'movi55')]);equal(c.r[0],1)
def irq():
    with CPU() as c:
        equal(c.raise_irq(3),CPU.IRQ_UNSUPPORTED);equal(c.irq_pending,8)
def callback_error():
    with CPU() as c:
        def bad(cpu): raise RuntimeError('callback test')
        c.pc=0x1000;c.hook(0x1000,bad)
        try: c.step()
        except RuntimeError as error: equal(str(error),'callback test');return
        raise AssertionError('callback exception swallowed')
def fetch_boundary():
    with CPU() as c:
        c.map(0x1000,2,True,bytes.fromhex('8401'));c.pc=0x1000
        equal(c.step(),CPU.OK);equal(c.pc,0x1002)
        equal(c.step(),CPU.MEMORY)
def fpu_state():
    with CPU() as c:
        c.fd[31]=0x400921fb54442d18;c.sr[1023]=0xdeadbeef
        equal(c.fd[31],0x400921fb54442d18);equal(c.sr[1023],0xdeadbeef)
for fn in (memory,overlap,rom,fault,mmio,mmio_width,hook,redirect,budget,stop,unknown,trace,irq,callback_error,fetch_boundary,fpu_state):test(fn.__name__,fn)
report={'passed':sum(x['status']=='passed' for x in results),'failed':sum(x['status']=='failed' for x in results),'tests':results}
Path(__file__).with_name('api-report.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
raise SystemExit(bool(report['failed']))
