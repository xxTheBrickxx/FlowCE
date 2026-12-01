#!/usr/bin/env python3
"""where.py <DEMO.map> <hex addr>... : the symbol each address lies in (the nearest symbol at or below it), from a
build's map (name = address, tools/dev/wsl_build_v15.sh). With a stderr.log instead of addresses (--log FILE [n]),
annotates the first trace dump's last n distinct-function entries."""
import bisect, re, sys
rows = []
for l in open(sys.argv[1], errors='replace'):
    p = l.split(' = ')
    if len(p) == 2:
        try: rows.append((int(p[1], 16), p[0].strip()))
        except ValueError: pass
rows.sort(); addrs = [a for a, _ in rows]
def sym(a):
    i = bisect.bisect_right(addrs, a) - 1
    return f'{rows[i][1]}+0x{a - rows[i][0]:x}' if i >= 0 else '?'
args = sys.argv[2:]
if args and args[0] == '--log':
    n = int(args[2]) if len(args) > 2 else 40
    lines = open(args[1], errors='replace').read().split('\n')
    start = next(i for i, l in enumerate(lines) if l.startswith('[TRACE]') and 'instructions' in l)
    print(lines[start])
    seq, last = [], None
    for l in lines[start + 1:]:
        m = re.match(r'\[TRACE\] ([0-9a-f]{6}) ([0-9a-f]{6})$', l)
        if not m: break
        s = sym(int(m.group(1), 16)).split('+')[0]
        if s != last: seq.append(f'{m.group(1)} sp={m.group(2)} {sym(int(m.group(1), 16))}'); last = s
    print('\n'.join(seq[-n:]))
else:
    for a in args: print(a, sym(int(a, 16)))
