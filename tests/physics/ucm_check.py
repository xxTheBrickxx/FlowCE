#!/usr/bin/env python3
"""Independent check of tests/physics/ucm_cases.txt (uniform circular motion): each case's numbers worked out
here with SymPy from the physics (not from steps_ph_ucm.inc), then compared with the answers the cases expect.
usage: python tests/physics/ucm_check.py"""
import pathlib, re, sys
from sympy import pi, sqrt, sin, cos, tan, atan, acos, nsolve, Symbol, N, Rational as Q

g = Q(98, 10)
d = lambda x: x * pi / 180
deg = lambda r: r * 180 / pi
x = Symbol('x')
L_, r_, th = Q(1, 2), Q(1, 5), d(30)
R_rod = r_ + L_ * sin(th); v_rod = sqrt(g * R_rod * tan(th))
v_fixed = v_rod
t2 = nsolve(tan(x) * g * (Q(1, 10) + L_ * sin(x)) - v_fixed**2, x, 0.6)
bowl = lambda Rb, f: acos(g / ((2 * pi * f)**2 * Rb))
# key: the case's call as written in the cases file (row | fields), value: {answer: expected number}
E = {
 '57 | 2s |': dict(P=2, f=0.5, omega=pi, rpm=30),
 '57 | 33rpm | 0.5': dict(P=60 / Q(33), f=0.55, omega=2 * pi * 0.55, v=2 * pi * 0.5 * 0.55),
 '58 | 3 | 2Hz': dict(R=3 / (4 * pi)),
 '59 | 2.5 | 2s | 1': dict(t=5, s=2 * pi * 2.5, disp=2),
 '60 | 0.20 | 3.0 | 1.2': dict(a_r=7.5, F_net=1.5),                       # MC 3, 4
 '61 | 4rad/s | 0.5': dict(a_r=8, v=2),
 '62 | 1.5 | 0.2 | 1.2': dict(v=3),
 '63 | 1 | 2 | 4': {'a_new/a_old': 1, 'F_new/F_old': 1},                  # MC 12: unchanged
 '64 | 1 | 2': {'a_new/a_old': 2, 'v_new/v_old': 2},
 '65 | 1 | 1 | 0.5': {'v_new/v_old': 1 / sqrt(2)},                         # MC 11: down by sqrt 2
 '67 | 2*t^2+t | 0.5 | 1': dict(omega_1=5, alpha_1=4, a_t=2, a_r=12.5, a=sqrt(2**2 + 12.5**2)),
 '69 | 0.8 | 50 |': dict(v_max=sqrt(0.8 * g * 50)),
 '70 | 3 | 1.2 |': dict(mu_min=9 / (g * 1.2)),
 '71 | 20 | 0.8 |': dict(R_min=400 / (0.8 * g)),
 '72 | 0.8 | 2 |': dict(omega_c=sqrt(0.8 * g / 2), f_c=sqrt(0.8 * g / 2) / (2 * pi), P_c=2 * pi / sqrt(0.8 * g / 2), rpm_c=60 * sqrt(0.8 * g / 2) / (2 * pi)),
 '73 | 0.8 | 5s |': dict(R_max=0.8 * g / (2 * pi / 5)**2),
 '74 | 2 | 2 | 5s | 0.8 | 0.5': dict(f=2 * (2 * pi / 5)**2 * 2),              # MC 25: 6.3 N, below mu_s m g = 15.7
 '74 | 2 | 2 | 1s | 0.8 | 0.5': dict(f=0.5 * 2 * g),                          # needs 79 N > 15.7: slides, kinetic
 '75 | 0.4 | 0.1 | 0.05 |': dict(omega_1=sqrt(0.4 * g / 0.1), omega_2=sqrt(0.4 * g / 0.05), v_1=sqrt(0.4 * g * 0.1), v_2=sqrt(0.4 * g * 0.05)),
 '76 | 15 | 50 |': dict(v=sqrt(g * 50 * tan(d(15)))),
 '77 | 20 | 100 |': dict(theta=deg(atan(400 / (g * 100)))),
 '78 | 20 | 15 |': dict(R=400 / (g * tan(d(15)))),
 '79 | 15 | 50 | 0.3 |': dict(v_min=0, v_0=sqrt(g * 50 * tan(d(15))), v_max=sqrt(g * 50 * (sin(d(15)) + 0.3 * cos(d(15))) / (cos(d(15)) - 0.3 * sin(d(15))))),
 '80 | 1000 | 15 | 50 | 25 |': dict(f=1000 * (625 / 50 * cos(d(15)) - g * sin(d(15))), F_N=1000 * (g * cos(d(15)) + 625 / 50 * sin(d(15)))),
 '81 | 20 | 100 | |': dict(a_r=4, theta_1=deg(atan(400 / (g * 100))), theta_2=deg(atan(400 / (g / 6 * 100)))),  # MC 9: same a_r
 '82 | 1000 | 15 | 50 |': dict(F_N=1000 * g - 1000 * 225 / 50),
 '82 | 1000 | 30 | 50 |': dict(F_N=1000 * g - 1000 * 900 / 50),            # negative: leaves the road
 '83 | 50 |': dict(v_max=sqrt(g * 50)),                                      # MC 17
 '84 | 1000 | 20 | 50 |': {'F_N': 1000 * g + 1000 * 400 / 50, 'F_N/(m*g)': 1 + 400 / (g * 50)},
 '85 | 70 | 2m*g | 10 |': dict(v=sqrt(g * 10)),
 '86 | 500 | 15 | 10 |': dict(F_N=500 * 225 / 10 - 500 * g, v_min=sqrt(g * 10)),   # MC 18
 '87 | 0.2 | 3 | 1 |': dict(F_T=0.2 * 9 - 0.2 * g, v_min=sqrt(g)),                  # MC 14: ma - mg
 '88 | 0.2 | 3 | 1 |': dict(F_T=0.2 * g + 0.2 * 9),
 '90 | 0.2 | 1 | 5.4222 | 180 |': dict(v=0, F_T=-0.2 * g, h=2),
 '90 | 0.2 | 1 | 5.4222 | 90 |': dict(v=sqrt(5.4222**2 - 2 * g), F_T=0.2 * (5.4222**2 - 2 * g), h=1),
 '91 | 2 |': dict(v_top=sqrt(2 * g), v_b=sqrt(5 * g * 2), h=5),
 '92 | 1 | 30 |': dict(R=0.5, v=sqrt(g * 0.5 * tan(d(30))), P=2 * pi * 0.5 / sqrt(g * 0.5 * tan(d(30)))),
 '93 | 1 | 1Hz |': dict(theta=deg(acos(g / (2 * pi)**2)), R=sin(acos(g / (2 * pi)**2))),
 '93 | 1 | 0.3Hz |': dict(theta=0, R=0),
 '94 | 0.2 | 30 |': dict(F_T=0.2 * g / cos(d(30))),
 '95 | 3 | 30 |': dict(R=9 / (g * tan(d(30)))),
 '96 | 0.5 | 0.2 | 30 | out |': dict(R=0.45, v=v_rod, P=2 * pi * R_rod / v_rod),    # FRQ 5c, 5d
 '97 | 0.1 | 3 | 0.5 |': dict(M=0.1 * 9 / (0.5 * g)),                               # MC 24: m v^2/(r g)
 '98 | 0.1 | 0.5 | 0.3 | 1.1s': dict(g=4 * pi**2 * 0.1 * 0.3 / (0.5 * 1.1**2)),
 '99 | 5 | 2 |': dict(t=sqrt(4 / g), x=5 * sqrt(4 / g)),
 '100 | 5 | 1.5 |': dict(dy=25 / (2 * g), y_max=1.5 + 25 / (2 * g), t_up=5 / g),
 '101 | 1 | 1.5 | 5 | right | ccw': dict(v_x=0, v_y=5, t=(5 + sqrt(25 + 2 * g * 1.5)) / g, dx=0, y_max=1.5 + 25 / (2 * g)),
 '102 | 0.1 | 2.5Hz |': dict(theta=deg(bowl(0.1, 2.5)), h=0.1 * (1 - cos(bowl(0.1, 2.5))), r=0.1 * sin(bowl(0.1, 2.5))),  # FRQ 6: 66.6 deg, 0.0603 m
 '102 | 0.1 | 1Hz |': dict(theta=0, h=0, r=0),
 '103 | 0.1 | 60 |': dict(omega=sqrt(g / (0.1 * cos(d(60)))), f=sqrt(g / 0.05) / (2 * pi), P=2 * pi / sqrt(g / 0.05)),
 '118 | | | | |': {},                                                                   # trials 1,2,3,5,6 (by hand: trial 4 off)
 '132 | 0.05,0.08,0.10,0.12 | 0.7096,0.8976,1.0035,1.0993 | |': dict(s_0=0.4),
 '133 | 0.4 | 0 | 0.003 |': dict(mu=0.4, f_max=0.4 * 0.003 * g),
 '133 | 2.5 | 1 | 0.003 |': dict(mu=0.4, f_max=0.4 * 0.003 * g),
 '136 | | | | |': dict(R=0.45, v=v_rod, P=2 * pi * R_rod / v_rod),
 '137 | | | | |': dict(P=2 * pi * R_rod / v_rod),
 '138 | | | | |': dict(v=v_rod, t_2=deg(t2)),                                        # FRQ 5e: larger angle
 '141 | | |': dict(theta=deg(bowl(0.1, 2.5)), h=0.1 * (1 - cos(bowl(0.1, 2.5))), r=0.1 * sin(bowl(0.1, 2.5))),
}


def nums(ans):
    out = {}
    for part in re.split(r',(?=[A-Za-z_][\w/()*]*=)', ans):
        if '=' not in part: continue
        k, v = part.split('=', 1)
        v = v.split('≈')[-1]
        m = re.match(r'\(?(-?[\d.]+(?:e-?\d+)?)\)?(?:\^o)?(?:\*\(.*\))?$', v.strip())
        if m: out[k] = float(m.group(1))
    return out


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    cases = {}
    for line in (pathlib.Path(__file__).parent / 'ucm_cases.txt').read_text(encoding='utf-8').splitlines():
        if line.startswith('#') or '=>' not in line: continue
        lhs, want = line.split('=>', 1)
        cases[lhs.strip()] = want.strip()
    bad = 0
    for key, exp in E.items():
        got = nums(cases.get(key, ''))
        for k, v in exp.items():
            v = float(N(v))
            gk = got.get(k)
            tol = 0.02 if k in ('theta', 'theta_1', 'theta_2', 't_2') else 1e-3 * max(1, abs(v))
            if gk is None or abs(gk - v) > tol:
                bad += 1; print(f'MISMATCH {key}: {k} expected {v:.6g}, case says {gk}')
    if '118' in str(E): assert cases['118 | | | | |'] == 'trials=1,2,3,5,6'
    print(f'{sum(len(e) for e in E.values()) - bad} values agree, {bad} mismatches')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
