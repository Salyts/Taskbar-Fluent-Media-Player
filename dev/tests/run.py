"""Builds and runs the mod's tests. Needs Windhawk (its compiler), Python and PyYAML.

    python dev/tests/run.py               everything, about 2 minutes
    python dev/tests/run.py lyrics looks  only these

Windows of the tests open for a moment and close themselves. Results, pictures
(.bmp) and programs go to dev/tests/out, which git ignores.
"""
import glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import yaml

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "out")
MOD = os.path.join(HERE, "..", "..", "taskbar-fluent-media-player.wh.cpp")
WINDHAWK = r"C:\Program Files\Windhawk"
CLANG = os.path.join(WINDHAWK, "Compiler", "bin", "clang++.exe")
UI = ["taskbar", "barstyle", "outline", "widgets", "glow", "narrow", "glide", "peek", "room", "lyrics", "looks", "progress", "stack", "settings"]
UNITS = ["compat", "cover"]
# script: the last line it should print
CHECKS = {"check_rules": "issues: 0", "check_defaults": "mismatches: 0", "check_settings": "problems: 3", "check_editor": "editor problems: 0",
          "check_symbols": "missing functions: 0"}
BAD = re.compile(r"FAIL|STUCK|NO KEY|threw |WRONG|DIFF")


def write_mod():
    s = open(MOD, encoding="utf-8", newline="").read().replace("\r\n", "\n")

    def swap(a, b):
        nonlocal s
        assert s.count(a) == 1, "the mod changed, fix run.py: " + a
        s = s.replace(a, b)

    light = "static bool IsSystemLightTheme() {\n"
    swap(light, "static bool g_testLight = false;\n" + light + "    return g_testLight;\n")
    swap("m.hasSession = (g_currentSession != nullptr);", "m.hasSession = TEST_HAS_SESSION;")
    taskbar = "slot.hasTaskbar = FindTaskbarWndForMonitor(handles[i]) != nullptr;"
    swap(taskbar, taskbar[:-1] + " || g_testTaskbars;")
    swap("static std::vector<MonitorSlot> ListMonitorSlots(int selected) {\n",
         "static bool g_testTaskbars = false;\nstatic std::vector<MonitorSlot> ListMonitorSlots(int selected) {\n")
    folder = "static std::wstring KeptLyricsFolder() {\n"
    swap(folder, "static std::wstring g_testFolder;\n" + folder + "    if (!g_testFolder.empty()) return g_testFolder;\n")
    open(os.path.join(OUT, "mod.cpp"), "w", encoding="utf-8", newline="").write(s)

    text = re.search(r"// ==WindhawkModSettings==\n(.*?)// ==/WindhawkModSettings==", s, re.S)[1].strip()
    values = {}

    def walk(node, path):
        if isinstance(node, list) and node and all(isinstance(x, dict) for x in node):
            node = {k: v for x in node for k, v in x.items()}
        if isinstance(node, dict):
            for k, v in node.items():
                if not str(k).startswith("$"):
                    walk(v, path + "." + k if path else k)
        elif not isinstance(node, list):
            values[path] = {True: "1", False: "0", None: ""}[node] if node is None or isinstance(node, bool) else str(node)

    walk(yaml.safe_load(re.sub(r"^\s*/\*|\*/\s*$", "", text)), "")
    q = lambda x: 'L"' + x.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'
    with open(os.path.join(OUT, "defaults.inc"), "w", encoding="utf-8") as f:
        f.writelines("{ %s, %s },\n" % (q(k), q(v)) for k, v in values.items())


def build(name):
    exe = os.path.join(OUT, name + ".exe")
    if os.path.exists(exe):
        os.remove(exe)   # so an old one never passes for this one
    base = [CLANG, "-std=c++23", "-target", "x86_64-w64-mingw32", "-DUNICODE", "-D_UNICODE"]
    if name in UNITS:
        subprocess.run([sys.executable, os.path.join(HERE, "gen_%s.py" % name), MOD], cwd=OUT, check=True, stdout=subprocess.DEVNULL)
        cmd = base + [name + ".cpp", "-static"] + ["-l" + x for x in "ole32 oleaut32 runtimeobject version user32 windowsapp advapi32 shlwapi wtsapi32 uuid shell32".split()]
    else:
        options = re.search(r"^// @compilerOptions *(.*)$", open(MOD, encoding="utf-8").read(), re.M)[1].split()
        lib = sorted(glob.glob(os.path.join(WINDHAWK, "Engine", "*", "64", "windhawk.lib")))[-1]
        open(exe + ".manifest", "w").write(open(os.path.join(HERE, "test.manifest")).read())
        cmd = base + ["-O0", "-DWINVER=0x0A00", "-D_WIN32_WINNT=0x0A00", "-D_WIN32_IE=0x0A00", "-DNTDDI_VERSION=0x0A000008",
                      "-D__USE_MINGW_ANSI_STDIO=0", "-DWH_MOD", "-DWH_EDITING", '-DWH_MOD_ID=L"test"', '-DWH_MOD_VERSION=L"0"',
                      "-include", "windhawk_api.h", "-municode", "-mwindows", "-Wa,-mbig-obj", "-I", OUT, "-I", HERE,
                      os.path.join(HERE, name + ".cpp"), lib] + options
    r = subprocess.run(cmd + ["-o", exe], cwd=OUT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return [l for l in r.stderr.splitlines() if re.search("error|undefined", l)][:10] if r.returncode else []


def run(name, *args):
    # libc++ and libunwind, as Windhawk names them for its mods
    libs = os.path.join(os.environ["ProgramData"], "Windhawk", "Engine", "Mods", "64")
    env = {**os.environ, "PATH": libs + os.pathsep + os.environ["PATH"]}
    txt = os.path.join(OUT, "_".join((name,) + args) + ".txt")
    if os.path.exists(txt):
        os.remove(txt)
    try:
        r = subprocess.run([os.path.join(OUT, name + ".exe"), *(a for a in args if a != "dark")], cwd=OUT, timeout=120, env=env,
                           stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8", errors="replace")
    except subprocess.TimeoutExpired:
        return ["didn't finish in 2 minutes"], ""
    out = r.stdout if name in UNITS else open(txt, encoding="utf-8", errors="replace").read() if os.path.exists(txt) else ""
    lines = out.strip().splitlines()
    bad = [l.strip() for l in lines if BAD.search(l)]
    if not lines or r.returncode:
        bad.append("no result" if not lines else "stopped early, exit code %#x" % (r.returncode & 0xffffffff))
    return bad, lines[-1] if lines else ""


def main():
    names = sys.argv[1:] or [*CHECKS, *UNITS, *UI]
    unknown = [n for n in names if n not in [*CHECKS, *UNITS, *UI]]
    if unknown:
        sys.exit("no such test: " + ", ".join(unknown))
    os.makedirs(OUT, exist_ok=True)
    write_mod()
    failed = []

    def report(name, bad, last=""):
        print("%-16s %s" % (name, "FAILED" if bad else "ok  " + last), *("    " + b for b in bad), sep="\n" if bad else "", flush=True)
        if bad:
            failed.append(name)

    for n in filter(CHECKS.get, names):
        r = subprocess.run([sys.executable, os.path.join(HERE, n + ".py"), MOD], capture_output=True, text=True, encoding="utf-8",
                           env={**os.environ, "PYTHONIOENCODING": "utf-8"})
        lines = (r.stdout + r.stderr).strip().splitlines()
        report(n, [] if lines and lines[-1] == CHECKS[n] else lines[-15:] or ["no result"], CHECKS[n])
    programs = [n for n in names if n not in CHECKS]
    with ThreadPoolExecutor(3) as pool:   # each needs about 1 GB
        for n, errors in zip(programs, pool.map(build, programs)):
            if errors:
                report(n, errors)
            else:   # one at a time: they time animations
                for args in (("dark",), ("light",)) if n in ("settings", "barstyle") else ((),):
                    report(" ".join((n,) + args), *run(n, *args))
    sys.exit("failed: " + ", ".join(failed) if failed else None)


main()
