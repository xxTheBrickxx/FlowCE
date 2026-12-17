#!/usr/bin/env python3
"""Check a FlowCE bundle (.b84: a path or an https URL, e.g. the page's files/FlowCE.b84): its installer files,
its app's size against INST's limit, and whether the app has this edition's units (the strings of their menus).
usage: python tools/personal/verify_bundle.py <file or URL> [--expect calc3] [--expect-not calc3] [--sha256 HEX]
(units: calc3, physics, collisions, circular, aero1)"""
import io, re, sys, urllib.request, zipfile

MAX = 2818045
MARKERS = {'calc3': [b'Sets 32-38', b'impl3(', b'rates3(', b'Tangent plane: F(x,y,z) = c'],
           'physics': [b'Physics Math Tools...', b'phy('],  # (the Physics edition, any of its units)
           'collisions': [b'Collisions and momentum...', b'Max compression (2 carts)'],
           'circular': [b'Uniform circular motion...', b'FRQ Coach (packet order)...', b'Solve by situation...'],
           'extrema': [b'Lagrange multipliers (2 Qs)', b'Practice run: 9 problems', b'QUESTION SEARCH'],  # (Calc 3: Extrema & Optimization)
           'aero1': [b'Lift + drag + L/D (all at once)', b'Weight & balance...', b'Atmosphere (ISA)...']}  # (the Aerospace edition, unit 1)


def main():
    src = sys.argv[1]
    want = [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == '--expect']
    wantnot = [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == '--expect-not']
    data = urllib.request.urlopen(src, timeout=60).read() if src.startswith('http') else open(src, 'rb').read()
    z = zipfile.ZipFile(io.BytesIO(data))
    names = z.namelist()
    apps = sorted((n for n in names if re.fullmatch(r'AppIns\d+\.8xv', n, re.I)), key=lambda n: int(re.findall(r'\d+', n)[0]))
    app, n = b'', 0
    for a in apps:
        d = z.read(a)
        hlen = int.from_bytes(d[55:57], 'little'); off = 55 + 2 + hlen + 2
        ln = int.from_bytes(d[off:off + 2], 'little'); app += d[off + 2:off + 2 + ln]; n += ln
    size = n - 3
    ok = True
    print(f'{src}: {len(data)} B, {len(apps)} AppIns, app {size} B ({"fits" if size <= MAX else "TOO BIG"}: limit {MAX})')
    ok &= size <= MAX
    for need in ('INST.8xp', 'artific2.8xp'):
        has = any(x.lower() == need.lower() for x in names); ok &= has
        print(f'  {need}: {"yes" if has else "MISSING"}')
    for unit, marks in MARKERS.items():
        found = [m.decode() for m in marks if m in app]
        has = len(found) == len(marks)
        print(f'  unit {unit}: {"present" if has else "absent" if not found else "partial " + str(found)}')
        if unit in want: ok &= has
        if unit in wantnot: ok &= not found
    if '--sha256' in sys.argv:
        import hashlib
        want_sha = sys.argv[sys.argv.index('--sha256') + 1].lower()
        got = hashlib.sha256(data).hexdigest()
        print(f'  sha256 {got}: {"as expected" if got == want_sha else "DIFFERENT from " + want_sha}')
        ok &= got == want_sha
    print('OK' if ok else 'FAILED')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
