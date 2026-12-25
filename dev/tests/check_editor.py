"""Opens the mod in Windhawk's own clangd the way its editor does, then changes a line.

It's a 32-bit program: too many headers and it runs out of memory, which the editor
shows as "The Clang Language Server server crashed 5 times".
"""
import json, os, pathlib, re, subprocess, sys, threading

CLANGD = r"C:\Program Files\Windhawk\Compiler\bin\clangd.exe"
FLAGS = """-x c++ -std=c++23 -target x86_64-w64-mingw32 -DUNICODE -D_UNICODE -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00
-D_WIN32_IE=0x0A00 -DNTDDI_VERSION=0x0A000008 -D__USE_MINGW_ANSI_STDIO=0 -DWH_MOD -DWH_EDITING -include windhawk_api.h
-Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -Wno-cast-function-type-mismatch"""
MAX_PACK_MB = 160   # it crashes at about 167

folder = pathlib.Path(__file__).resolve().parent / "out" / "editor"
folder.mkdir(parents=True, exist_ok=True)
(folder / "compile_flags.txt").write_text("\n".join(FLAGS.split()))
text = open(sys.argv[1], encoding="utf-8", newline="").read()
mod = folder / "mod.wh.cpp"
mod.write_bytes(text.encode("utf-8"))
log = folder / "clangd.log"
p = subprocess.Popen([CLANGD, "-header-insertion=never"], cwd=folder, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=open(log, "wb"))
timer = threading.Timer(150, p.kill)
timer.start()


def send(method, params, id=None):
    body = json.dumps({"jsonrpc": "2.0", "method": method, "params": params, **({"id": id} if id else {})}).encode()
    p.stdin.write(b"Content-Length: %d\r\n\r\n" % len(body) + body)
    p.stdin.flush()


def receive():
    size = 0
    while line := p.stdout.readline().strip():
        if line.lower().startswith(b"content-length"):
            size = int(line.split(b":")[1])
    return json.loads(p.stdout.read(size)) if size else None


def wait_for(ids, version):
    """The answers to `ids` and the problems of `version`; None after a crash."""
    problems = None
    while ids or problems is None:
        m = receive()
        if m is None:
            return None
        if m.get("method") == "textDocument/publishDiagnostics" and m["params"].get("version") == version:
            problems = m["params"]["diagnostics"]
        elif "method" not in m:
            ids.discard(m.get("id"))
    return problems


uri = {"uri": mod.as_uri()}
caps = {"textDocument": {"publishDiagnostics": {"versionSupport": True}, "foldingRange": {}, "semanticTokens": {
    "requests": {"full": True}, "tokenTypes": ["class", "function", "variable"], "tokenModifiers": [], "formats": ["relative"]}}}
found = 0
try:
    send("initialize", {"processId": None, "rootUri": folder.as_uri(), "capabilities": caps}, 1)
    while (receive() or {"id": 1}).get("id") != 1:
        pass
    send("initialized", {})
    send("textDocument/didOpen", {"textDocument": {**uri, "languageId": "cpp", "version": 1, "text": text}})
    asks = ["documentSymbol", "documentLink", "semanticTokens/full", "foldingRange"]
    for i, ask in enumerate(asks):
        send("textDocument/" + ask, {"textDocument": uri}, 10 + i)
    for step, version in (("opening the mod", 1), ("changing a line", 2)):
        if version == 2:
            send("textDocument/didChange", {"textDocument": {**uri, "version": 2}, "contentChanges": [{"text": text + "\r\n// changed\r\n"}]})
        problems = wait_for({10, 11, 12, 13} if version == 1 else set(), version)
        if problems is None:
            print("clangd crashed or hung while", step)
            found += 1
            break
        for d in problems:
            print("line %d: %s" % (d["range"]["start"]["line"] + 1, d["message"].splitlines()[0]))
        found += len(problems)
except OSError:
    print("clangd went away")
    found += 1
timer.cancel()
p.kill()
p.wait()
size = re.search(r"Built preamble of size (\d+)", log.read_text(encoding="utf-8", errors="replace"))
if size and int(size[1]) > MAX_PACK_MB * 1e6:
    print("the headers before the first line of code are %d MB, over %d" % (int(size[1]) // 1e6, MAX_PACK_MB))
    found += 1
print("editor problems: %d" % found)
