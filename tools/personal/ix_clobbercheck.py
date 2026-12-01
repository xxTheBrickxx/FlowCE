#!/usr/bin/env python3
"""ix_clobbercheck.py <lto.s>: refuses a build where a function uses IX as its frame pointer (`ld ix, 0` + `add ix, sp`,
or `ld ix, 0` + `add ix, sp` after `push ix`) and later overwrites IX with something else (`ld ix, <value>`, `add ix, ...`,
`lea ix, ...` other than the frame bias, `pop ix` before its epilogue) and then ends with `ld sp, ix`. Found in personal-1
(CE toolchain v15.0, LTO inline -20): ui_band_load loaded the framebuffer 0xD40000 into IX, so `ld sp, ix` put the
stack in VRAM and `ret` jumped into pixels: a reset when FlowCE's start screen faded out (CEmu, OS 5.8.0, 2026-12-01).
Prints each function and the overwriting line; exit 1 if any."""
import re, sys

L = open(sys.argv[1], encoding='utf-8', errors='replace').read().split('\n')
bad, func, body = [], None, []

def check(name, b):
    ins = [x.split(';')[0].strip() for x in b]
    ins = [x for x in ins if x and not x.startswith('.')]
    framed = any(re.match(r'^add\s+ix,\s*sp$', x) for x in ins[:8])
    if not framed or not any(re.match(r'^ld\s+sp,\s*ix$', x) for x in ins): return
    seen_frame, epi, saved = False, 0, 0
    for x in ins:
        if re.match(r'^add\s+ix,\s*sp$', x): seen_frame = True; continue
        if not seen_frame: continue
        if re.match(r'^ld\s+sp,\s*ix$', x): epi = 2; continue  # (an epilogue: pop ix [pop ix] ret follows)
        if epi and re.match(r'^pop\s+ix$', x): epi -= 1; continue
        if re.match(r'^ret', x): epi = 0; continue
        if re.match(r'^push\s+ix$', x): saved += 1; continue  # (IX saved: changed for a far offset, then popped back)
        if saved and re.match(r'^pop\s+ix$', x): saved -= 1; continue
        if saved: continue
        if re.match(r'^lea\s+ix,\s*ix\s*[-+]', x): continue  # (the frame bias, v15's -z80-frame-bias-policy)
        if re.match(r'^(ld\s+ix,|add\s+ix,|lea\s+ix,|pop\s+ix$|ex\s+\(sp\),\s*ix|inc\s+ix|dec\s+ix)', x):
            bad.append(f'{name}: `{x}` overwrites the frame pointer before `ld sp, ix`')
            return

for l in L:
    m = re.match(r'^([A-Za-z_$][\w.$]*):', l)
    if m:
        if func: check(func, body)
        func, body = m.group(1), []
    else:
        body.append(l)
if func: check(func, body)
for b in bad: print(b)
print(f'ix_clobbercheck: {len(bad)} function(s)', file=sys.stderr)
sys.exit(1 if bad else 0)
