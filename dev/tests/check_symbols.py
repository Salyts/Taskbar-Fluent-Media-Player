"""Whether the Windows functions the mod hooks by name exist in this PC's Windows.

An optional one that's misspelled fails silently: the feature just does nothing.
Reads the symbols Windhawk has downloaded; without them there's nothing to check.
"""
import ctypes as C, glob, os, re, sys
from ctypes import wintypes as W

SYMBOLS = r"C:\ProgramData\Windhawk\Engine\Symbols"
s = open(sys.argv[1], encoding="utf-8").read()
# one list per hook: the names it goes by in different versions of Windows
hooks = [re.findall(r'LR"\((.*?)\)"', names) for block in re.findall(r"SYMBOL_HOOK \w+\[\] = \{(.*?)\n    \};", s, re.S)
         for names in re.findall(r"\{\s*\{((?:\s*LR\"\(.*?\)\",?)+)\s*\}", block, re.S)]
assert hooks
short = {"??_7" if "vftable" in n else re.search(r"([~\w]+)\(", n)[1] for h in hooks for n in h}


class Symbol(C.Structure):
    _fields_ = [("SizeOfStruct", W.ULONG), ("TypeIndex", W.ULONG), ("Reserved", C.c_uint64 * 2), ("Index", W.ULONG), ("Size", W.ULONG),
                ("ModBase", C.c_uint64), ("Flags", W.ULONG), ("Value", C.c_uint64), ("Address", C.c_uint64), ("Register", W.ULONG),
                ("Scope", W.ULONG), ("Tag", W.ULONG), ("NameLen", W.ULONG), ("MaxNameLen", W.ULONG), ("Name", C.c_char * 1)]


Found = C.WINFUNCTYPE(W.BOOL, C.POINTER(Symbol), W.ULONG, C.c_void_p)
dbg = C.WinDLL("dbghelp")
dbg.SymInitialize.argtypes = [W.HANDLE, C.c_char_p, W.BOOL]
dbg.SymLoadModuleEx.restype = C.c_uint64
dbg.SymLoadModuleEx.argtypes = [W.HANDLE, W.HANDLE, C.c_char_p, C.c_char_p, C.c_uint64, W.DWORD, C.c_void_p, W.DWORD]
dbg.SymEnumSymbols.argtypes = [W.HANDLE, C.c_uint64, C.c_char_p, Found, C.c_void_p]
dbg.UnDecorateSymbolName.argtypes = [C.c_char_p, C.c_char_p, W.DWORD, W.DWORD]
dbg.SymSetOptions(0x4000 | 0x10)   # decorated names, nothing but exact matches
names, text = set(), C.create_string_buffer(8000)


@Found
def keep(sym, size, ctx):
    raw = C.string_at(C.addressof(sym.contents) + Symbol.Name.offset)
    if any(w.encode() in raw for w in short):
        dbg.UnDecorateSymbolName(raw, text, 8000, 0)
        names.add(re.sub(r" ?__ptr64", "", text.value.decode()))
    return True


pdbs = [max(glob.glob(os.path.join(SYMBOLS, p, "*", p)), key=os.path.getmtime, default=None) for p in ("Taskbar.pdb", "Taskbar.View.pdb")]
for i, pdb in enumerate(p for p in pdbs if p):
    process, base = W.HANDLE(0x1234 + i), 0x180000000
    dbg.SymInitialize(process, os.path.dirname(pdb).encode(), False)
    assert dbg.SymLoadModuleEx(process, None, pdb.encode(), None, base, 0x4000000, None, 0), pdb
    dbg.SymEnumSymbols(process, base, b"*", keep, None)
same = lambda n: re.sub(r"\s+", "", n)
have = {same(n) for n in names}
missing = [h for h in hooks if not any(same(n) in have for n in h)] if all(pdbs) else []
for h in missing:
    print("not in this Windows:", h[0])
    for n in sorted(names):
        if n.split("(")[0] == h[0].split("(")[0]:
            print("   it has:", n)
print(len(hooks), "hooks,", len(names), "names" + ("" if all(pdbs) else ", no symbols on this PC"))
print("missing functions:", len(missing))
