#!/usr/bin/env python3
"""Independent check of tests/physics/cases.txt: each case's expected values worked out here with SymPy from
the textbook formulas (written separately from steps_ph.inc's plans), then compared with what the host build
answers (every name=value it prints; units and the decimal after the exact value set aside).
usage (Windows): python tests/physics/independent_check.py"""
import pathlib, re, sys
import sympy as sp
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from run_phys_tests import form_call, host, REPO

m, v, v0 = sp.symbols('m v v0', positive=True)
g = sp.Rational(49, 5)  # 9.8
R = sp.Rational
deg = sp.pi / 180


def compass(x, y):
    """the angle from the east-west axis, degrees, 2 decimals, and the words"""
    a = sp.atan(sp.Abs(y) / sp.Abs(x)) * 180 / sp.pi
    return round(float(a), 2)


def elastic(m1, u1, m2, u2):
    return ((m1 - m2) * u1 + 2 * m2 * u2) / (m1 + m2), ((m2 - m1) * u2 + 2 * m1 * u1) / (m1 + m2)


# expected values by case: the line's left side (as in cases.txt) -> {name: value}
t, x = sp.symbols('t x')
X = sp.symbols('X', positive=True)
E = {
    '1 | 3 | -7 | 3': {'p_f-p_i': 3 * 3 - 3 * (-7)},
    '2 | 3 | -7 | 3': {'abs(p_f-p_i)': abs(3 * 3 - 3 * (-7))},
    '3 | 3 | -7 | 3': {'abs(p_f)-abs(p_i)': abs(3 * 3) - abs(3 * -7)},
    '17 | 0.5 | 6.4 | -3.6 | 0.05': {'J_net': R(1, 2) * (R(-36, 10) - R(64, 10)), 'F_net': R(1, 2) * (R(-36, 10) - R(64, 10)) / R(5, 100)},
    '20 | 10+6t^2 | 0 | 5 | 30 |': {'J': sp.integrate(10 + 6 * t**2, (t, 0, 5)), 'v_f': sp.integrate(10 + 6 * t**2, (t, 0, 5)) / 30},
    '22 | (0,0),(2,4),(4,0),(6,-2) | 2 | -1': {'J': 6, 'v_f': -1 + R(6, 2)},
    '34 | m | v | 3m |': dict(zip(['v_1f', 'v_2f'], elastic(m, v, 3 * m, 0))),
    '37 | 8 | 10,E | 3 | 20,S': {'abs(v)': sp.sqrt((80 / sp.Integer(11))**2 + (-60 / sp.Integer(11))**2), 'theta': compass(80, -60)},
    '42 | 3m/4 | -v_0/2 | m/4 | v_0': {'v_2': sp.solve(sp.Eq(m * v0, R(3, 4) * m * (-v0 / 2) + m / 4 * sp.Symbol('w')), sp.Symbol('w'))[0]},
    '50 | 6 | 6 | 6 | 5': {'v_2a': elastic(6, 5, 6, 0)[1], 'v_23': 6 * elastic(6, 5, 6, 0)[1] / 12},
    '51 | 1 | 4 | 1 | 0 | 100': {'v': R(4, 2), 'U': R(16, 2) - R(2 * 4, 2), 'x_max': sp.sqrt(2 * 4 / sp.Integer(100))},
    '4 | 0.2 | -5 | 4 | 0.01': {'F_net': R(2, 10) * 9 / R(1, 100)},
    '5 | 0.2 | -5 | 4 | 0.01 |': {'F_c': (R(2, 10) * 9 + R(2, 10) * g * R(1, 100)) / R(1, 100)},
    '6 | 0.2 | -5 | 4': {'J_c': R(2, 10) * 9},
    '7 | 2 | 3 | -10': {'v_f': (-10 + 2 * 3) / sp.Integer(2)},
    '8 | 0.2 | -5 | 4 | 180': {'dt': R(2, 10) * 9 / 180},
    '9 | 2 | -3 | 10 | 0.5 |': {'v_f': -3 + (10 - 2 * g) * R(1, 2) / 2},
    '10 | 0.5 | 1.25 | 0.8 |': {'J_net': R(1, 2) * (sp.sqrt(2 * g * R(4, 5)) + sp.sqrt(2 * g * R(5, 4)))},
    '11 | 0.5 | 1.25 | 0.8 | 0.01 |': {'F_c': (R(1, 2) * (sp.sqrt(2 * g * R(4, 5)) + sp.sqrt(2 * g * R(5, 4))) + R(1, 2) * g * R(1, 100)) / R(1, 100)},
    '12 | 4 |': {'h': sp.Integer(16) / (2 * g)},
    '13 | 5 |': {'v': sp.sqrt(2 * g * 5)},
    '14 | 0.5 | 6.4 | -3.6': {'p_f-p_i': R(1, 2) * (R(-36, 10) - R(64, 10))},
    '15 | 0.5 | 6.4 | -3.6': {'abs(p_f-p_i)': abs(R(1, 2) * (R(-36, 10) - R(64, 10)))},
    '16 | 0.5 | 6.4 | -3.6': {'abs(p_f)-abs(p_i)': R(1, 2) * (R(36, 10) - R(64, 10))},
    '18 | 2 | 3 | -10': {'v_f': -2},
    '19 | 10+6t^2 | | 5': {'J': 300},
    '21 | (0,0),(2,4),(4,0),(6,-2)': {'J': 6},
    '23 | (0,0),(2,4),(4,0),(6,-2) | 2 | -1': {'W': R(2, 2) * 2**2 - R(2, 2) * 1},
    '24 | (0,0),(1,5),(3,0) | -1': {'J': -(R(5, 2) + 5)},
    '25 | 2 | 3t^2-2t | 2': {'F': 2 * sp.diff(3 * t**2 - 2 * t, t).subs(t, 2)},
    '26 | 2 | 3 | 5': {'W': R(2, 2) * 25 - R(2, 2) * 9},
    '27 | 6x^2-2x | | 2': {'W': sp.integrate(6 * x**2 - 2 * x, (x, 0, 2))},
    '28 | 6x^2-2x | | 2 | 3 |': {'v_f': sp.sqrt(2 * sp.integrate(6 * x**2 - 2 * x, (x, 0, 2)) / 3)},
    '29 | 2 | 3 | 1 |': {'v': R(6, 3)},
    '29 | 2 | 3 | 1 | 1': {'v': R(7, 3)},
    '29 | 2 | 3 | 1 | -3': {'v': R(3, 3)},
    '29 | 60 | 4 | 5 |': {'v': R(240, 65)},
    '30 | 2 | 3 | 1 |': {'K_lost': 9 - R(3 * 4, 2), 'K_lost/K_i': R(3, 9)},
    '31 | 2 | 3 | | 2': {'m_2': 1},
    '32 | 2 | 1 | | 2': {'v_1': 3},
    '33 | 2 | 3 | 1 | 2': {'v_2': 0},
    '34 | 1 | 3 | 1 | -2': dict(zip(['v_1f', 'v_2f'], elastic(1, 3, 1, -2))),
    '34 | 2 | 6 | 1 |': dict(zip(['v_1f', 'v_2f'], elastic(2, 6, 1, 0))),
    '35 | 2 | 3 | 1 | 0 | 1': {'v_2f': 6 - 2, 'K_lost': 9 - (1 + R(16, 2))},
    '36 | 2 | 3 | 1 | 0 | 4': {'v_1f': R(6 - 4, 2), 'K_lost': 9 - (1 + 8)},
    '38 | 2 | (3,0) | 1 | (0,0) | (1,1)': {'abs(v_2f)': sp.sqrt(4**2 + 2**2), 'theta': compass(4, -2)},
    '40 | 2 | 3,E | 1 | 4,N | y': {'p_x': 6},
    '41 | 15,N30E': {'abs(v)': 15, 'theta': compass(15 * sp.sin(30 * deg), 15 * sp.cos(30 * deg))},
    '42 | 2 | 3 | 1 |': {'v_2': -6},
    '43 | 1 | 3,E | 2 | 2,N | 1': {'abs(v_3)': 5, 'theta': compass(-3, -4)},
    '44 | 4 | 0.01 | 400': {'V': -R(1, 100) * 400 / (4 + R(1, 100)), 'v_b': 400 - R(1, 100) * 400 / (4 + R(1, 100))},
    '45 | 100 | 5 | 20 | 30': {'V': -5 * 20 * sp.cos(30 * deg) / 100},
    '46 | 2 | 1 | -3': {'v_2': 6, 'U': R(2 * 9, 2) + R(36, 2)},
    '47 | 2 | 3 | 1 | 0': {'v_cm': 2},
    '48 | 10 | 2 | 5': {'w': 2 + R(5, 10)},
    '49 | 2 | 0.5 | 4': {'K_1': R(16, 4), 'K_2': R(16, 1)},
    '52 | 2 | 3 | -50x-10x^3': {'x_max': [r for r in sp.solve(sp.integrate(50 * x + 10 * x**3, (x, 0, X)) - 9, X) if r.is_positive][0]},
    '53 | 0.01 | 2 | 300 |': {'V': R(3, 1) / (2 + R(1, 100)), 'h': (3 / (2 + R(1, 100)))**2 / (2 * g)},
    '54 | 0.01 | 2 | 0.2 |': {'V': sp.sqrt(2 * g * R(2, 10)), 'v': (2 + R(1, 100)) / R(1, 100) * sp.sqrt(2 * g * R(2, 10))},
    '55 | 0.02 | 0.5 | 1.25 | 3 |': {'v': 3 / sp.sqrt(2 * R(5, 4) / g), 'F': R(2, 100) * (3 / sp.sqrt(2 * R(5, 4) / g))**2 / 2 / R(1, 2)},
    '56 | 200 | 0.1 | 0.5 | 1.5': {'v_1': R(1, 10) * sp.sqrt(200 / R(1, 2)), 'v': R(1, 2) * R(1, 10) * sp.sqrt(400) / 2},
}
VERDICT = {'39 | (6,0) | (2,2) | (4,-2)': 'yes', '39 | (6,0) | (2,2) | (4,0)': 'no'}


def parse(ans):
    """name=value pieces of an answer: the exact value (before its decimal and unit)"""
    out = {}
    for piece in re.split(r',(?![^()]*\))', ans):
        if '=' not in piece: continue
        n, val = piece.split('=', 1)
        val = re.sub(r'\*\([^()]*\)$', '', val)  # (its unit)
        val = val.split('≈')[0].replace('^o', '')
        out[n.strip()] = val
    return out


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    keys = list(E) + list(VERDICT)
    calls = {}
    for k in keys:
        p = [s.strip() for s in k.split('|')]
        calls[k] = form_call(int(p[0]), p[1:])
    args = ['-k', '-p']
    for c in calls.values(): args += ['-e', c]
    out = host(args)
    got = {}
    for line in out.splitlines():
        mm = re.match(r'^(phy\(.*?\)) -> (.*)$', line)
        if mm: got[mm.group(1)] = mm.group(2).strip()
    bad = 0
    loc = {'m': m, 'v': v, 'v0': v0, 'sqrt': sp.sqrt, 'pi': sp.pi}
    for k in keys:
        a = got.get(calls[k], '')
        if k in VERDICT:
            ok = parse(a).get('possible') == VERDICT[k]
            bad += not ok
            print(('ok   ' if ok else 'FAIL ') + k + '  ->  ' + a)
            continue
        vals = parse(a)
        msgs = []
        for n, want in E[k].items():
            if n not in vals: msgs.append(f'{n} missing'); continue
            try:
                gv = sp.sympify(vals[n], locals=loc)
            except Exception as e:
                msgs.append(f'{n}: unreadable {vals[n]!r}'); continue
            if n == 'theta':
                ok = abs(float(gv) - want) < 0.006
            else:
                d = sp.simplify(gv - sp.nsimplify(want) if not isinstance(want, sp.Basic) else gv - want)
                ok = d == 0 or (d.is_number and abs(complex(d)) < 1e-9)
            if not ok: msgs.append(f'{n}: got {vals[n]}, want {want}')
        bad += bool(msgs)
        print(('ok   ' if not msgs else 'FAIL ') + k + '  ->  ' + a + ('' if not msgs else '\n       ' + '; '.join(msgs)))
    print(f'{len(keys) - bad}/{len(keys)} agree with the independent values')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
