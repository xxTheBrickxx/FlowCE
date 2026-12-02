#!/usr/bin/env python3
"""Emulator scenarios on the user's ROM (WSL). Steps, in order:
   run:MS  key:NAME  keys:N1,N2  shot:NAME  send:ram|archive:PATH  bundle:PATH.b84 (its A and INST to RAM, AppIns
   to archive)  reset  save:STATE  wait:MS (until the screen is unchanged)  pc  trace
usage: run.py <rom|state.ce> <shotdir> step [step ...]   (or @file with one step per line)
Prints each step, then the core's reset reasons and any [TRACE] dump from the emulator's stderr."""
import os, sys, tempfile, zipfile
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'emu'))
from cemu import Emu, ROM

src, shots = sys.argv[1], sys.argv[2]
steps = sys.argv[3:]
if len(steps) == 1 and steps[0].startswith('@'):
    steps = [l.strip() for l in open(steps[0][1:]) if l.strip() and not l.startswith('#')]
os.makedirs(shots, exist_ok=True)
e = Emu(rom=ROM) if src == 'rom' else Emu(image=src)
e.shotdir = shots
tmp = tempfile.mkdtemp()
try:
    for s in steps:
        k, _, v = s.partition(':')
        if k == 'run': e.run(int(v))
        elif k == 'key': e.key(v)
        elif k == 'keys': [e.key(x) for x in v.split(',')]
        elif k == 'type': e.type(v, settle=False); e.run(300)  # (upstream's key map: x is alpha sto, = is 2nd math)
        elif k == 'shot': print('shot', e.shot(v))
        elif k == 'send': d, _, p = v.partition(':'); e.send(p, d)
        elif k == 'bundle':
            z = zipfile.ZipFile(v)
            for n in z.namelist():
                if n.upper().endswith(('.8XP', '.8XV')):
                    p = os.path.join(tmp, n); open(p, 'wb').write(z.read(n))
            # (one USB transfer per location: a new transfer replaces one still running)
            r = e.cmd('send-file ram ' + '|'.join(os.path.join(tmp, n) for n in z.namelist() if n.upper().endswith('.8XP')))
            a = e.cmd('send-file archive ' + '|'.join(os.path.join(tmp, n) for n in sorted(z.namelist()) if n.upper().endswith('.8XV')))
            print('sent bundle', v, '| ram:', r, '| archive:', a)
        elif k == 'wake':  # (ON only if FlowCE's idle power-off turned the LCD off: ON while it computes stops it)
            if not (e.peek(0xE30019, 1)[0] >> 3 & 1): e.key('on'); e.run(1500); print('woke the screen')
        elif k == 'reset': e.reset()
        elif k == 'save': e.save(v)
        elif k == 'wait': print('stable after', e.wait_stable(timeout=int(v or 60000)), 'ms')
        elif k == 'pc': print('pc', e.cmd('pc').split()[-1])
        elif k == 'trace': e.cmd('trace')
        else: raise SystemExit('unknown step ' + s)
        print('ok', s, flush=True)
finally:
    log = e.errlog
    e.close()
    lines = [l.rstrip() for l in open(log, errors='replace')]
    open(os.path.join(shots, 'stderr.log'), 'w').write('\n'.join(lines) + '\n') # (every dump, for tools/personal/emu/where.py)
    keep = [l for l in lines if l.startswith('[TRACE]') or ('Reset' in l or 'NMI' in l or 'reset caused' in l or 'Watchdog' in l)]
    trace = [l for l in keep if l.startswith('[TRACE]')]
    other = [l for l in keep if not l.startswith('[TRACE]')]
    print('--- emulator resets/NMIs:', len(other)); print('\n'.join(other[-30:]))
    if trace:
        print('--- trace (last dump):')
        heads = [i for i, l in enumerate(trace) if ':' in l and 'instructions' in l]
        print('\n'.join(trace[heads[-1]:] if heads else trace[-260:]))
