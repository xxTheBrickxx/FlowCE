#!/usr/bin/env python3
"""The personal edition's page, from upstream's (site/build.sh's _site): what talks to upstream's services goes
(the visitor counter, the live chat and the bug report form, both on upstream's Firebase), the page says whose
edition it is and which units it has. The installer, its backup and erase prompts and the add-ons stay as they are.
usage: site_personalize.py <_site dir> <release name> <repo url or ''>"""
import hashlib, json, pathlib, re, sys
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2] / 'site'))
import packs  # (site/packs.py: an app's size in a bundle)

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
          '<a href="https://github.com/tommyb3ll/FlowCE">FlowCE</a>, in two editions (pick one above): <strong>Math</strong> adds <strong>more &rarr; Calc 3 &rarr; Sets 32&ndash;38</strong>; '
          '<strong>AP Physics C: Mechanics</strong> opens on its physics guide. '
          'The standard bundle here is Calc 3 with Differential equations: Calc 3 takes Statistics\' place, both don\'t fit. '
          'Open Add-ons to choose Statistics instead, or turn Calc 3 off for upstream\'s FlowCE 3.0 bundles, unchanged '
          '(in CEmu on OS 5.8.0.0022 upstream\'s standard bundle stopped at launch with ERR: BAD ADDRESS; the standard '
          'Calc 3 bundle here was tested there). '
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
math_ver, phys_ver = vers.get('FlowCE.b84', rel), vers.get('FlowCE-Physics.b84', '')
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
      <span class="opt-text">FlowCE with Calc 3: more &rarr; Calc 3 &rarr; Sets 32&ndash;38 and its Test Guide, and FlowCE's math tools. Add-ons below change what's in it.</span>
    </label>
    <label class="opt ed-opt">
      <input type="radio" name="build" value="physics">
      <span class="opt-head"><strong>AP Physics C: Mechanics</strong> <span class="ver" data-ver="physics"></span></span>
      <span class="opt-text">Opens on the physics guide: Collisions and momentum first, then Physics Math Tools (solve, rearrange, d/dt, integrals, vectors, degrees, graph). No Calc 3.</span>
    </label>
  </div>
  <p id="ed-info" aria-live="polite" style="margin:10px 0 6px"></p>
  <p class="fine"><strong>Switching editions replaces the other one.</strong> Both are the app <em>FlowCE</em> and each takes about 2.8 MB of the calculator's archive, so the other edition never fits beside it: when you connect, the page reads the free memory and, if the edition you picked doesn't fit, asks you to confirm the erase (the checkbox under Install). It then resets the calculator's archive (MEM &rarr; Reset &rarr; Archive &rarr; Both): every app, the installed FlowCE edition included, and every archived variable or program is deleted. The install itself ends with &ldquo;RAM Cleared&rdquo;, so programs and variables in RAM go too. Back up with TI Connect CE first. On OS 5.8.5 the page's v3 installer also erases RAM, apps and archive, after the same confirmation.</p>
  <p class="fine">Earlier releases stay downloadable: <a href="{prev}">GitHub releases</a> (personal-3: the Math edition as it was, the same FlowCE.b84 as here).</p>
</section>
"""
if '<main>\n' in s: s = s.replace('<main>\n', '<main>\n' + chooser, 1)
else: s = s.replace('<main>\r\n', '<main>\r\n' + chooser.replace('\n', '\r\n'), 1)
if 'id="edition"' not in s:
    raise SystemExit('site_personalize: no <main> for the edition chooser')
eds = {}
for key, f, title, ver in (('normal', 'FlowCE.b84', 'Math', math_ver), ('physics', 'FlowCE-Physics.b84', 'AP Physics C: Mechanics', phys_ver)):
    b = site / 'files' / f
    if b.exists():
        eds[key] = {'title': title, 'file': f, 'version': ver, 'size': packs.app_size(b), 'sha256': hashlib.sha256(b.read_bytes()).hexdigest()}
(site / 'files' / 'editions.json').write_text(json.dumps(eds, indent=1) + '\n')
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
print(f'personalized {p} ({n0} -> {len(s)} chars), chat and counter removed, version {rel}')
