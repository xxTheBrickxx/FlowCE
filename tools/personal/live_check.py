#!/usr/bin/env python3
"""After publishing: the live page serves exactly the tested files. For every bundle of _site/files/catalog.json
(each edition's combinations), downloads it from the page and compares its SHA-256 with _site's, and checks its
units (tools/personal/verify_bundle.py's markers). Retries up to 10 minutes while GitHub Pages updates.
usage: python tools/personal/live_check.py <_site dir> [page URL, default https://xxthebrickxx.github.io/FlowCE/]"""
import hashlib, io, json, pathlib, re, sys, time, urllib.request, zipfile

sys.path.insert(0, str(pathlib.Path(__file__).parent))
from verify_bundle import MARKERS  # noqa: E402

PAGE = 'https://xxthebrickxx.github.io/FlowCE/'
UNIT = {'calc3': 'calc3', 'collisions': 'collisions', 'circular': 'circular', 'aero1': 'aero1'}


def app_bytes(data):
    """the app, its AppIns pieces' contents in order (as verify_bundle.py reads them)"""
    z = zipfile.ZipFile(io.BytesIO(data)); out = b''
    apps = sorted((n for n in z.namelist() if re.fullmatch(r'AppIns\d+\.8xv', n, re.I)), key=lambda n: int(re.findall(r'\d+', n)[0]))
    for a in apps:
        d = z.read(a)
        hlen = int.from_bytes(d[55:57], 'little'); off = 55 + 2 + hlen + 2
        out += d[off + 2:off + 2 + int.from_bytes(d[off:off + 2], 'little')]
    return out


def fetch(url):
    with urllib.request.urlopen(f'{url}?nocache={time.time()}', timeout=120) as r:
        return r.read()


def main():
    site = pathlib.Path(sys.argv[1])
    page = sys.argv[2] if len(sys.argv) > 2 else PAGE
    cat = json.loads((site / 'files' / 'catalog.json').read_text())
    want = {}
    for ed, c in cat['editions'].items():
        for code, b in c['builds'].items():
            units = [p for p, bit in zip(c['packs'], code) if bit == '1']
            want[b['file']] = (ed, code, units, hashlib.sha256((site / 'files' / b['file']).read_bytes()).hexdigest())
    for f in ('editions.json', 'packs.json', 'physics.json', 'aerospace.json', 'catalog.json'):
        if (site / 'files' / f).exists(): want.setdefault(f, (None, None, [], hashlib.sha256((site / 'files' / f).read_bytes()).hexdigest()))
    left, t0 = dict(want), time.time()
    while left and time.time() - t0 < 600:
        for f, (ed, code, units, sha) in list(left.items()):
            try: d = fetch(page + 'files/' + f)
            except Exception as e: print(f'  {f}: {e}'); continue
            got = hashlib.sha256(d).hexdigest()
            if got != sha: print(f'  {f}: served {got[:12]}, tested {sha[:12]} (waiting)'); continue
            msg = ''
            if f.endswith('.b84'):
                app = app_bytes(d)
                miss = [u for u in units if UNIT.get(u) and not all(m in app for m in MARKERS[UNIT[u]])]
                extra = [u for u in ('collisions', 'circular') if ed == 'physics' and u not in units and any(m in app for m in MARKERS[u])]
                if miss or extra: print(f'FAILED {f}: units missing {miss}, unexpected {extra}'); return 1
                msg = f' {ed} {code} ({", ".join(units) or "none"})'
            print(f'LIVE {f}: SHA-256 {sha}{msg}')
            del left[f]
        if left: time.sleep(20)
    if left:
        print('FAILED: not served as tested within 10 minutes: ' + ', '.join(left)); return 1
    print(f'live_check: OK, {len(want)} files at {page} are the tested ones')
    return 0


if __name__ == '__main__':
    sys.exit(main())
