#!/usr/bin/env python3
"""Size of the code a build adds over another, from their DEMO.map (name = address): the symbols only
in <b>, with their sizes (gap to the next symbol). usage: python tools/personal/mapdiff.py <variant a> <variant b> [n]"""
import os, sys
OUT = os.environ.get('FLOWCE_OUT', '//wsl.localhost/Ubuntu-24.04/home/aegis/flowce/kb/out')
def sizes(v):
    rows = []
    for l in open(os.path.join(OUT, v, 'DEMO.map'), errors='replace'):
        p = l.split(' = ')
        if len(p) == 2:
            try: rows.append((int(p[1], 16), p[0].strip()))
            except ValueError: pass
    rows.sort()
    return {n: rows[i + 1][0] - a for i, (a, n) in enumerate(rows[:-1]) if rows[i + 1][0] - a < 200000}
a, b = sizes(sys.argv[1]), sizes(sys.argv[2])
new = sorted(((s, n) for n, s in b.items() if n not in a), reverse=True)
grown = sorted(((b[n] - a[n], n) for n in b if n in a and b[n] - a[n] > 200), reverse=True)
print('new symbols:', len(new), 'bytes:', sum(s for s, _ in new))
for s, n in new[:int(sys.argv[3]) if len(sys.argv) > 3 else 40]: print(f'{s:8d} {n}')
print('grown:', sum(s for s, _ in grown))
for s, n in grown[:15]: print(f'{s:8d} {n}')
