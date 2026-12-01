#!/usr/bin/env python3
"""The personal edition's page, from upstream's (site/build.sh's _site): what talks to upstream's services goes
(the visitor counter, the live chat and the bug report form, both on upstream's Firebase), the page says whose
edition it is and which units it has. The installer, its backup and erase prompts and the add-ons stay as they are.
usage: site_personalize.py <_site dir> <release name> <repo url or ''>"""
import pathlib, re, sys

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
s = re.sub(r'<p class="faq-more">.*?</p>', '<p class="faq-more">Questions about the Calc 3 unit: see the project\'s CLAUDE.md and tests/calc3.</p>', s, count=1, flags=re.S)
s = s.replace('<title>FlowCE: calculus on your TI-84 Plus CE</title>', '<title>FlowCE personal edition</title>', 1)
s = s.replace('<a class="wordmark" href="#">Flow<span>CE</span></a>', '<a class="wordmark" href="#">Flow<span>CE</span> <small>personal</small></a>', 1)
if repo:
    s = s.replace('<a href="https://github.com/tommyb3ll/FlowCE">GitHub</a>', f'<a href="{repo}">GitHub</a>', 1)
banner = ('<p class="pill" style="display:block;margin:0 0 12px">Personal edition ({rel}) of '
          '<a href="https://github.com/tommyb3ll/FlowCE">FlowCE</a>: adds <strong>more &rarr; Calc 3 &rarr; Sets 32&ndash;38</strong>. '
          'The standard bundle here is Calc 3 with Differential equations: Calc 3 takes Statistics\' place, both don\'t fit. '
          'Open Add-ons to choose Statistics instead, or turn Calc 3 off for upstream\'s FlowCE 3.0 bundles, unchanged '
          '(in CEmu on OS 5.8.0.0022 upstream\'s standard bundle stopped at launch with ERR: BAD ADDRESS; the standard '
          'Calc 3 bundle here was tested there). '
          'Not an official FlowCE release.</p>').format(rel=rel)
s = s.replace('<section class="hero wrap">\n  <div class="hero-text">\n', '<section class="hero wrap">\n  <div class="hero-text">\n    ' + banner + '\n', 1) \
    if '<section class="hero wrap">\n  <div class="hero-text">\n' in s else \
    s.replace('<section class="hero wrap">\r\n  <div class="hero-text">\r\n', '<section class="hero wrap">\r\n  <div class="hero-text">\r\n    ' + banner + '\r\n', 1)
if 'Personal edition (' not in s:
    raise SystemExit('site_personalize: the banner found no place (upstream page changed?)')
for bad in ('gc.zgo.at', 'chat.js', 'firebase', 'id="bug-form"'):
    if bad in s:
        raise SystemExit(f'site_personalize: {bad} still in index.html')
p.write_text(s, encoding='utf-8')
for f in ('chat.html', 'chat.js'):
    (site / f).unlink(missing_ok=True)
(site / 'files' / 'version.txt').write_text(rel + '\n')
print(f'personalized {p} ({n0} -> {len(s)} chars), chat and counter removed, version {rel}')
