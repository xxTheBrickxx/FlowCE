#!/usr/bin/env python3
"""The personal edition's page, from upstream's (site/build.sh's _site): what talks to upstream's services goes
(the visitor counter, the live chat and the bug report form, both on upstream's Firebase), the page says whose
edition it is and which units it has. The installer, its backup and erase prompts and the add-ons stay as they are.
usage: site_personalize.py <_site dir> <release name> <repo url or ''>"""
import hashlib, json, pathlib, re, sys
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2] / 'site'))
import packs  # (site/packs.py: an app's size in a bundle)
packs_max = 2818045

site, rel, repo = pathlib.Path(sys.argv[1]), sys.argv[2], (sys.argv[3] if len(sys.argv) > 3 else '')
p = site / 'index.html'
s = p.read_text(encoding='utf-8')
n0 = len(s)

def cut(pattern, flags=re.S, need=1):
    global s
    s, k = re.subn(pattern, '', s, flags=flags)
    if k < need:
        raise SystemExit(f'site_personalize: nothing matched {pattern[:60]!r} (upstream page changed?)')

cut(r'<!-- visits and installs, counted by GoatCounter[^>]*-->\s*')
cut(r'<script data-goatcounter=[^>]*></script>\s*')
cut(r'<script type="module" src="chat\.js[^"]*"></script>\s*')
cut(r'<!-- the live chat \(chat\.js\).*?</aside>\s*')
cut(r'<section id="report" class="wrap">.*?</section>\s*')
cut(r'\s*<a href="#report">Report a bug</a>')
cut(r'\s*<a href="chat\.html">Live chat</a>')
cut(r'<p class="fine">Something else, or a wrong answer\?.*?</p>\s*')
s = re.sub(r'<p class="faq-more">.*?</p>', '<p class="faq-more">Questions about the Calc 3 unit or the Physics edition: see the project\'s CLAUDE.md, tests/calc3 and tests/physics.</p>', s, count=1, flags=re.S)
s = s.replace('<title>FlowCE: calculus on your TI-84 Plus CE</title>', '<title>FlowCE personal edition</title>', 1)
s = s.replace('<a class="wordmark" href="#">Flow<span>CE</span></a>', '<a class="wordmark" href="#">Flow<span>CE</span> <small>personal</small></a>', 1)
if repo:
    s = s.replace('<a href="https://github.com/tommyb3ll/FlowCE">GitHub</a>', f'<a href="{repo}">GitHub</a>', 1)
banner = ('<p class="pill" style="display:block;margin:0 0 12px">Personal edition ({rel}) of '
          '<a href="https://github.com/tommyb3ll/FlowCE">FlowCE</a>, in three editions (pick one above): <strong>Math</strong> adds <strong>more &rarr; Calc 3 &rarr; Sets 32&ndash;38</strong>; '
          'or tick <strong>Calc 3: Extrema &amp; Optimization</strong> (its own bundle: the quiz guide opens at launch, with a question search, on its own: no room for another add-on beside it); '
          '<strong>AP Physics C: Mechanics</strong> opens on its physics guide, with the units you tick: Momentum, Impulse &amp; Collisions; Uniform Circular Motion; <strong>Aerospace Engineering</strong> opens on its Aerospace menu (Unit 1: Aerospace Fundamentals). '
          'Math\'s standard bundle is Calc 3 with Differential equations (Calc 3 takes Statistics\' place: both don\'t fit). '
          'A box you tick stays ticked: a combination without a bundle says why (its size, the limit) and offers the ones that exist. '
          'Not an official FlowCE release.</p>').format(rel=rel)
s = s.replace('<section class="hero wrap">\n  <div class="hero-text">\n', '<section class="hero wrap">\n  <div class="hero-text">\n    ' + banner + '\n', 1) \
    if '<section class="hero wrap">\n  <div class="hero-text">\n' in s else \
    s.replace('<section class="hero wrap">\r\n  <div class="hero-text">\r\n', '<section class="hero wrap">\r\n  <div class="hero-text">\r\n    ' + banner + '\r\n', 1)

# ---- the two editions (Math, AP Physics C: Mechanics), picked at the top of the page, before connecting: each its own
# bundle (FlowCE.b84, FlowCE-Physics.b84), version, app size and direct download; installer.js sends the one picked
vers = {}
vf = pathlib.Path('releases') / rel / 'versions.txt'
if vf.exists():
    for line in vf.read_text().split('\n'):
        if line.strip(): f, v = line.split(); vers[f] = v
math_ver, phys_ver, aero_ver = vers.get('FlowCE.b84', rel), vers.get('FlowCE-Physics.b84', ''), vers.get('FlowCE-Aerospace.b84', '')
cut(r'<div class="pick" role="radiogroup" aria-label="Version to install">.*?</div>\s*')
cut(r'\s*<div class="show-pick" role="group" aria-label="Show">.*?</div>')
cut(r"\s*document\.getElementById\('hero-install'\)\.addEventListener\('click', \(\) => \{.*?\}\);")  # (it picked the Math edition)
prev = (repo or 'https://github.com/xxTheBrickxx/FlowCE') + '/releases'
chooser = f"""<section id="edition" class="wrap" style="padding-top:18px">
  <h2>Choose your edition</h2>
  <div class="pick" role="radiogroup" aria-label="Edition to install">
    <label class="opt ed-opt">
      <input type="radio" name="build" value="normal" checked>
      <span class="opt-head"><strong>Math</strong> <span class="ver" data-ver="normal"></span></span>
      <span class="opt-text">FlowCE with Calc 3: more &rarr; Calc 3 &rarr; Sets 32&ndash;38 and its Test Guide, and FlowCE's math tools. Add-ons below change what's in it, among them <strong>Calc 3: Extrema &amp; Optimization</strong> (the quiz guide: Lagrange, least squares, absolute and local extrema, optimization, critical points, bonus geometry; search by a question's first words; installed on its own).</span>
    </label>
    <label class="opt ed-opt">
      <input type="radio" name="build" value="physics">
      <span class="opt-head"><strong>AP Physics C: Mechanics</strong> <span class="ver" data-ver="physics"></span></span>
      <span class="opt-text">Opens on the physics guide. Units (tick them below): Momentum, Impulse &amp; Collisions; Uniform Circular Motion (Solve by situation, FRQ Coach, Formulas &amp; diagrams). Physics Math Tools always. No Calc 3.</span>
    </label>
    <label class="opt ed-opt">
      <input type="radio" name="build" value="aerospace">
      <span class="opt-head"><strong>Aerospace Engineering</strong> <span class="ver" data-ver="aerospace"></span></span>
      <span class="opt-text">Opens on the Aerospace menu. Unit 1 (tick it below): lift, drag, q, L/D and every inverse; atmosphere (ISA, NASA classroom model); weight &amp; balance and CG corrections; centroids; VOR instrument; unit conversion. Any units in, every step shown.</span>
    </label>
  </div>
  <p id="ed-info" aria-live="polite" style="margin:10px 0 6px"></p>
  <p class="fine"><strong>Switching editions replaces the other one.</strong> Both are the app <em>FlowCE</em> and each takes about 2.8 MB of the calculator's archive, so the other edition never fits beside it: when you connect, the page reads the free memory and, if the edition you picked doesn't fit, asks you to confirm the erase (the checkbox under Install). It then resets the calculator's archive (MEM &rarr; Reset &rarr; Archive &rarr; Both): every app, the installed FlowCE edition included, and every archived variable or program is deleted. The install itself ends with &ldquo;RAM Cleared&rdquo;, so programs and variables in RAM go too. Back up with TI Connect CE first. On OS 5.8.5 the page's v3 installer also erases RAM, apps and archive, after the same confirmation.</p>
  <p class="fine">Earlier releases stay downloadable: <a href="{prev}">GitHub releases</a> (personal-3: the Math edition as it was, the same FlowCE.b84 as here; personal-4: the first Physics edition, collisions only).</p>
</section>
"""
if '<main>\n' in s: s = s.replace('<main>\n', '<main>\n' + chooser, 1)
else: s = s.replace('<main>\r\n', '<main>\r\n' + chooser.replace('\n', '\r\n'), 1)
if 'id="edition"' not in s:
    raise SystemExit('site_personalize: no <main> for the edition chooser')
eds = {}
for key, f, title, ver in (('normal', 'FlowCE.b84', 'Math', math_ver), ('physics', 'FlowCE-Physics.b84', 'AP Physics C: Mechanics', phys_ver), ('aerospace', 'FlowCE-Aerospace.b84', 'Aerospace Engineering', aero_ver)):
    b = site / 'files' / f
    if b.exists():
        eds[key] = {'title': title, 'file': f, 'version': ver, 'size': packs.app_size(b), 'sha256': hashlib.sha256(b.read_bytes()).hexdigest()}
(site / 'files' / 'editions.json').write_text(json.dumps(eds, indent=1) + '\n')

# ---- the catalogs (installer.js: each edition's boxes): Math's add-ons in packs.json (site/packs.py; here each build's
# SHA-256 and the sizes measured for combinations that don't fit), the Physics units in physics.json (releases/<rel>/
# physics-sizes.txt: tools/personal/physics_build.sh), both in catalog.json (tools/personal/catalog_check.py compares
# it with the live page's: no unit or file offered before may disappear)
MEASURED = json.loads((pathlib.Path(__file__).parent / 'too_big.json').read_text())
sha = lambda f: hashlib.sha256((site / 'files' / f).read_bytes()).hexdigest()
pj = site / 'files' / 'packs.json'
pk = json.loads(pj.read_text())
for c, b in pk['builds'].items():
    b['sha256'] = sha(b['file'])
    if b['file'] in vers: b['version'] = vers[b['file']]
pk['too_big'] = {c: n for c, n in MEASURED.get('math', {}).items() if c not in pk['builds']}
# (Calc 3: Extrema & Optimization: its own app, with no room for an add-on: each combination with it and add-ons gets
# a lower bound, its measured size plus each add-on's measured cost, shown as such: never built)
if 'extrema' in pk['packs']:
    ix = pk['packs'].index('extrema')
    ex = next((b for c, b in pk['builds'].items() if c[ix] == '1' and c.count('1') == 1), None)
    if ex:
        others = [p for p in pk['packs'] if p != 'extrema']
        for m in range(1, 1 << len(others)):
            ps = [p for i, p in enumerate(others) if m >> i & 1]
            c = ''.join('1' if p in ps or p == 'extrema' else '0' for p in pk['packs'])
            if c in pk['builds']: continue
            pk['too_big'][c] = {'min': ex['size'] + sum(MEASURED['extrema_with'][p] for p in ps),
                                'why': 'Extrema & Optimization is its own app (' + format(ex['size'], ',') + ' bytes) with ' + format(packs_max - ex['size'], ',') + ' bytes to spare; ' + ', '.join(f"{p} adds {MEASURED['extrema_with'][p]:,}" for p in ps)}
pj.write_text(json.dumps(pk, indent=1) + '\n')
ph = {'packs': ['collisions', 'circular'], 'default': '11', 'max': packs_max, 'builds': {}, 'too_big': {}}
sz = pathlib.Path('releases') / rel / 'physics-sizes.txt'
if sz.exists():
    for line in sz.read_text().split('\n'):
        f = line.split()
        if len(f) < 5: continue
        c, size, fits, name = f[0], int(f[1]), f[3], f[4]
        if fits == 'fits' and (site / 'files' / name).exists():
            ph['builds'][c] = {'file': name, 'size': packs.app_size(site / 'files' / name), 'sha256': sha(name), 'version': vers.get(name, '')}
        else:
            ph['too_big'][c] = size
    for c, n in MEASURED.get('physics', {}).items():
        if c not in ph['builds']: ph['too_big'].setdefault(c, n)
    if ph['default'] not in ph['builds']:
        raise SystemExit('site_personalize: no bundle for the Physics default (both units)')
    (site / 'files' / 'physics.json').write_text(json.dumps(ph, indent=1) + '\n')
ae = {'packs': ['aero1'], 'default': '1', 'max': packs_max, 'builds': {}, 'too_big': {}}
if (site / 'files' / 'FlowCE-Aerospace.b84').exists():
    ae['builds']['1'] = {'file': 'FlowCE-Aerospace.b84', 'size': packs.app_size(site / 'files' / 'FlowCE-Aerospace.b84'), 'sha256': sha('FlowCE-Aerospace.b84'), 'version': aero_ver}
    (site / 'files' / 'aerospace.json').write_text(json.dumps(ae, indent=1) + '\n')
(site / 'files' / 'catalog.json').write_text(json.dumps({'release': rel, 'editions': {'math': pk, **({'physics': ph} if ph['builds'] else {}), **({'aerospace': ae} if ae['builds'] else {})},
                                                        'files': sorted(x.name for x in (site / 'files').glob('*.b84'))}, indent=1) + '\n')
if 'Personal edition (' not in s:
    raise SystemExit('site_personalize: the banner found no place (upstream page changed?)')
for bad in ('gc.zgo.at', 'chat.js', 'firebase', 'id="bug-form"'):
    if bad in s:
        raise SystemExit(f'site_personalize: {bad} still in index.html')
p.write_text(s, encoding='utf-8')
for f in ('chat.html', 'chat.js'):
    (site / f).unlink(missing_ok=True)
(site / 'files' / 'version.txt').write_text(math_ver + '\n')
if phys_ver: (site / 'files' / 'version-physics.txt').write_text(phys_ver + '\n')
if aero_ver: (site / 'files' / 'version-aerospace.txt').write_text(aero_ver + '\n')
print(f'personalized {p} ({n0} -> {len(s)} chars), chat and counter removed, version {rel}')
