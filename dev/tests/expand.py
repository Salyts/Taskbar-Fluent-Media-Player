import sys
import re
def _macro(s,name):
    m=re.search(r'#define '+name+r'\(([^)]*)\)[^\n]*\\\n((?:[^\n]*\\\n)*[^\n]*\n)',s)
    if not m: return s
    args=[a.strip() for a in m.group(1).split(',')]; body='\n'.join(l.rstrip().rstrip('\\').rstrip() for l in m.group(2).rstrip('\n').split('\n'))
    s=s[:m.start()]+s[m.end():]
    def f(x):
        vals=[v.strip() for v in re.findall(r'(L"(?:[^"\\]|\\.)*"|[^,]+)(?:,\s*|$)',x.group(1))]; assert len(vals)==len(args),(name,vals)
        b=body
        for a,v in zip(args,vals):
            if v.startswith('L"') and a=='base': b=re.sub(r'\bbase L"','L"'+v[2:-1],b)
            else:
                b=re.sub(r'\b'+a+r'##',v,b); b=re.sub(r'(?<!L")\b'+a+r'\b(?!")',lambda _:v,b)
        return re.sub(r'(\d+) \+ (\d+)',lambda k:str(int(k[1])+int(k[2])),b)
    return re.sub(r' *'+name+r'\(((?:L"(?:[^"\\]|\\.)*"|[^()"])*)\)',f,s)
def expand(s):
    crlf='\r\n' in s; s=s.replace('\r\n','\n')
    for n in ('TEXT_PART_SETTINGS','PART_BACKGROUND_SETTINGS','TEXT_PART_RULES'): s=_macro(s,n)
    return s.replace('\n','\r\n') if crlf else s
