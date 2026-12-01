#!/usr/bin/env python3
"""stack.py <state.ce> <DEMO.map> [n bytes]: run the state 200 ms, then list the stack's 3-byte words that point into the
app's code, mapped to functions (where.py): who called the code it is stuck in."""
import os, sys, bisect
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'emu'))
from cemu import Emu
e = Emu(image=sys.argv[1]); e.run(200)
pc = int(e.cmd('pc').split()[-1], 16)
rows = []
for l in open(sys.argv[2], errors='replace'):
    p = l.split(' = ')
    if len(p) == 2:
        try: rows.append((int(p[1], 16), p[0].strip()))
        except ValueError: pass
rows.sort(); A = [a for a, _ in rows]
def sym(a):
    i = bisect.bisect_right(A, a) - 1
    return f'{rows[i][1]}+0x{a-rows[i][0]:x}' if i >= 0 else '?'
lo, hi = rows[0][0], 0x3b0000
# the stack pointer: from the last trace sample
e.cmd('trace')
e.close()
sp = None
for l in open(e.errlog, errors='replace'):
    if 'on request' in l: sp = int(l.split('SP=')[1].split()[0], 16)
e2 = Emu(image=sys.argv[1]); e2.run(200)
n = int(sys.argv[3]) if len(sys.argv) > 3 else 384
data = b''.join(e2.peek(sp + i, min(256, n - i)) for i in range(0, n, 256))
e2.close()
print(f'pc {pc:06x} {sym(pc)}  sp {sp:06x}')
for i in range(0, len(data) - 2):
    w = data[i] | data[i+1] << 8 | data[i+2] << 16
    if 0x105000 <= w < hi and i % 1 == 0:
        print(f'  sp+{i:3d}: {w:06x} {sym(w)}')
