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
# ---- What Reset gives (DefaultSettings): Windhawk page's defaults, all of them
struct = src[src.index('struct ModSettings {'):]; struct = struct[:struct.index('\n};')]
struct = re.sub(r'//[^\n]*', '', struct)
part = re.search(r'#define TEXT_PART_FIELDS\(p, text\)(.*?)\n    DetachedBackgroundSettings', src, re.S)[1].replace('\\', '')
struct += ''.join(part.replace('p##', p).replace('text;', t + ';') for p, t in re.findall(r'TEXT_PART_FIELDS\((\w+), (L"[^"]*")\)', struct))
fields = {}
for typ, names in re.findall(r'(?:^|;)\s*(bool|int|std::wstring)\s+([^;]*)(?=;)', struct, re.M):
    for one in re.findall(r'(\w+)\s*(?:=\s*(L"(?:[^"\\]|\\.)*"|[^,]+))?\s*(?:,|$)', names.strip()):
        v = one[1].strip(); fields[one[0]] = text_of(v[2:-1]) if v.startswith('L"') else {'true': '1', 'false': '0'}.get(v, v)
specs = src[src.index('static constexpr SettingSpec SETTINGS[]'):]; specs = specs[:specs.index('\n};')]
STR = r'((?:L"(?:[^"\\]|\\.)*"\s*)+)'
joined = lambda s: text_of(''.join(re.findall(r'L"((?:[^"\\]|\\.)*)"', s)))
given = {}
for kind, k, rest in re.findall(r'\bS(Bool|Int|IntRaw|Str|StrRaw)\(\s*' + STR + r'((?:,\s*(?:L"(?:[^"\\]|\\.)*"|&ModSettings::\w+|-?\d+)\s*)*)\)', specs):
    f = re.search(r'&ModSettings::(\w+)', rest); d = re.search(r'L"((?:[^"\\]|\\.)*)"', rest); n = re.match(r',\s*(-?\d+)', rest)
    given[joined(k)] = (text_of(d[1]) if d and d[1] else fields.get(f[1], '?') if f else n[1] if kind == 'IntRaw' and n else '' if 'Str' in kind else '?')
lists = dict(re.findall(r'\{ L"([^"]+\[\d+\][^"]*)", L"([^"]*)" \}', src[src.index('LIST_DEFAULTS[]'):][:6000])) if 'LIST_DEFAULTS[]' in src else {}
flat = {}
def flatten(node, path):
    if isinstance(node, list) and node and all(isinstance(x, dict) for x in node):
        for x in node: flatten(x, path)
    elif isinstance(node, dict):
        for k, v in node.items():
            if not str(k).startswith('$'): flatten(v, path + '.' + k if path else k)
    elif isinstance(node, list):
        for i, x in enumerate(node): flatten(x, '%s[%d]' % (path, i))
    else: flat[path] = norm(node)
flatten(yaml.safe_load(text), '')
for k, y in flat.items():
    if k in ('settingsView', 'MainSettings.VisualizerFunctionsSettings.vizPosition'): continue   # 1.6's, does nothing
    got = lists.get(k) if '[' in k else given.get(k)
    if got is None or (y != got and not (y == '' and k in table and '[' not in k and 'SStrRaw(L"%s"' % k not in src)):
        bad.append('reset        %s: gives "%s", Windhawk page "%s"' % (k, got, y))
for k in lists:
    if k not in flat: bad.append('reset        %s: not on Windhawk\'s page' % k)
print('checked: %d table, %d loader, %d row, %d slider, %d int' % (len(table), len(loads), len(rows), len(sliders), len(iload)))
for b in sorted(set(bad)): print(' ', b)
print('mismatches:', len(set(bad)))
