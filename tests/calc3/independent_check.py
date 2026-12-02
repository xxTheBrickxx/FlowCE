#!/usr/bin/env python3
"""Independent check (SymPy, not giac) of the Calc 3 worksheet's expected answers.
Run: python tests/calc3/independent_check.py   -> prints each check, exits 1 on a mismatch."""
from sympy import symbols, exp, sqrt, simplify, diff, pi, Rational, Matrix, E, nsimplify, expand

x, y, z, t, s, r, h = symbols('x y z t s r h')
fails = 0
def check(name, got, want):
    global fails
    ok = simplify(got - want) == 0
    fails += not ok
    print(('PASS ' if ok else 'FAIL ') + name + f': {got}  (want {want})')

# implicit: x^2+xy+y^2=7 at (1,2): y' = -F_x/F_y
F = x**2 + x*y + y**2 - 7
check('implicit point on curve', F.subs({x: 1, y: 2}), 0)
check('implicit y\'(1,2)', (-diff(F, x) / diff(F, y)).subs({x: 1, y: 2}), Rational(-4, 5))

# chain rule: w=x^2y+3y^2, x=t^2, y=e^t
w = x**2*y + 3*y**2
wt = diff(w.subs({x: t**2, y: exp(t)}), t)
check('chain dw/dt', wt, exp(t)*(4*t**3 + t**4) + 6*exp(2*t))
check('chain at t=2', wt.subs(t, 2), 48*E**2 + 6*E**4)
# the recap's C1 typo is invisible at t=1: show the two forms agree there only by coincidence check
# (we just confirm the correct form; a wrong form equal at t=1 would pass a t=1-only test)

# two parameters: w=x^2y, x=s+t, y=s-t
w2 = (x**2*y).subs({x: s + t, y: s - t})
check('w_s', expand(diff(w2, s)), 3*s**2 + 2*s*t - t**2)
check('w_t', expand(diff(w2, t)), s**2 - 2*s*t - 3*t**2)

# directional derivative: f=x^2+y^2 at (3,4) toward (0,0)
f = x**2 + y**2
g = Matrix([diff(f, x), diff(f, y)]).subs({x: 3, y: 4})
u = Matrix([0 - 3, 0 - 4]); u = u / u.norm()
check('D_u f toward origin', g.dot(u), -10)
check('reversed direction', g.dot(-u), 10)

# gradient: T = x/(x^2+y^2) at (3,4)
T = x / (x**2 + y**2)
gT = Matrix([diff(T, x), diff(T, y)]).subs({x: 3, y: 4})
check('|grad T|', gT.norm(), Rational(1, 25))
uu = gT / gT.norm()
check('ascent x', uu[0], Rational(7, 25)); check('ascent y', uu[1], Rational(-24, 25))

# linear estimate: f=sqrt(x^2+y^2) (3,4)->(3.01,3.99)
f3 = sqrt(x**2 + y**2)
df = (diff(f3, x)*Rational(1, 100) + diff(f3, y)*Rational(-1, 100)).subs({x: 3, y: 4})
check('df', df, Rational(-2, 1000))
check('L', f3.subs({x: 3, y: 4}) + df, Rational(4998, 1000))

# related rates: V=pi r^2 h
rt, ht = symbols('rt ht')
Vt = diff(pi*r**2*h, r)*rt + diff(pi*r**2*h, h)*ht
check("V'", Vt.subs({r: 3, h: 8, rt: Rational(1, 2), ht: -1}), 15*pi)

# --- the Test Guide's nine CEmu problems not covered above
from sympy import cos, sin, symbols as _sy
th = _sy('th')
G = x**2 + y**2 + z**2 - 14
check('z_x at (1,2,3)', (-diff(G, x) / diff(G, z)).subs({x: 1, y: 2, z: 3}), Rational(-1, 3))
check('z_y at (1,2,3)', (-diff(G, y) / diff(G, z)).subs({x: 1, y: 2, z: 3}), Rational(-2, 3))
wp = (x**2 + y**2).subs({x: r*cos(th), y: r*sin(th)})
check('polar w_r', simplify(diff(wp, r)), 2*r)
check('polar w_theta', simplify(diff(wp, th)), 0)
f4 = x**2*y
g4 = Matrix([diff(f4, x), diff(f4, y)]).subs({x: 1, y: 2})
check('D_u at 60 degrees', g4.dot(Matrix([cos(pi/3), sin(pi/3)])), (4 + sqrt(3))/2)
check('frustum dV/dt', (pi/3*(diff(h*(x**2+x*y+y**2), h)*3 + diff(h*(x**2+x*y+y**2), x)*2 + diff(h*(x**2+x*y+y**2), y)*(-1))).subs({x: 12, y: 5, h: 8}), 325*pi)
print('all independent checks passed' if not fails else f'{fails} FAILED')
raise SystemExit(1 if fails else 0)
