#!/usr/bin/env python3
"""List the archive's AppIns records in an emulator state's flash (WSL): each name's address, its status byte
(0xFC live, 0xF0 deleted) and whether it lies inside the installed app (ending at 0x3AFFFD, its size in the last
3 bytes). usage: arcscan.py <state.ce>"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'emu'))
from cemu import Emu
e = Emu(image=sys.argv[1])
def rd(a, n):
    out = b''
    while n > 0:
        k = min(n, 512); out += bytes(e.peek(a, k)); a += k; n -= k
    return out
size = int.from_bytes(rd(0x3AFFFD, 3), 'little'); appstart = 0x3AFFFD - size
print(f'app: 0x{appstart:06X}..0x3AFFFD ({size} B)')
flash = rd(0x0C0000, 0x3B0000 - 0x0C0000)
i = 0
while True:
    i = flash.find(b'AppIns', i)
    if i < 0: break
    a = 0x0C0000 + i
    # an archived variable: status, size (2), type, 3 bytes, version?, name length, name
    hdr = flash[i - 10:i]
    print(f'  AppIns{flash[i+6:i+8].decode(errors="replace")} name at 0x{a:06X}  hdr {hdr.hex()}  {"INSIDE the app" if appstart <= a < 0x3B0000 else ""}')
    i += 6
e.close()
