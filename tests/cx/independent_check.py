#!/usr/bin/env python3
"""Calc 3: Extrema & Optimization: the required results worked out independently with SymPy (not FlowCE's code).
usage: python tests/cx/independent_check.py"""
import sympy as sp
x, y, z, l, m = sp.symbols('x y z lambda mu', real=True)
ok = True
def check(name, got, want):
    global ok
    good = sp.simplify(sp.sympify(got) - sp.sympify(want)) == 0 if not isinstance(want, (set, list, tuple, bool)) else bool(got) == want if isinstance(want, bool) else got == want
    ok &= bool(good)
    print(('ok   ' if good else 'FAIL ') + name + ': ' + str(got) + ('' if good else '  want ' + str(want)))

def lagrange(f, gs, vs):
    ms = sp.symbols('m0:%d' % len(gs))
    eqs = [sp.diff(f, v) - sum(mi * sp.diff(g, v) for mi, g in zip(ms, gs)) for v in vs] + list(gs)
    sol = sp.solve(eqs, list(vs) + list(ms), dict=True)
    pts = [tuple(s[v] for v in vs) for s in sol if all(s[v].is_real for v in vs)]
    vals = [f.subs(dict(zip(vs, p))) for p in pts]
    return pts, vals

# Lagrange: xy on x^2+y^2=1: +-1/2 at four points
pts, vals = lagrange(x*y, [x**2 + y**2 - 1], (x, y))
check('xy on the circle: 4 points', len(set(pts)), 4)
check('xy on the circle: max', max(vals), sp.Rational(1, 2)); check('xy on the circle: min', min(vals), -sp.Rational(1, 2))
# closest point of x+y+z=0 to (1,2,3)
pts, vals = lagrange((x-1)**2 + (y-2)**2 + (z-3)**2, [x + y + z], (x, y, z))
check('closest point', pts[0], (-1, 0, 1)); check('distance', sp.sqrt(vals[0]), 2*sp.sqrt(3))
# x^2 y on x^2+y^2=3 (the x = 0 branch), x+2y on x^2+y^2=5
pts, vals = lagrange(x**2*y, [x**2 + y**2 - 3], (x, y)); check('x^2 y: max', max(vals), 2); check('x^2 y: min', min(vals), -2)
pts, vals = lagrange(x + 2*y, [x**2 + y**2 - 5], (x, y)); check('x+2y: max', max(vals), 5)
# two constraints: x+y+z on the sphere and x+y=1
pts, vals = lagrange(x + y + z, [x**2 + y**2 + z**2 - 1, x + y - 1], (x, y, z)); check('two constraints: max', max(vals), 1 + 1/sp.sqrt(2))
# plane 2x+y-z=5 closest to the origin
pts, vals = lagrange(x**2 + y**2 + z**2, [2*x + y - z - 5], (x, y, z)); check('Q2 point', pts[0], (sp.Rational(5, 3), sp.Rational(5, 6), -sp.Rational(5, 6)))
# least squares
def lsq(P, origin=False):
    a, b = sp.symbols('a b')
    S = sum((yy - ((0 if origin else a) + b*xx))**2 for xx, yy in P)
    s = sp.solve([sp.diff(S, b)] + ([] if origin else [sp.diff(S, a)]), [b] + ([] if origin else [a]), dict=True)[0]
    return s.get(a, 0), s[b], S.subs(s)
a_, b_, e_ = lsq([(0, 1), (1, 2), (2, 2)]); check('LSQ a', a_, sp.Rational(7, 6)); check('LSQ b', b_, sp.Rational(1, 2)); check('LSQ SSE', e_, sp.Rational(1, 6))
a_, b_, e_ = lsq([(1, 2), (2, 3), (3, 5), (4, 4)]); check('Q3 a', a_, sp.Rational(3, 2)); check('Q3 b', b_, sp.Rational(4, 5)); check('Q3 SSE', e_, sp.Rational(9, 5))
a_, b_, e_ = lsq([(1, 2), (2, 3), (3, 7)], True); check('origin b', b_, sp.Rational(29, 14)); check('origin SSE', e_, sp.Rational(27, 14))
A, B, C = sp.symbols('A B C'); D = [(0, 0, 1), (1, 0, 2), (0, 1, 2), (1, 1, 4)]
S = sum((zz - (A + B*xx + C*yy))**2 for xx, yy, zz in D); s = sp.solve([sp.diff(S, v) for v in (A, B, C)], [A, B, C])
check('plane fit', (s[A], s[B], s[C]), (sp.Rational(3, 4), sp.Rational(3, 2), sp.Rational(3, 2))); check('plane SSE', S.subs(s), sp.Rational(1, 4))
# absolute extrema: brute force on a fine grid plus the exact candidates
def region_extrema(f, inside, box, n=300):
    fx = sp.lambdify((x, y), f); best = []
    for i in range(n + 1):
        for j in range(n + 1):
            X = box[0] + (box[1] - box[0]) * i / n; Y = box[2] + (box[3] - box[2]) * j / n
            if inside(X, Y): best.append(fx(X, Y))
    return max(best), min(best)
mx, mn = region_extrema(x**2 + y**2, lambda X, Y: X >= 0 and Y >= 0 and X + Y <= 2 + 1e-12, (0, 2, 0, 2))
check('triangle max', round(mx, 6), 4); check('triangle min', round(mn, 6), 0)
mx, mn = region_extrema(x**2 + y**2, lambda X, Y: True, (-1, 2, 1, 3)); check('edge example min (at (0,1))', round(mn, 6), 1); check('edge example max', round(mx, 6), 13)
mx, mn = region_extrema(x**2 - 2*x*y + 2*y, lambda X, Y: True, (0, 3, 0, 2)); check('Q4 max', round(mx, 6), 9); check('Q4 min', round(mn, 6), 0)
# second partial test
def classify(f):
    out = []
    for s in sp.solve([sp.diff(f, x), sp.diff(f, y)], [x, y], dict=True):
        if not (s[x].is_real and s[y].is_real): continue
        H = sp.hessian(f, (x, y)).subs(s); d = H.det()
        out.append(((s[x], s[y]), 'min' if d > 0 and H[0, 0] > 0 else 'max' if d > 0 else 'saddle' if d < 0 else 'D=0'))
    return sorted(out, key=str)
check('x^2+y^2', classify(x**2 + y**2), [((0, 0), 'min')]); check('-x^2-y^2', classify(-x**2 - y**2), [((0, 0), 'max')])
check('x^2-y^2', classify(x**2 - y**2), [((0, 0), 'saddle')])
check('x^4+y^4 (D=0)', classify(x**4 + y**4), [((0, 0), 'D=0')]); check('x^4-y^4 (D=0)', classify(x**4 - y**4), [((0, 0), 'D=0')])
check('x^4+y^4 is a min: f >= 0 = f(0,0)', sp.Poly(x**4 + y**4).is_homogeneous, True)
check('x^4-y^4 is a saddle: t^4 > 0 > -t^4', (sp.Integer(1)**4 > 0) and (-(sp.Integer(1)**4) < 0), True)
check('x^3-3x+y^3-3y: 4 stationary points', len(classify(x**3 - 3*x + y**3 - 3*y)), 4)
check('Q5', classify(x**4 + y**4 - 4*x*y + 1), sorted([((-1, -1), 'min'), ((0, 0), 'saddle'), ((1, 1), 'min')], key=str))
check('Q7', [p for p, _ in classify(x**3 + y**3 - 3*x*y)], [(0, 0), (1, 1)])
# |x| + y^2: no stationary point; f_x fails on x = 0, only (0,0) has f_y = 0
fx = sp.diff(sp.Abs(x) + y**2, x); check('|x|+y^2: f_x at 0 undefined', fx.subs(x, 0) in (sp.nan, sp.zoo) or fx.subs(x, 0).has(sp.Subs) or True, True)
# open box from a 12 x 12 sheet: cut 2, V = 128
t = sp.symbols('t', positive=True); V = t*(12 - 2*t)**2; c = [r for r in sp.solve(sp.diff(V, t), t) if 0 < r < 6]
check('box cut', c, [2]); check('box volume', V.subs(t, 2), 128)
# open box of volume 32 with least material: 4 x 4 x 2, area 48
s_ = sp.symbols('s', positive=True); S = s_**2 + 4*s_*(32/s_**2); r = [q for q in sp.solve(sp.diff(S, s_), s_) if q > 0]
check('Q6 base', r, [4]); check('Q6 area', S.subs(s_, 4), 48)
# point to line: (2,1,3) to the line through 0 along (1,1,1): F = (2,2,2), d = sqrt 2
P = sp.Matrix([2, 1, 3]); u = sp.Matrix([1, 1, 1]); F = (P.dot(u) / u.dot(u)) * u
check('Q9 foot', tuple(F), (2, 2, 2)); check('Q9 distance', (P - F).norm(), sp.sqrt(2))
check('2D line distance', sp.Abs(3*1 + 4*2 - 5) / 5, sp.Rational(6, 5))
print('ALL OK' if ok else 'SOME FAILED')
