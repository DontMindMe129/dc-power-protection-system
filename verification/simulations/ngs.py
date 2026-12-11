import ctypes as C, os
# ngspice shared library shipped with KiCad; override with KICAD_BIN if installed elsewhere
BIN = os.environ.get('KICAD_BIN', r'C:\Program Files\KiCad\10.0\bin')
os.add_dll_directory(BIN)
os.environ.setdefault('SPICE_LIB_DIR', r'C:\Program Files\KiCad\10.0\share\ngspice')
dll = C.CDLL(os.path.join(BIN, 'ngspice.dll'))

PRINT = C.CFUNCTYPE(C.c_int, C.c_char_p, C.c_int, C.c_void_p)
STAT = C.CFUNCTYPE(C.c_int, C.c_char_p, C.c_int, C.c_void_p)
EXIT = C.CFUNCTYPE(C.c_int, C.c_int, C.c_bool, C.c_bool, C.c_int, C.c_void_p)
log = []
_p = PRINT(lambda s, i, d: (log.append(s.decode(errors='replace')), 0)[1])
_s = STAT(lambda s, i, d: 0)
_e = EXIT(lambda st, unl, q, i, d: 0)
dll.ngSpice_Init(_p, _s, _e, None, None, None, None)

class VecInfo(C.Structure):
    _fields_ = [('v_name', C.c_char_p), ('v_type', C.c_int), ('v_flags', C.c_short),
                ('v_realdata', C.POINTER(C.c_double)), ('v_compdata', C.c_void_p), ('v_length', C.c_int)]
dll.ngGet_Vec_Info.restype = C.POINTER(VecInfo)

def cmd(s):
    dll.ngSpice_Command(s.encode())

def run(netlist):
    lines = [l for l in netlist.strip().splitlines()] + ['.end']
    arr = (C.c_char_p * (len(lines) + 1))(*[l.encode() for l in lines], None)
    log.clear()
    dll.ngSpice_Circ(arr)
    cmd('run')

def vec(name):
    p = dll.ngGet_Vec_Info(name.encode())
    if not p: raise KeyError(name)
    v = p.contents
    return [v.v_realdata[i] for i in range(v.v_length)]
