#!/usr/bin/env python3
"""asmdiff.py <a.lto.s> <b.lto.s> [function regex]: which functions' code differs between two LTO builds,
local labels, symbol suffixes (.123) and comments normalized away. With a regex: only those functions, and
the first differing lines of each. Without: counts (same / different / only in a / only in b)."""
import re, sys

def funcs(p):
    out, cur, body = {}, None, []
    for l in open(p, encoding='utf-8', errors='replace'):
        m = re.match(r'^([A-Za-z_$][\w.$]*):', l)
        if m:
            if cur: out[cur] = body
            cur, body = re.sub(r'\.\d+$', '', m.group(1)), []
            if cur.startswith('_.str'): cur = None  # (string data: its numbering shifts, not code)
            continue
        x = l.split(';')[0].strip()
        if not x or x.startswith('.local') or x.startswith('.loc') or x.startswith('.file'): continue
        x = re.sub(r'\.LBB\d+_\d+', 'L', x)
        x = re.sub(r'\.L[\w.$]+', 'L', x)
        x = re.sub(r'_\.str[.\d]*', '_.str', x)
        x = re.sub(r'(_[A-Za-z_$][\w$]*)\.\d+', r'\1', x)
        if re.match(r'^\.LBB|^L:', x): continue
        body.append(x)
    if cur: out[cur] = body
    return out

a, b = funcs(sys.argv[1]), funcs(sys.argv[2])
rx = re.compile(sys.argv[3]) if len(sys.argv) > 3 else None
same = diff = 0
for n in sorted(set(a) | set(b)):
    if rx and not rx.search(n): continue
    if n not in a or n not in b:
        if rx: print(f'{n}: only in {"b" if n not in a else "a"}')
        continue
    if a[n] == b[n]: same += 1; continue
    diff += 1
    if rx:
        k = next(i for i in range(min(len(a[n]), len(b[n])) + 1) if i == min(len(a[n]), len(b[n])) or a[n][i] != b[n][i])
        print(f'{n}: DIFFERENT ({len(a[n])} vs {len(b[n])} lines), first at {k}: {a[n][k:k+3]} | {b[n][k:k+3]}')
print(f'same {same}, different {diff}, only a {len(set(a)-set(b))}, only b {len(set(b)-set(a))}')
