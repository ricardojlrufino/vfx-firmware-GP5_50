"""ctypes interface to libnds32; run `make -C emu` first."""
import ctypes as C
from pathlib import Path

class _State(C.Structure):
    _fields_ = [('r', C.c_uint32 * 32), ('pc', C.c_uint32),
                ('sr', C.c_uint32 * 1024), ('fd', C.c_uint64 * 32),
                ('instructions', C.c_uint64), ('status', C.c_int),
                ('stop_address', C.c_uint32), ('irq_pending', C.c_uint32),
                ('vector_base', C.c_uint32), ('stop_enabled', C.c_int),
                ('trace', C.c_void_p), ('trace_user', C.c_void_p),
                ('regions', C.c_void_p), ('hooks', C.c_void_p),
                ('error', C.c_char * 192), ('fcsr', C.c_uint32),
                ('usr', C.c_uint32 * 1024), ('irq_delivery', C.c_int)]
_P = C.POINTER(_State)
_READ = C.CFUNCTYPE(C.c_uint32, C.c_void_p, C.c_uint32, C.c_uint)
_WRITE = C.CFUNCTYPE(None, C.c_void_p, C.c_uint32, C.c_uint, C.c_uint32)
_HOOK = C.CFUNCTYPE(None, _P, C.c_void_p)
_TRACE = C.CFUNCTYPE(None, C.c_void_p, C.c_uint32, C.c_uint32, C.c_char_p)
_lib = C.CDLL(str(Path(__file__).with_name('libnds32.so')))
def _bind(name, args, result):
    f = getattr(_lib, 'nds32_' + name)
    f.argtypes, f.restype = args, result
    return f
_create = _bind('create', [], _P)
_destroy = _bind('destroy', [_P], None)
_map = _bind('map', [_P, C.c_uint32, C.c_size_t, C.c_int, C.c_void_p], C.c_int)
_mmio = _bind('map_mmio', [_P, C.c_uint32, C.c_size_t, _READ, _WRITE, C.c_void_p], C.c_int)
_read = _bind('read', [_P, C.c_uint32, C.c_uint], C.c_uint32)
_write = _bind('write', [_P, C.c_uint32, C.c_uint, C.c_uint32], None)
_rblock = _bind('read_block', [_P, C.c_uint32, C.c_void_p, C.c_size_t], C.c_int)
_wblock = _bind('write_block', [_P, C.c_uint32, C.c_void_p, C.c_size_t], C.c_int)
_hook = _bind('add_hook', [_P, C.c_uint32, _HOOK, C.c_void_p], C.c_int)
_stop = _bind('set_stop', [_P, C.c_uint32, C.c_int], None)
_trace = _bind('set_trace', [_P, _TRACE, C.c_void_p], None)
_step = _bind('step', [_P], C.c_int)
_run = _bind('run', [_P, C.c_uint64], C.c_int)
_irq = _bind('raise_irq', [_P, C.c_uint], C.c_int)
_enable_irq = _bind('enable_irq', [_P, C.c_int], None)
_clear_irq = _bind('clear_irq', [_P, C.c_uint], None)

class Decoded(C.Structure):
    _fields_ = [('name', C.c_char * 32), ('operands', C.c_char * 160),
                ('size', C.c_uint), ('opcode', C.c_uint32)]
_decode = _bind('decode', [C.c_uint32, C.c_void_p, C.c_size_t, C.POINTER(Decoded)], C.c_int)
def decode(pc, data):
    """Decode bytes independently of CPU state; unsupported is explicit."""
    data = bytes(data)
    out = Decoded()
    result = _decode(pc, C.create_string_buffer(data), len(data), C.byref(out))
    return {'supported': result > 0, 'result': result,
            'mnemonic': out.name.decode(), 'operands': out.operands.decode(),
            'size': out.size, 'opcode': out.opcode}

class CPU:
    OK, STOP, UNKNOWN, MEMORY, IRQ_UNSUPPORTED, ARITHMETIC, WFI = range(7)
    def __init__(self):
        self._p = _create()
        if not self._p:
            raise MemoryError('nds32_create')
        self._callbacks = []
        self._callback_error = None
    def close(self):
        if self._p:
            _destroy(self._p)
            self._p = None
            self._callbacks.clear()
    def __enter__(self):
        return self
    def __exit__(self, *args):
        self.close()
    def __del__(self):
        self.close()
    @property
    def r(self):
        return self._p.contents.r
    @property
    def sr(self):
        return self._p.contents.sr
    @property
    def fd(self):
        return self._p.contents.fd
    @property
    def pc(self):
        return self._p.contents.pc
    @pc.setter
    def pc(self, value):
        self._p.contents.pc = value
    @property
    def status(self):
        return self._p.contents.status
    @status.setter
    def status(self, value):
        self._p.contents.status = value
    @property
    def fcsr(self):
        return self._p.contents.fcsr
    @fcsr.setter
    def fcsr(self, value):
        self._p.contents.fcsr = value
    @property
    def instructions(self):
        return self._p.contents.instructions
    @property
    def error(self):
        return self._p.contents.error.decode()
    @property
    def irq_pending(self):
        return self._p.contents.irq_pending
    @property
    def vector_base(self):
        return self._p.contents.vector_base
    @vector_base.setter
    def vector_base(self, value):
        self._p.contents.vector_base = value
    def map(self, addr, size=None, rom=False, data=None):
        if isinstance(size, (bytes, bytearray)) and data is None:
            data, size = bytes(size), len(size)
        if size is None:
            size = len(data)
        if data is not None:
            if len(data) > size:
                raise ValueError('initial data exceeds region')
            buf = C.create_string_buffer(bytes(data).ljust(size, b'\0'), size)
        else:
            buf = None
        if _map(self._p, addr, size, rom, buf):
            raise ValueError('invalid/overlapping region or allocation failure')
    def _guard(self, fn, fallback=0):
        def callback(*args):
            try:
                return fn(*args)
            except BaseException as error:
                self._callback_error = error
                self.status = self.MEMORY
                return fallback
        return callback
    def _check_callback(self):
        if self._callback_error:
            error, self._callback_error = self._callback_error, None
            raise error
    def map_mmio(self, addr, size, read=None, write=None):
        def missing(*args):
            raise RuntimeError('missing MMIO callback')
        rd = _READ(self._guard(lambda _, a, s: (read or missing)(a, s)))
        wr = _WRITE(self._guard(lambda _, a, s, v: (write or missing)(a, s, v)))
        if _mmio(self._p, addr, size, rd, wr, None):
            raise ValueError('invalid/overlapping MMIO region')
        self._callbacks.extend((rd, wr))
    def read(self, addr, size=4):
        v = _read(self._p, addr, size)
        self._check_callback()
        return v
    def write(self, addr, size, value):
        _write(self._p, addr, size, value)
        self._check_callback()
    def read_bytes(self, addr, size):
        buf = C.create_string_buffer(size)
        rc = _rblock(self._p, addr, buf, size)
        self._check_callback()
        if rc:
            raise MemoryError(self.error)
        return buf.raw
    def write_bytes(self, addr, data):
        data = bytes(data)
        rc = _wblock(self._p, addr, C.create_string_buffer(data, len(data)), len(data))
        self._check_callback()
        if rc:
            raise MemoryError(self.error)
    def hook(self, addr, fn):
        cb = _HOOK(self._guard(lambda *_: fn(self)))
        if _hook(self._p, addr, cb, None):
            raise MemoryError('hook allocation')
        self._callbacks.append(cb)
    def stop(self, addr, enabled=True):
        _stop(self._p, addr, enabled)
    def trace(self, fn=None):
        cb = _TRACE(self._guard(lambda _, pc, op, name: fn(pc, op, name.decode()))) if fn else _TRACE()
        _trace(self._p, cb, None)
        self._callbacks.append(cb)
    def step(self):
        result = _step(self._p)
        self._check_callback()
        return result
    def run(self, max_instr):
        if max_instr < 0:
            raise ValueError('negative instruction budget')
        result = _run(self._p, max_instr)
        self._check_callback()
        return result
    def raise_irq(self, number):
        if not 0 <= number < 32:
            raise ValueError('IRQ must be in 0..31')
        return _irq(self._p, number)
    def enable_irq(self, on=True):
        """Deliver interrupts (IVIC: HW n -> vector 9+n) and honour iret/standby. Off by default."""
        _enable_irq(self._p, on)
    def clear_irq(self, number):
        _clear_irq(self._p, number)
