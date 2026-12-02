#!/usr/bin/env python3
"""Compare the app installed in an emulator state's flash with the built image (_DEMO.bin: it must end at 0x3AFFFD).
usage (WSL): flashcmp.py <state.ce> <_DEMO.bin>"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'emu'))
from cemu import Emu
img = open(sys.argv[2], 'rb').read()
END = 0x3AFFFD; start = END - len(img)
e = Emu(image=sys.argv[1])
bad = []; CH = 256
for off in range(0, len(img), CH):
    n = min(CH, len(img) - off)
    got = bytes(e.peek(start + off, n)); assert len(got) == n, (len(got), n)
    if got != img[off:off + n]:
        i = next(k for k in range(n) if got[k] != img[off + k])
        bad.append((off + i, start + off + i))
e.close()
print(f'image {len(img)} B at 0x{start:06X}..0x{END:06X}: {len(bad)} differing 256 B blocks')
for o, a in bad[:12]: print(f'  first difference at image offset 0x{o:06X} (flash 0x{a:06X})')
