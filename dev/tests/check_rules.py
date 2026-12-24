import io, re, sys, unicodedata
src = io.open(sys.argv[1], encoding='utf-8', newline='').read().replace('\r\n', '\n')

# blank comments and literals, keeping newlines (mirrors get_code_lines)
out, i, n = [], 0, len(src)
while i < n:
    c = src[i]
    if src.startswith('//', i):
        j = src.find('\n', i)
        j = n if j < 0 else j
        out.append(' ' * (j - i)); i = j
    elif src.startswith('/*', i):
        j = src.find('*/', i + 2) + 2
        out.append(re.sub(r'[^\n]', ' ', src[i:j])); i = j
    elif re.match(r'(?:u8|[uUL])?R"', src[i:i + 4]) and (i == 0 or not (src[i - 1].isalnum() or src[i - 1] == '_')):
        q = src.index('"', i)
        p = src.index('(', q)
        delim = src[q + 1:p]
        j = src.index(')' + delim + '"', p) + len(delim) + 2
        out.append('"' + '\n' * src.count('\n', i, j)); i = j
    elif c in '"\'':
        j = i + 1
        while j < n and src[j] != c:
            j += 2 if src[j] == '\\' else 1
        j += 1
        out.append('"' + '\n' * src.count('\n', i, j)); i = j
    else:
        out.append(c); i += 1
code = re.sub(r'[ \t]+', ' ', ''.join(out)).split('\n')

def statements(line):
    depth = st = 0
    for ch in line:
        if ch in '([': depth += 1
        elif ch in ')]': depth = max(0, depth - 1)
        elif ch == ';' and depth == 0: st += 1
    return st

pats = [r'\bInternalWh', r'\bWH_EDITING\b', r'\bWH_MOD\b', r'(^|,)\s*GWLP?_WNDPROC\b', r'\bWh_Find(First|Next|Close)Symbol\b',
        r'\bnoUndecoratedSymbols\b', r'\bWh_SetFunctionHookT\b', r'\b__ptr64\b', r'\b__try\b', r'^\s*#\s*define\s+(?!WH_WINRT_WINUI2\b)W[Hh]_']
issues = 0
for k, l in enumerate(src.split('\n'), 1):
    for p in pats:
        if re.search(p, l) and not re.search(r'GetWindowLong(Ptr)?[AW]?\s*\([^,]+,\s*GWLP?_WNDPROC\s*\)', l):
            print(k, 'keyword', p); issues += 1
    if any(unicodedata.category(ch) == 'Cf' or (unicodedata.category(ch) == 'Zs' and ch != ' ') for ch in l):
        print(k, 'hidden whitespace'); issues += 1
    if any(unicodedata.category(ch) == 'Cc' and ch != '\t' for ch in l):
        print(k, 'control char'); issues += 1
    if len(l) > 4096:
        print(k, 'long line', len(l)); issues += 1
for k, l in enumerate(code, 1):
    st = statements(l)
    if st >= 3 and len(l) > 150:
        print(k, 'dense line', st, len(l), l.strip()[:100]); issues += 1
print('issues:', issues)
