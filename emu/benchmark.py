"""Measure C execution-loop throughput, without Python work per instruction."""
import json
from pathlib import Path
from time import perf_counter
from nds32 import CPU
count=5000000
with CPU() as cpu:
    cpu.map(0x10000,2,rom=True,data=bytes.fromhex('d500'))
    cpu.pc=0x10000
    begin=perf_counter()
    cpu.run(count)
    elapsed=perf_counter()-begin
    result={'instructions':cpu.instructions,'seconds':elapsed,'million_instructions_per_second':cpu.instructions/elapsed/1e6,'status':cpu.status,'trace':False,'workload':'j8 self-loop, one ROM region, no hooks'}
Path(__file__).with_name('benchmark-report.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result))
assert result['instructions']==count and result['status']==CPU.OK
