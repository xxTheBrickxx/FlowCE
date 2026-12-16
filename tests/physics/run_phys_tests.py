#!/usr/bin/env python3
"""Physics edition regression: tests/physics/cases.txt through the host build (tools/hostgiac, built in WSL by
tools/personal/hostbuild.sh), on the path the calculator's console takes (-k: KhiCAS's do_run, answer.cc's
answer_before, steps_ph.inc). Each case's fields become the call exactly as focus_menu.cc builds it for a
Physics form (form_call below mirrors it): phy(k,"field",...), the fields as typed, v_0 written v0.
With --steps, each case's steps are printed too; --all prints every answer (no expectations).
usage (Windows):  python tests/physics/run_phys_tests.py [--steps] [cases.txt]"""
import os, pathlib, re, subprocess, sys

REPO = pathlib.Path(__file__).resolve().parents[2]
DISTRO = os.environ.get('FLOWCE_WSL', 'Ubuntu-24.04')


def form_call(k, fields):
    """focus_menu.cc's physics call: phy(k,"field",...); a subscript between letters and a digit or letter
    (v_0) joined (v0), as the form sends it; quotes dropped"""
    out = []
    for v in fields:
        v = re.sub(r'(?<=[A-Za-z])_(?=[A-Za-z0-9])', '', v).replace('"', '')
        out.append('"' + v + '"')
    return 'phy(' + ','.join([str(k)] + out) + ')'


def wslpath(p):
    p = str(p).replace('\\', '/')
    return '/mnt/' + p[0].lower() + p[2:]


def host(args):
    f = REPO / 'tools' / 'personal' / f'.args_py{os.getpid()}'
    f.write_bytes(b''.join(a.encode('utf-8') + b'\0' for a in args))
    try:
        r = subprocess.run(['wsl.exe', '-d', DISTRO, '--', 'bash', '-c',
                            f'xargs -0 -a {wslpath(f)} $HOME/flowce/hostgiac/bin/hostgiac-' + os.environ.get('HGV', 'worktree')],
                           capture_output=True)
    finally:
        f.unlink()
    return r.stdout.decode('utf-8', 'replace').replace('\0', '')


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    steps = '--steps' in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')]
    cases = []
    for line in (pathlib.Path(files[0]) if files else REPO / 'tests' / 'physics' / 'cases.txt').read_text(encoding='utf-8').splitlines():
        if not line.strip() or line.lstrip().startswith('#'): continue
        lhs, want = line.split('=>', 1)
        parts = [p.strip() for p in lhs.split('|')]
        cases.append((form_call(int(parts[0]), parts[1:]), want.strip()))
    args = ['-k', '-p']
    for c, _ in cases: args += ['-e', c]
    out = host(args)
    got = {}
    for line in out.splitlines():
        m = re.match(r'^(phy\(.*?\)) -> (.*)$', line)
        if m: got[m.group(1)] = m.group(2).strip()
    bad = 0
    for c, want in cases:
        g = got.get(c, '(no answer)')
        ok = g == want
        bad += not ok
        print(('ok   ' if ok else 'FAIL ') + c + '\n       ' + g + ('' if ok else '\n  want ' + want))
    if steps:
        sargs = []
        for c, _ in cases: sargs += ['-S', '-e', c]
        print(host(sargs))
    print(f'{len(cases) - bad}/{len(cases)} passed')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
