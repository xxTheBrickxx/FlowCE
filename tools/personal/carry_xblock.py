#!/usr/bin/env python3
"""carry_xblock.py <lto.s> [function regex]: upstream's v15_carrycheck.py (the clang 19 carry bug: a subtraction
`sbc hl, bc|de` whose `or a, a` was dropped) only walks back within a basic block. This one also follows the carry
into the block's predecessors (the fall-through, and every jp/jr to its label: `nc` brings a clear carry, `c` a set
one), up to a depth, and reports each subtraction whose carry can come from earlier arithmetic on some path.
Prints: function, line, the path's source. Exit 1 if any."""
import re, sys
from collections import defaultdict

L = open(sys.argv[1], encoding='utf-8', errors='replace').read().split('\n')
only = re.compile(sys.argv[2]) if len(sys.argv) > 2 else None
ins = [l.split(';')[0].strip() for l in L]
KEEP = re.compile(r'^(ld|push|pop|lea|pea|ex|exx|nop|mlt|inc|dec)\b')
CLEAR = re.compile(r'^(or|and|xor|scf)\b')
ARITH = re.compile(r'^(add|adc|sub|sbc|cp|neg|rla|rra|rlca|rrca|rl|rr|sla|sra|srl|rlc|rrc|daa|ccf|tst)\b')
labels, jumps, func_of = {}, defaultdict(list), {}
func = '?'
for i, x in enumerate(L):
    m = re.match(r'^([A-Za-z_.$][\w.$]*):', x)
    if m:
        labels[m.group(1)] = i
        if not m.group(1).startswith('.L'): func = m.group(1)
    func_of[i] = func
    j = re.match(r'^(jp|jr)\s+(?:(n?z|n?c|p|m|pe|po)\s*,\s*)?([A-Za-z_.$][\w.$]*)$', ins[i])
    if j: jumps[j.group(3)].append((i, j.group(2)))

def source(i, depth, seen):
    """walk back from just before line i: None if the carry is clear on every path, else (line, why)"""
    j = i - 1
    while j >= 0:
        y = ins[j]
        if not y or (y.startswith('.') and not y.startswith('.L')):
            j -= 1; continue
        m = re.match(r'^([A-Za-z_.$][\w.$]*):$', y)
        if m:  # a block's start: every predecessor
            if depth <= 0 or j in seen: return None
            seen = seen | {j}
            preds = []
            k = j - 1  # (the fall-through, unless the line before ends the flow)
            while k >= 0 and (not ins[k] or (ins[k].startswith('.') and not ins[k].startswith('.L'))): k -= 1
            if k >= 0 and not re.match(r'^(jp|jr|ret|reti|retn)\b', ins[k]) or (k >= 0 and re.match(r'^(jp|jr|ret)\s+(n?z|n?c|p|m|pe|po)\b', ins[k])):
                preds.append((k + 1, None))
            for (s, cond) in jumps.get(m.group(1), []):
                if cond == 'nc': continue  # (the carry is clear on that edge)
                if cond == 'c': return (s, 'jumped here on carry set')
                preds.append((s, cond))
            for (s, cond) in preds:
                r = source(s, depth - 1, seen)
                if r: return r
            return None
        if re.match(r'^(call|rst)\b', y): return None  # (a call: its return state, not known here)
        if re.match(r'^(ret|reti|retn)$', y) or re.match(r'^(jp|jr)\s+[^,]+$', y): return None
        if re.match(r'^(jp|jr)\s+nc\s*,', y): return (j, 'fell through a jump on no carry: carry set')
        if re.match(r'^(jp|jr)\s+c\s*,', y): return None   # (fell through: carry clear)
        if re.match(r'^pop\s+af$', y):
            while j >= 0 and not re.match(r'^push\s+af$', ins[j]): j -= 1
            j -= 1; continue
        if re.match(r'^sbc\s+hl,\s*hl$', y) or KEEP.match(y) or re.match(r'^(jp|jr)\s+(n?z|p|m|pe|po)\s*,', y):
            j -= 1; continue
        if CLEAR.match(y): return None
        m2 = re.match(r'^add\s+(ix|iy|hl),\s*sp$', y)
        if m2 and j and re.match(r'^ld\s+%s,\s*0$' % m2.group(1), ins[j - 1]): return None
        if ARITH.match(y): return (j, y)
        return None
    return None

bad = []
for i, x in enumerate(ins):
    if not re.match(r'^sbc\s+hl,\s*(bc|de)$', x): continue
    if only and not only.search(func_of[i]): continue
    r = source(i, 6, frozenset())
    if r: bad.append((func_of[i], i + 1, r[0] + 1, r[1]))
for f, i, s, why in bad: print(f'{f}: line {i} sbc takes its carry from line {s}: {why}')
print(f'{len(bad)} found', file=sys.stderr)
sys.exit(1 if bad else 0)
