"""Bounded child processes; all generated artifacts stay beside these tests."""
import os
import signal
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
EMU = HERE.parent
ROOT = EMU.parent
BUILD = HERE / 'build'
_NDS32_BIN = os.environ.get('NDS32_BIN', '')   # folder of the Andes toolchain; empty = PATH
PREFIX = os.environ.get('ANDES_PREFIX', (_NDS32_BIN + '/' if _NDS32_BIN else '') + 'nds32le-elf-')

def tool(name):
    return str(PREFIX) + name

def command(argv, timeout=30):
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')
    env.pop('LD_PRELOAD', None)
    with subprocess.Popen(list(map(str, argv)), cwd=HERE, env=env,
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                          start_new_session=True) as proc:
        try:
            out, err = proc.communicate(timeout=timeout)
            timed_out = False
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGKILL)
            out, err = proc.communicate()
            timed_out = True
    return {'returncode': proc.returncode, 'timeout': int(timed_out),
            'stdout': out.decode(errors='replace'), 'stderr': err.decode(errors='replace')}

def checked(argv, timeout=30):
    result = command(argv, timeout)
    if result['timeout'] or result['returncode']:
        raise RuntimeError(str(argv) + ': ' + str(result))
    return result['stdout']
