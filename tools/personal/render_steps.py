#!/usr/bin/env python3
"""Render the calculator's steps screen (src/focus_steps.cc, drawn off screen by the host build's -V) for
some calls, as PNGs: one per screen stop. usage (Windows): python tools/personal/render_steps.py <outdir> <call>...
e.g. python tools/personal/render_steps.py shots "impl3(x^2+x*y+y^2=7,y,[1,2])" """
import os, pathlib, struct, subprocess, sys, zlib

REPO = pathlib.Path(__file__).resolve().parents[2]
def wslpath(p):
    p = str(pathlib.Path(p).resolve()).replace(chr(92), '/'); return '/mnt/' + p[0].lower() + p[2:]

def ppm2png(src, dst):
    d = open(src, 'rb').read()
    parts, i = [], 0
    while len(parts) < 4:  # P6 w h max
        while d[i:i+1].isspace(): i += 1
        if d[i:i+1] == b'#':
            while d[i:i+1] != b'\n': i += 1
            continue
        j = i
        while not d[j:j+1].isspace(): j += 1
        parts.append(d[i:j]); i = j
    i += 1
    w, h = int(parts[1]), int(parts[2]); px = d[i:i + w * h * 3]
    raw = b''.join(b'\0' + px[y * w * 3:(y + 1) * w * 3] for y in range(h))
    ch = lambda t, p: struct.pack('>I', len(p)) + t + p + struct.pack('>I', zlib.crc32(t + p) & 0xffffffff)
    open(dst, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) + ch(b'IDAT', zlib.compress(raw, 9)) + ch(b'IEND', b''))

sys.stdout.reconfigure(encoding='utf-8')
out = pathlib.Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
for n, call in enumerate(sys.argv[2:]):
    tmp = out / f'_ppm{n}'; tmp.mkdir(exist_ok=True)
    f = REPO / 'tools' / 'personal' / f'.args_r{os.getpid()}'
    f.write_bytes(b''.join(a.encode() + b'\0' for a in ['-V', wslpath(tmp), '-e', call]))
    subprocess.run(['wsl.exe', '-d', os.environ.get('FLOWCE_WSL', 'Ubuntu-24.04'), '--', 'bash', '-c',
                    f'xargs -0 -a {wslpath(f)} $HOME/flowce/hostgiac/bin/hostgiac-worktree'], capture_output=True)
    f.unlink()
    for k, p in enumerate(sorted(tmp.glob('*.ppm'))):
        ppm2png(p, out / f'{n:02d}_{k:02d}.png'); p.unlink()
    tmp.rmdir()
    print(call, '->', len(list(out.glob(f'{n:02d}_*.png'))), 'screens')
