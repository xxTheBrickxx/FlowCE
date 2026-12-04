#!/usr/bin/env python3
"""Release check: nothing the live installer page offered may disappear from the page about to be published.
Compares the live page's catalog (files/catalog.json; for pages from before it: packs.json and editions.json, the
Physics edition then being Momentum, Impulse & Collisions alone) with _site's:
  - every unit offered in an edition is still offered there, and at least one bundle has it;
  - every bundle file the live page served is still in _site/files (direct links keep working);
  - every combination of _site's catalog points at a file that exists, with its SHA-256.
usage: python tools/personal/catalog_check.py <_site dir> [live page URL, default https://xxthebrickxx.github.io/FlowCE/]
Exit 1 if anything was dropped (the publish script stops)."""
import hashlib, json, pathlib, sys, urllib.request

PAGE = 'https://xxthebrickxx.github.io/FlowCE/'


def get(url):
    try:
        with urllib.request.urlopen(url + ('&' if '?' in url else '?') + 'nocache=1', timeout=60) as r:
            return json.loads(r.read())
    except Exception:
        return None


def offered(cat):
    """{edition: {unit: [files with it]}} and every file, from a catalog.json"""
    units, files = {}, set(cat.get('files', []))
    for ed, c in cat['editions'].items():
        u = units.setdefault(ed, {p: [] for p in c['packs']})
        for code, b in c['builds'].items():
            files.add(b['file'])
            for p, bit in zip(c['packs'], code):
                if bit == '1': u[p].append(b['file'])
    return units, files


def live_catalog(page):
    cat = get(page + 'files/catalog.json')
    if cat: return cat
    pk, eds = get(page + 'files/packs.json'), get(page + 'files/editions.json') or {}
    cat = {'editions': {}, 'files': []}
    if pk: cat['editions']['math'] = pk
    if 'physics' in eds:  # (personal-4: one Physics bundle, its one unit)
        cat['editions']['physics'] = {'packs': ['collisions'], 'default': '1', 'builds': {'1': {'file': eds['physics']['file']}}}
    for e in eds.values(): cat['files'].append(e['file'])
    return cat


def main():
    site = pathlib.Path(sys.argv[1])
    page = sys.argv[2] if len(sys.argv) > 2 else PAGE
    new = json.loads((site / 'files' / 'catalog.json').read_text())
    bad = []
    for ed, c in new['editions'].items():
        for code, b in c['builds'].items():
            f = site / 'files' / b['file']
            if not f.exists(): bad.append(f'{ed} {code}: {b["file"]} is not in {site}/files')
            elif b.get('sha256') and hashlib.sha256(f.read_bytes()).hexdigest() != b['sha256']: bad.append(f'{ed} {code}: {b["file"]} SHA-256 differs from the catalog')
    old = live_catalog(page)
    if not old['editions']:
        print(f'catalog_check: no catalog at {page} (first release?): only _site checked')
    nu, nf = offered(new)
    ou, of = offered(old)
    for ed, us in ou.items():
        for u in us:
            if u not in nu.get(ed, {}): bad.append(f'unit dropped: {ed} / {u} (offered at {page})')
            elif not nu[ed][u]: bad.append(f'unit {ed} / {u}: still listed, but no bundle has it')
    for f in sorted(of):
        if f not in nf and not (site / 'files' / f).exists(): bad.append(f'file dropped: {f} (its link at {page}files/{f} would break)')
    for ed, us in nu.items():
        print(f'{ed}: ' + ', '.join(f'{u} ({len(fs)} bundles)' for u, fs in us.items()))
    if bad:
        print('catalog_check: FAILED'); [print('  ' + b) for b in bad]
        return 1
    print(f'catalog_check: OK (every unit and file of {page} is still offered)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
