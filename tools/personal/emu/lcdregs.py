#!/usr/bin/env python3
"""lcdregs.py <state.ce> [ms]: the LCD controller's base, control and the first palette entries after running ms."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'emu'))
from cemu import Emu
e = Emu(image=sys.argv[1]); e.run(int(sys.argv[2]) if len(sys.argv) > 2 else 200)
up = e.peek(0xE30010, 4); ctl = e.peek(0xE30018, 4); pal = e.peek(0xE30200, 64)
print('upbase', up[::-1].hex(), 'control', ctl[::-1].hex(), 'bpp code', (ctl[0] >> 1) & 7, 'power', ctl[1] >> 3 & 1)
print('palette[0..31] (1555):', ' '.join(pal[i:i+2][::-1].hex() for i in range(0, 64, 2)))
print('vram first bytes', e.peek(0xD40000, 16).hex())
e.close()
