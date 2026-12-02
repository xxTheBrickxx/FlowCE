#!/usr/bin/env python3
"""Calc 3 unit regression: tests/calc3/cases.txt through the host build (tools/hostgiac, built in WSL by
tools/personal/hostbuild.sh), on the path the calculator's console takes (-k: KhiCAS's do_run, answer.cc's
answer_before, steps_c3.inc). Each case's fields become the call exactly as focus_menu.cc's af_call builds
it for a Calc 3 form (form_call below mirrors it). With --steps, each case's steps are printed too.
usage (Windows):  python tests/calc3/run_calc3_tests.py [--steps] [cases.txt]"""
import os, pathlib, re, subprocess, sys

REPO = pathlib.Path(__file__).resolve().parents[2]
DISTRO = os.environ.get('FLOWCE_WSL', 'Ubuntu-24.04')


def form_call(tool, fields):
    """focus_menu.cc af_call, k >= AF_C3: name(field,field,...); an empty field 0; a point (3,4) as [3,4];
    a list with a comma outside parentheses (x=1,y=2) as [x=1,y=2]"""
    out = []
    for i, v in enumerate(fields):
        v = re.sub(r'(?<![A-Za-z])deg(?![A-Za-z(])', '*pi/180', v)  # (a value in degrees: 9deg)
        if tool == 'rates3' and i == 4 and v:  # (units: as typed, a string)
            out.append('"' + v + '"'); continue
        if not v:
            out.append('0'); continue
        d, top, wrap = 0, False, v[0] == '('
        for j, ch in enumerate(v):
            d += 1 if ch in '([' else -1 if ch in ')]' else 0
            if d == 0 and ch == ',': top = True
            if d == 0 and j < len(v) - 1: wrap = False
        if wrap and ',' in v: out.append('[' + v[1:-1] + ']')
        elif top: out.append('[' + v + ']')
        else: out.append(v)
    return tool + '(' + ','.join(out) + ')'


def wslpath(p):
    p = str(p).replace('\\', '/')
    return '/mnt/' + p[0].lower() + p[2:]


def host(args):
    f = REPO / 'tools' / 'personal' / f'.args_py{os.getpid()}'
    f.write_bytes(b''.join(a.encode('utf-8') + b'\0' for a in args))
    try:
        r = subprocess.run(['wsl.exe', '-d', DISTRO, '--', 'bash', '-c',
                            f'xargs -0 -a {wslpath(f)} $HOME/flowce/hostgiac/bin/hostgiac-${{HGV:-worktree}}'],
                           capture_output=True)
    finally:
        f.unlink()
    return r.stdout.decode('utf-8', 'replace').replace('\0', '')


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    steps = '--steps' in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith('--')]
    cases = []
    for line in (pathlib.Path(files[0]) if files else REPO / 'tests' / 'calc3' / 'cases.txt').read_text(encoding='utf-8').splitlines():
        if not line.strip() or line.lstrip().startswith('#'): continue
        lhs, want = line.split('=>', 1)
        parts = [p.strip() for p in lhs.split('|')]
        cases.append((form_call(parts[0], parts[1:]), want.strip()))
    args = ['-k', '-p']
    for c, _ in cases: args += ['-e', c]
    got = {}
    for l in host(args).splitlines():
        if ' -> ' in l:
            k, v = l.split(' -> ', 1)
            got[k.strip()] = v.strip()
    fails = 0
    for c, want in cases:
        g = got.get(c, '(no output)')
        ok = g == want
        fails += not ok
        print(('PASS ' if ok else 'FAIL ') + c + ('' if ok else f'\n     got:  {g}\n     want: {want}'))
    if steps:
        a = []
        for c, _ in cases: a += ['-e', c]
        print(host(['-S'] + a))
    print(f'{len(cases) - fails}/{len(cases)} passed')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
