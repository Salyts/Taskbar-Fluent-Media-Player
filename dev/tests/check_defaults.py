import sys
import io, re, yaml
from expand import expand
src = io.open(sys.argv[1], encoding='utf-8').read().replace('\r\n', '\n')
src = expand(src)

# ---- YAML defaults
m = re.search(r'// ==WindhawkModSettings==\n(.*?)// ==/WindhawkModSettings==', src, re.S)
text = '\n'.join(l[3:] if l.startswith('// ') else l[2:] for l in m.group(1).split('\n'))
text = re.sub(r'^\s*/\*|\*/\s*$', '', text.strip())
ydef = {}
def walk(node, path):
    if isinstance(node, list) and node and all(isinstance(x, dict) for x in node):
        merged = {}
        for x in node: merged.update(x)
        walk(merged, path); return
    if isinstance(node, dict):
        for k, v in node.items():
            if str(k).startswith('$'): continue
            walk(v, path + '.' + k if path else k)
        return
    ydef[path] = node
walk(yaml.safe_load(text), '')

def norm(v):
    if isinstance(v, bool): return '1' if v else '0'
    return str(v)

# ---- code defaults and ranges
table = {}
for k, d in re.findall(r'SStr(?:Raw)?\(L"([^"]+)", L"((?:[^"\\]|\\.)*)"', src): table[k] = d
ranges = {k: (int(a), int(b)) for k, a, b in re.findall(r'SInt\(L"([^"]+)", (-?\d+), (-?\d+)', src)}
loads = []
for k, d in re.findall(r'\bStr(?:AllowEmpty)?\(L"([^"]+)", L"((?:[^"\\]|\\.)*)"\)', src): loads.append((k, d))
iload = re.findall(r'\bInt\(L"([^"]+)", (-?\d+), (-?\d+), (-?\d+)\)', src)
rows = re.findall(r'Row(?:Text|Combo|Color|Mon\w*)\(L"[^"]*", L"([^"]+)", L"((?:[^"\\]|\\.)*)"', src)
sliders = re.findall(r'RowSlider\(L"[^"]*", L"([^"]+)", L"([^"]*)", (-?\d+), (-?\d+)\)', src)

def text_of(cpp):
    return cpp.encode().decode('unicode_escape') if '\\' in cpp else cpp

bad = []
def check(where, key, d):
    if key not in ydef or isinstance(ydef[key], list): return
    y, c = norm(ydef[key]), text_of(d)
    # an empty YAML value means "use the built-in default"
    if y != '' and c != '' and y.lower() != c.lower(): bad.append('%-12s %s: code "%s", Windhawk page "%s"' % (where, key, c, y))
for k, d in table.items(): check('table', k, d)
for k, d in loads: check('loader', k, d)
for k, d in rows: check('window row', k, d)
for k, d, lo, hi in sliders:
    check('slider', k, d)
    if k in ranges and ranges[k] != (int(lo), int(hi)):
        bad.append('slider range %s: window %s..%s, loader %d..%d' % (k, lo, hi, *ranges[k]))
for k, lo, hi, d in iload:
    if k in ydef and not isinstance(ydef[k], list):
        y = ydef[k]
        if isinstance(y, int) and int(d) != y: bad.append('int default  %s: loader %s, Windhawk page %s' % (k, d, y))
    if k in ranges and ranges[k] != (int(lo), int(hi)):
        bad.append('int range    %s: loader %s..%s, table %d..%d' % (k, lo, hi, *ranges[k]))
print('checked: %d table, %d loader, %d row, %d slider, %d int' % (len(table), len(loads), len(rows), len(sliders), len(iload)))
for b in sorted(set(bad)): print(' ', b)
print('mismatches:', len(set(bad)))
