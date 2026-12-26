import io, re, sys
sys.stdout.reconfigure(encoding='utf-8', errors='replace')
p = sys.argv[1]
from expand import expand
s = expand(io.open(p, encoding='utf-8').read())

# ---- YAML keys (dotted leaf paths) and their defaults
a = s.index('// ==WindhawkModSettings=='); b = s.index('// ==/WindhawkModSettings==')
yaml = s[a:b].split('\n')
ykeys = {}
stack = []
in_opts = None
for line in yaml:
    if re.match(r'^\s*\$options:', line):
        in_opts = len(line) - len(line.lstrip()); continue
    m = re.match(r'^(\s*)- ([A-Za-z0-9_]+):\s*(.*)$', line)
    if not m: continue
    if in_opts is not None and len(m.group(1)) >= in_opts and not m.group(3).startswith(('"', "'")) is False:
        pass
    if in_opts is not None:
        if len(m.group(1)) <= in_opts - 2 or (len(m.group(1)) == in_opts - 2):
            in_opts = None
        else:
            continue
    ind, k, v = len(m.group(1)), m.group(2), m.group(3).strip()
    while stack and stack[-1][0] >= ind: stack.pop()
    stack.append((ind, k))
    path = '.'.join(x[1] for x in stack)
    ykeys[path] = v
# keep leaves (with a value) only; array items (object/click/action) are leaves under a list
yleaf = {k: v for k, v in ykeys.items() if v != '' and not any(o.startswith(k + '.') for o in ykeys)}

# ---- SETTINGS table
spec = {}
for m in re.finditer(r'\b(SBool|SStr|SStrRaw|SInt|SIntRaw)\(L"([^"]+)"(?:,\s*L"([^"]*)")?(?:,\s*(-?\d+)(?:,\s*(-?\d+))?)?(?:,\s*&ModSettings::(\w+))?\)', s):
    kind, key, sdef, lo, hi, field = m.groups()
    spec[key] = (kind, sdef, lo, hi, field)

# ---- settings window rows: L"label", L"key"
rowkeys = set()
for m in re.finditer(r'\bRow(?:Bool|BoolInverted|Text|TextAllowEmpty|Slider|Combo|Color|ColorAlpha|Pair|Monitors|Positions?|PositionRows)\(\s*L"[^"]*",\s*L"([^"]+)"', s):
    rowkeys.add(m.group(1))
for m in re.finditer(r'RowBool\(L"[^"]*", (L"[^"]+"|[a-zA-Z]+Key)', s):
    pass

# ---- reads in LoadSettings & elsewhere: Str(L"..."), Int(L"..."), Bool(L"..."), IntRaw(L"...")
reads = set(m.group(1) for m in re.finditer(r'\b(?:Str|Int|IntRaw|Bool|StrRaw|BoolRaw)\(L"([^"]+)"', s))

problems = []
yaml_is_array = lambda k: '[' in k
for k in sorted(spec):
    if k not in yleaf and k not in ykeys:
        problems.append(f'SETTINGS key not in YAML: {k}')
for k in sorted(yleaf):
    if k.startswith('settingsView'): continue
    if k not in spec and not re.search(r'(ClickActionSettings|MouseWheelActionSettings|contextMenuItems|buttonsOrder|\bobject\b|\bclick\b|\baction\b)', k):
        problems.append(f'YAML key not in SETTINGS: {k} (default {yleaf[k]})')
for k in sorted(rowkeys):
    if k.startswith('__'): continue
    if k not in spec:
        problems.append(f'Settings-window row key not in SETTINGS: {k}')
for k, (kind, sdef, lo, hi, field) in sorted(spec.items()):
    uses = s.count('L"' + k + '"') + s.count('L"' + k.rsplit('.', 1)[0] + '.' + k.rsplit('.', 1)[1].replace('Type','').replace('Color','') + '"')
    base_uses = s.count(k.rsplit('Background', 1)[0] + 'Background"') if 'Background' in k else 0
    if kind in ('SStr', 'SStrRaw', 'SIntRaw') and not field and k not in reads and uses < 3 and base_uses == 0:
        problems.append(f'{kind} without a field and never read: {k}')
    # YAML default vs SETTINGS default (strings)
    yv = yleaf.get(k)
    if yv is not None and kind == 'SStr' and sdef is not None:
        yclean = yv.strip('"').strip("'")
        if yclean != sdef:
            problems.append(f'default differs: {k} YAML={yclean!r} SETTINGS={sdef!r}')
    if yv is not None and kind == 'SInt' and lo is not None:
        try:
            yi = int(yv)
            if not (int(lo) <= yi <= int(hi)): problems.append(f'YAML default out of range: {k}={yi} [{lo},{hi}]')
        except ValueError:
            problems.append(f'SInt with non-number YAML default: {k}={yv}')

# struct defaults vs YAML for bools
for k, (kind, sdef, lo, hi, field) in spec.items():
    if kind != 'SBool' or not field: continue
    m = re.search(r'\bbool\s+' + field + r'\s*=\s*(true|false)\s*;', s)
    yv = yleaf.get(k)
    if m and yv in ('true', 'false') and m.group(1) != yv:
        problems.append(f'bool default differs: {k} struct={m.group(1)} YAML={yv}')
for k, (kind, sdef, lo, hi, field) in spec.items():
    if kind != 'SInt' or not field: continue
    m = re.search(r'\bint\s+' + field + r'\s*=\s*(-?\d+)\s*;', s)
    yv = yleaf.get(k)
    if m and yv and re.fullmatch(r'-?\d+', yv) and m.group(1) != yv:
        problems.append(f'int default differs: {k} struct={m.group(1)} YAML={yv}')

print('YAML leaves', len(yleaf), '| SETTINGS', len(spec), '| rows', len(rowkeys))
for x in problems: print(x)
print('problems:', len(problems))
