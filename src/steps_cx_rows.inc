// steps_cx_rows.inc - the Math unit Calc 3: Extrema & Optimization (FLOWCE_C3X), as an X-macro list:
// CX(id, axis, fields, plan, answers, card): the format is steps_ph.inc's (its top); fields of type _name are text
// (point lists); plan lines Title~&x<name> run steps_cx.inc's builtins. Included by steps_cx_src.inc (the rows as text:
// phzip.sh, the host build) and steps_cx_ids.h (their ids: focus_menu.cc's lists). The menus use the ids: append
// anywhere. A row with no fields is a page (its steps open at once); its plan may set values and run a builtin.
#define FF "f~f(x,y) =~f~~x^3-3*x+y^3-3*y (use * for times)"
#define FLAG "f~optimize~f~~x*y  (2 or 3 variables)"
#define FG "g~subject to~g~~x^2+y^2=1  (= on either side)"
#define FP "P~at~P~~(0,0)"
#define AMM "max~~n;at_max~~n;min~~n;at_min~~n;value~~n;at~~n;largest~~n;at_largest~~n;smallest~~n;at_smallest~~n"
// least squares as plan lines: &xdata makes the lists X, Y (Z), O (ones) and n from the points typed
#define LSQS "The data~&xdata\nThe sums~Sx=sum(X)\n~Sy=sum(Y)\n~Sxx=dot(X,X)\n~Sxy=dot(X,Y)\n"
#define LSQ1P LSQS "Total squared error S(a,b)~S=sum((Y-a*O-b*X).*(Y-a*O-b*X))\nSet each partial of S to 0~Sa=diff(S,a)\n~Sb=diff(S,b)\nThe normal equations~=n*a+Sx*b=Sy\n~=Sx*a+Sxx*b=Sxy\nDeterminant n sum(x^2) - (sum x)^2~Dt=n*Sxx-Sx^2\n<Dt|Dt > 0: the x values are not all equal, so there is exactly one best line.||Dt = 0: every x is the same (a vertical line of data): the slope and intercept are NOT determined.\nThe slope~b=(n*Sxy-Sx*Sy)/Dt\nThe intercept~a=(Sy-b*Sx)/n\nPredicted y at each x~P=a*O+b*X\nResiduals y - yhat~R=Y-P\nSquared residuals~R2=R.*R\nSSE: the smallest S~SSE=sum(R2)\n!Why a minimum: S(a, b) is a quadratic with S_aa = 2n > 0 and D = 4(n sum(x^2) - (sum x)^2) > 0, so its only critical point is the global minimum.\nThe best line~=y=a+b*x"
// ==== 1. Lagrange multipliers
CX(CX_LREC, "", "",
  "!RECOGNIZE: \"maximum and minimum of f subject to ...\", \"on the curve / surface\", \"closest to / farthest from\", \"given x + y + z = ...\": f is optimized ON a set given by an equation g = 0.\n!Not this one: \"on the closed region\" or \"on and inside\" (Absolute extrema), \"classify the critical points\" (2nd partial test), no constraint at all (Critical points).\n!Distance problems: minimize the SQUARED distance (same point, no root), then take the root at the end.\n!Two equations (a curve in space): two multipliers, grad f = lambda grad g + mu grad h.",
  "", "#Recognize: Lagrange multipliers")
CX(CX_LFOR, "", "",
  "Condition at an extremum on g = 0~=grad(f)=lambda*grad(g)\nIn components (3 variables)~=f_x=lambda*g_x\n~=f_y=lambda*g_y\n~=f_z=lambda*g_z\nand the constraint~=g(x,y,z)=0\nTwo constraints~=grad(f)=lambda*grad(g)+mu*grad(h)\n!Solve: eliminate lambda (divide two equations, or solve one for lambda). Before dividing by x, y or lambda, take the case where it is 0 on its own.\n!Points where grad g = 0 (or grad g, grad h parallel) are checked separately: the method says nothing there.\n!Closed and bounded constraint (circle, ellipse, sphere): the largest f among the candidates is the max, the smallest the min. Unbounded (line, plane): argue that the extreme exists.",
  "", "#Lagrange: the method")
CX(CX_LAG, "", FLAG ";" FG ";h~and~h~?~optional 2nd constraint: x+y+z=1",
  "Lagrange multipliers~&xlag", AMM, "#Lagrange: f subject to g = 0")
CX(CX_LAG2, "", FLAG ";" FG ";h~and~h~~2nd constraint: x+y+z=1",
  "Two constraints: two multipliers~&xlag", AMM, "#Lagrange: two constraints")
CX(CX_DIST, "", "P~from~P~~(1,2,3)  or (a,b) in the plane;g~to the set~g~~x+y+z=0  (a curve or surface)",
  "Closest (and farthest) point~&xdist", "d~~n;closest~~n;d_far~~n;farthest~~n", "#Closest / farthest point")
CX(CX_CHK, "", FLAG ";g~on~g~?~optional constraint: x^2+y^2=1;h~and~h~?~optional 2nd constraint;_c~check~points~~(1,0),(0,1),(-1,0)",
  "Your candidates: checked and compared~&xchk", AMM, "#Check candidates you found")
CX(CX_LEX1, "", "",
  "!Find the max and min of f = x y on the circle x^2 + y^2 = 1 (a closed curve).\nThe function~f=x*y\nThe constraint, as g = 0~g=x^2+y^2-1\nLagrange~&xlag\n!Answer: max 1/2 at (sqrt2/2, sqrt2/2) and (-sqrt2/2, -sqrt2/2); min -1/2 at the other two. The case x = 0 forces y = 0, which is not on the circle.",
  AMM, "#Example: x y on the unit circle")
CX(CX_LEX2, "", "",
  "!Find the point of the plane x + y + z = 0 closest to (1, 2, 3).\nThe point~P=[1,2,3]\nThe plane~g=x+y+z\nClosest point~&xdist\n!Answer: (-1, 0, 1), distance 2 sqrt3. A plane is unbounded: there is a closest point, no farthest.",
  "d~~n;closest~~n", "#Example: closest point on a plane")
CX(CX_LEX3, "", "",
  "!Max and min of f = x^2 y on x^2 + y^2 = 3: the equation 2xy = 2 lambda x is NOT divided by x before the case x = 0.\nThe function~f=x^2*y\nThe constraint~g=x^2+y^2-3\nLagrange~&xlag\n!x = 0 gives (0, +-sqrt3), f = 0; x != 0 gives y = lambda, x^2 = 2y^2: (+-sqrt2, 1) with f = 2 (max) and (+-sqrt2, -1) with f = -2 (min).",
  AMM, "#Example: the x = 0 branch")
CX(CX_LEX4, "", "",
  "!Minimize f = x on the curve y^2 = x^3 (a cusp at the origin).\nThe function~f=x\nThe constraint~g=y^2-x^3\nLagrange~&xlag\n!The multiplier equations have NO solution (1 = -3 lambda x^2 and 0 = 2 lambda y force x = y = 0, then 1 = 0). The minimum is still at (0, 0), f = 0 (x = y^(2/3) >= 0 on the curve): there grad g = 0, the one place Lagrange cannot see.",
  AMM, "#Example: a singular constraint")
CX(CX_LEX5, "", "",
  "!Max and min of f = x + 2y on x^2 + y^2 = 5.\nThe function~f=x+2*y\nThe constraint~g=x^2+y^2-5\nLagrange~&xlag\n!1 = 2 lambda x, 2 = 2 lambda y: lambda != 0 (else 1 = 0), so y = 2x; 5x^2 = 5: max 5 at (1, 2), min -5 at (-1, -2).",
  AMM, "#Example: a line function on a circle")
// ==== 2. Least squares
CX(CX_SREC, "", "",
  "!RECOGNIZE: \"least squares line\", \"line of best fit\", \"regression line\", \"minimize the sum of the squared errors (residuals)\", a table of (x, y) data.\n!It IS an optimization: minimize S(a, b) = sum (y_i - (a + b x_i))^2 over the two unknowns a, b: set S_a = S_b = 0.\n!Through the origin (y = b x) or a plane z = a + b x + c y: same idea, one or three unknowns.",
  "", "#Recognize: least squares")
CX(CX_SFOR, "", "",
  "Model, residual~=r_i=y_i-(a+b*x_i)\nError to minimize~=S(a,b)=sum((y_i-a-b*x_i)^2)\nS_a = 0 and S_b = 0 give the normal equations~=n*a+b*sum(x)=sum(y)\n~=a*sum(x)+b*sum(x^2)=sum(x*y)\nThe slope~=b=(n*sum(x*y)-sum(x)*sum(y))/(n*sum(x^2)-(sum(x))^2)\nThe intercept~=a=(sum(y)-b*sum(x))/n\nThrough the origin~=b=sum(x*y)/sum(x^2)\n!Unique exactly when the x values are not all equal (n sum(x^2) - (sum x)^2 > 0). SSE = sum of the squared residuals at the best a, b.",
  "", "#Least squares: the formulas")
CX(CX_LSQ1, "", "_d~data~points~~(0,1),(1,2),(2,2)  as (x,y) points",
  LSQ1P, "a~~n;b~~n;SSE~~n", "#Least squares line")
CX(CX_LSQ0, "", "_d~data~points~~(1,2),(2,3),(3,7)  as (x,y) points",
  LSQS "Total squared error S(b)~S=sum((Y-b*X).*(Y-b*X))\nSet S'(b) = 0~Sb=diff(S,b)\nThe normal equation~=Sxx*b=Sxy\nThe slope~b=Sxy/Sxx\nPredicted y~P=b*X\nResiduals~R=Y-P\nSquared residuals~R2=R.*R\nSSE~SSE=sum(R2)\n!Why a minimum: S(b) is a parabola opening up (S'' = 2 sum(x^2) > 0): its vertex is the minimum.\nThe best line~=y=b*x", "b~~n;SSE~~n", "#Least squares: through the origin")
CX(CX_LSQ2, "", "_d~data~points~~(0,0,1),(1,0,2),(0,1,2),(1,1,4)",
  LSQS "~Sz=sum(Z)\n~Syy=dot(Y,Y)\n~Sxz=dot(X,Z)\n~Syz=dot(Y,Z)\nSet S_a, S_b, S_c to 0: the normal equations~=n*a+Sx*b+Sy*c=Sz\n~=Sx*a+Sxx*b+Sxy*c=Sxz\n~=Sy*a+Sxy*b+Syy*c=Syz\nThe normal matrix~M=[[n,Sx,Sy],[Sx,Sxx,Sxy],[Sy,Sxy,Syy]]\nRank check: its determinant~Dt=det(M)\n<Dt|Dt != 0: full rank, one best plane.|Dt != 0: full rank, one best plane.|Dt = 0: the (x, y) points lie on one line: the plane is NOT unique.\nSolve the 3 by 3 system~C=linsolve([n*a+Sx*b+Sy*c=Sz,Sx*a+Sxx*b+Sxy*c=Sxz,Sy*a+Sxy*b+Syy*c=Syz],[a,b,c])\n~a=C[0]\n~b=C[1]\n~c=C[2]\nPredicted z~P=a*O+b*X+c*Y\nResiduals~R=Z-P\nSquared residuals~R2=R.*R\nSSE~SSE=sum(R2)\n!Why a minimum: S is a sum of squares, a quadratic whose second-derivative matrix is 2M: positive definite when det M != 0.\nThe best plane~=z=a+b*x+c*y", "a~~n;b~~n;c~~n;SSE~~n", "#Least squares plane")
CX(CX_SEX1, "", "",
  "!Fit y = a + b x to (0, 1), (1, 2), (2, 2).\nPoints~d=\"(0,1),(1,2),(2,2)\"\n" LSQ1P "\n!Answer: y = 7/6 + x/2, SSE = 1/6.",
  "a~~n;b~~n;SSE~~n", "#Example: three points")
CX(CX_SEX2, "", "",
  "!Every x the same: (1, 1), (1, 2), (1, 4).\nPoints~d=\"(1,1),(1,2),(1,4)\"\n" LSQS "Determinant n sum(x^2) - (sum x)^2~Dt=n*Sxx-Sx^2\n!n sum(x^2) - (sum x)^2 = 0: the normal equations are dependent. Any line through (1, 7/3) with any slope? No: no non-vertical line is best; the slope is not determined.",
  "", "#Example: identical x values")
// ==== 3. Absolute extrema
CX(CX_AREC, "", "",
  "!RECOGNIZE: \"absolute (global) max and min\", \"on the closed region\", \"on and inside the triangle / rectangle / disk\", \"on the set D = {...}\" with <= signs.\n!CHECKLIST: 1. interior critical points (inside only); 2. each boundary piece (substitute or parametrize, a one-variable problem on its interval); 3. corners / endpoints; 4. compare every value: the largest is the max, the smallest the min (report every place it occurs).\n!Why it works: f continuous on a CLOSED and BOUNDED region has an absolute max and min (extreme value theorem). On an open or unbounded set there may be none: only a supremum / infimum not attained.",
  "", "#Recognize: absolute extrema")
CX(CX_AFOR, "", "",
  "Edge from P to Q~=(x,y)=P+t*(Q-P)\n~=0<=t<=1\nOn the edge~=d/dt(f(x(t),y(t)))=0\nCircle of center (h,k), radius r~=x=h+r*cos(t)\n~=y=k+r*sin(t)\nor Lagrange on~=(x-h)^2+(y-k)^2=r^2\n!Interior points must satisfy the region's strict inequalities; boundary points its equation. A corner is always a candidate.",
  "", "#Absolute extrema: the checklist")
CX(CX_ATRI, "", FF ";_V~~corners~~(0,0),(2,0),(0,2)",
  "Absolute extrema on the triangle~&xpoly", AMM, "#Closed triangle")
CX(CX_ARECT, "", FF ";a~a <= x~a~~left side: 0;b~x <= b~b~~right side: 3;c~c <= y~c~~bottom: 0;d~y <= d~d~~top: 2",
  "Absolute extrema on the rectangle~&xrect", AMM, "#Closed rectangle")
CX(CX_APOLY, "", FF ";_V~~corners~~convex, in order: (0,0),(2,0),(2,1),(0,3)",
  "Absolute extrema on the polygon~&xpoly", AMM, "#Closed convex polygon")
CX(CX_ADISK, "", FF ";C~center~C~~(0,0);r~radius~r~~1",
  "Absolute extrema on the disk~&xdisk", AMM, "#Closed disk")
CX(CX_APAR, "", FF ";X~x(t) =~x~~boundary piece: t  (or 2*cos(t));Y~y(t) =~y~~t^2  (y = g(x): x = t, y = g(t));a~from t =~a~~0;b~to t =~b~~1",
  "One boundary piece~&xpar", AMM, "#A boundary piece")
CX(CX_ACAND, "", FF ";_c~check~points~~(0,0),(1,0),(1,1)",
  "Compare your candidates~&xchk", AMM, "#Compare candidates")
CX(CX_AEX1, "", "",
  "!Absolute extrema of f = x^2 + y^2 on the closed triangle with corners (0, 0), (2, 0), (0, 2).\nThe function~f=x^2+y^2\nThe corners~V=\"(0,0),(2,0),(0,2)\"\nThe checklist~&xpoly\n!Answer: min 0 at (0, 0); max 4 at (2, 0) AND (0, 2) (a tie). The hypotenuse's middle (1, 1) gives only 2.",
  AMM, "#Example: triangle (a tie)")
CX(CX_AEX2, "", "",
  "!f = x^2 + y^2 on the rectangle -1 <= x <= 2, 1 <= y <= 3: the minimum is in the middle of an edge.\nThe function~f=x^2+y^2\nLeft~a=-1\nRight~b=2\nBottom~c=1\nTop~d=3\nThe checklist~&xrect\n!Answer: min 1 at (0, 1), inside the bottom edge (not a corner, not interior); max 13 at (2, 3).",
  AMM, "#Example: an edge point wins")
CX(CX_AEX3, "", "",
  "!f = x y on the closed unit disk x^2 + y^2 <= 1.\nThe function~f=x*y\nCenter~C=[0,0]\nRadius~r=1\nInterior, then the circle~&xdisk\n!Answer: the interior point (0, 0) gives 0 (a saddle); max 1/2 at two points of the circle, min -1/2 at the other two.",
  AMM, "#Example: a disk")
CX(CX_AOPEN, "", "",
  "!OPEN or UNBOUNDED domains: the extreme value theorem does not apply. f = 1/(x^2 + y^2 + 1) on the whole plane: max 1 at (0, 0), but no minimum (values approach 0, never reach it): inf = 0 is not attained.\n!On an open region (strict <), a boundary value is a limit, not a value of f: report it as a supremum / infimum, and say \"not attained\".\n!To claim an absolute extremum there: show f is larger (smaller) far away / near the edge than at the candidate.",
  "", "#Open or unbounded regions")
// ==== 4. The second partial test
CX(CX_DREC, "", "",
  "!RECOGNIZE: \"use the second derivative test\", \"classify each critical point\", \"local maximum, local minimum or saddle point\".\n!First find the critical points (f_x = f_y = 0), then test each one. A point given in the question: check it IS critical first.\n!The test needs f smooth (second partials continuous) near the point. At a nonsmooth point, or when D = 0: reason with f(x, y) - f(a, b).",
  "", "#Recognize: 2nd partial test")
CX(CX_DFOR, "", "",
  "The discriminant~=D=f_xx*f_yy-(f_xy)^2\n!D > 0 and f_xx > 0: local MINIMUM.\n!D > 0 and f_xx < 0: local MAXIMUM.\n!D < 0: SADDLE point.\n!D = 0: INCONCLUSIVE: compare f(a + h, b + k) - f(a, b) near 0: values of both signs (two paths, or an odd power) give a saddle; one sign for EVERY small (h, k) (an identity or inequality) gives a max or min. Paths that agree prove nothing.",
  "", "#2nd partial test: the rules")
CX(CX_D2ALL, "", FF,
  "Every critical point, tested~&xd2", "type~~n", "#Classify every critical point")
CX(CX_D2P, "", FF ";" FP,
  "The test at the point~&xd2", "type~~n", "#Test one point")
CX(CX_D0, "", FF ";" FP,
  "Near the point: f(a+h, b+k) - f(a, b)~&xd0", "result~~n", "#D = 0 or not smooth: reasoning")
CX(CX_DEX1, "", "", "!x^2 + y^2 at (0, 0): D = 4 > 0, f_xx = 2 > 0.\nThe function~f=x^2+y^2\nThe point~P=[0,0]\nTest~&xd2", "type~~n", "#Example: local minimum")
CX(CX_DEX2, "", "", "!-x^2 - y^2 at (0, 0): D = 4 > 0, f_xx = -2 < 0.\nThe function~f=-x^2-y^2\nThe point~P=[0,0]\nTest~&xd2", "type~~n", "#Example: local maximum")
CX(CX_DEX3, "", "", "!x^2 - y^2 at (0, 0): D = -4 < 0.\nThe function~f=x^2-y^2\nThe point~P=[0,0]\nTest~&xd2", "type~~n", "#Example: saddle")
CX(CX_DEX4, "", "", "!x^4 + y^4 at (0, 0): D = 0, inconclusive. Every term an even power with a + sign: f > f(0, 0) for (x, y) != 0: a minimum.\nThe function~f=x^4+y^4\nThe point~P=[0,0]\nTest~&xd2", "type~~n", "#Example: D = 0, a minimum")
CX(CX_DEX5, "", "", "!x^4 - y^4 at (0, 0): D = 0, inconclusive. Along y = 0 it is t^4 > 0, along x = 0 it is -t^4 < 0: a saddle.\nThe function~f=x^4-y^4\nThe point~P=[0,0]\nTest~&xd2", "type~~n", "#Example: D = 0, a saddle")
// ==== 5. Optimization word problems
CX(CX_OREC, "", "",
  "!RECOGNIZE: \"find the dimensions\", \"largest volume\", \"least material\", \"minimum cost\", \"closest\", a story with a quantity to make as large or small as possible.\n!MODEL: 1. What can I choose? (name the variables, with units). 2. What am I maximizing / minimizing? (the objective). 3. What limits my choices? (a constraint equation, and the domain: lengths > 0).\n!Then: substitute the constraint (one variable) or use Lagrange (keep all). Answer with the dimensions AND the optimal value, and say why it is a max or min (the ends of the domain are worse).",
  "", "#Recognize: optimization")
CX(CX_OFOR, "", "",
  "Box, sides x, y, height z: volume~=V=x*y*z\nClosed box: surface~=S=2*x*y+2*y*z+2*x*z\nOpen-top box: surface~=S=x*y+2*x*z+2*y*z\nCorners of size x cut from an L by W sheet~=V=x*(L-2*x)*(W-2*x)\n~=0<x<min(L,W)/2\nDistance squared to (a,b,c)~=d^2=(x-a)^2+(y-b)^2+(z-c)^2\n!Open top: one x y face only. Closed: two of each face. Read the story twice.",
  "", "#Optimization: models")
CX(CX_OBOX, "", "L~sheet~L~~length: 12;W~by~W~~width: 12",
  "!Choose: x, the side of each square cut from a corner. Objective: the volume of the open box. Limits: x > 0 and L - 2x, W - 2x > 0.\nVolume~V=x*(L-2*x)*(W-2*x)\nDomain: x from~a=0\nto~b=min(L,W)/2\nOne variable~&xopt1",
  "x_max~~n;max~~n", "#Open box from a sheet")
CX(CX_OCLOSED, "", "S~area~S~~material available: 64",
  "!Choose: x, y, z > 0 (the box's sides). Maximize V = x y z. Limit: 2xy + 2yz + 2xz = S.\nThe volume~f=x*y*z\nThe material~g=2*x*y+2*y*z+2*x*z-S\nPositive sides~pos=1\nLagrange~&xlag",
  AMM, "#Closed box: largest volume")
CX(CX_OOPEN, "", "V~volume~V~~32",
  "!Choose: x, y, z > 0. Minimize the material of an open-top box S = xy + 2xz + 2yz. Limit: x y z = V.\nThe material~f=x*y+2*x*z+2*y*z\nThe volume~g=x*y*z-V\nPositive sides~pos=1\nLagrange~&xlag",
  AMM, "#Open box: least material")
CX(CX_OOPENS, "", "S~material~S~~48",
  "!Choose: x, y, z > 0. Maximize V = x y z for an open-top box. Limit: xy + 2xz + 2yz = S.\nThe volume~f=x*y*z\nThe material~g=x*y+2*x*z+2*y*z-S\nPositive sides~pos=1\nLagrange~&xlag",
  AMM, "#Open box: largest volume")
CX(CX_OGEN, "", "f~optimize~f~~x*y*z  (the objective);g~subject to~g~~x+y+z=12;_o~sides~positive?~?~optional: pos (lengths > 0)",
  "Lagrange~&xlag", AMM, "#Objective and constraint")
CX(CX_O1, "", "V~objective~V~~one variable: x*(12-2*x)^2;a~from~a~~0;b~to~b~~6;closed~ends~closed?~0~1: [a,b] included; 0: open (a,b)",
  "One-variable optimization~&xopt1", "x_max~~n;max~~n;x_min~~n;min~~n", "#One variable on an interval")
CX(CX_OEX1, "", "",
  "!An open box from a 12 by 12 sheet: cut squares of side x from the corners.\nSheet~L=12\n~W=12\nVolume~V=x*(L-2*x)*(W-2*x)\nDomain~a=0\n~b=6\nOne variable~&xopt1\n!Answer: x = 2, V = 2(8)(8) = 128 cubic units. x = 6 makes the base vanish (V = 0), x = 0 too: the critical point beats both ends.",
  "x_max~~n;max~~n", "#Example: 12 by 12 sheet")
// ==== 6. Critical points
CX(CX_CREC, "", "",
  "!RECOGNIZE: \"find all critical points\", \"where is the gradient zero\", \"stationary points\", \"where a partial derivative does not exist\".\n!DEFINITION: (a, b) in the domain of f where f_x = f_y = 0 (stationary), OR where f_x or f_y does not exist. A point where f itself is undefined is never critical.\n!Finding them and classifying them are separate: list the coordinates first; classify with the 2nd partial test only if asked.",
  "", "#Recognize: critical points")
CX(CX_CFOR, "", "",
  "Stationary~=f_x(a,b)=0\n~=f_y(a,b)=0\nOr a partial does not exist~=f_x(a,b)=undef\n!Solve the system by factoring: a product = 0 splits into cases; substitute one equation into the other; never divide by an expression that can be 0 without its own case.\n!Radicals, |...|, denominators: the partials can fail where f is fine (|x| at x = 0, sqrt(x^2+y^2) at the origin).",
  "", "#Critical points: the definition")
CX(CX_CRIT, "", FF, "Solve f_x = f_y = 0~&xcrit", "n~~n;points~~n", "#Solve f_x = f_y = 0")
CX(CX_CRITF, "", FF, "Critical points and f there~&xcritf\nWhere derivatives fail~&xfail", "points~~n;nonsmooth~~n", "#Critical points and f-values")
CX(CX_CRITC, "", FF, "Critical points, classified~&xcritc\nWhere derivatives fail~&xfail", "points~~n;nonsmooth~~n", "#Critical points, then classify")
CX(CX_FAIL, "", FF, "Where a partial does not exist~&xfail", "nonsmooth~~n", "#Check where derivatives fail")
CX(CX_CEX1, "", "",
  "!f = x^3 - 3x + y^3 - 3y: four branches.\nThe function~f=x^3-3*x+y^3-3*y\nSolve~&xcrit\n!f_x = 3(x - 1)(x + 1), f_y = 3(y - 1)(y + 1): x = +-1 and y = +-1 independently: (1, 1), (1, -1), (-1, 1), (-1, -1).",
  "points~~n", "#Example: four stationary points")
CX(CX_CEX2, "", "",
  "!f = |x| + y^2: f_x = |x|/x does not exist on the line x = 0.\nThe function~f=abs(x)+y^2\nStationary points~&xcrit\nWhere derivatives fail~&xfail\n!No stationary points (|x|/x is never 0). Every (0, y) is critical (f_x does not exist there); only (0, 0) also has f_y = 0: the minimum, f = 0.",
  "points~~n;nonsmooth~~n", "#Example: a nonsmooth critical point")
CX(CX_CEX3, "", "",
  "!f = sqrt(x^2 + y^2) (a cone): both partials fail at the origin only.\nThe function~f=sqrt(x^2+y^2)\nWhere derivatives fail~&xfail\n!Critical point (0, 0): not stationary, the gradient does not exist. It is the absolute minimum (f >= 0 = f(0, 0)).",
  "nonsmooth~~n", "#Example: a cone")
// ==== 7. Bonus geometry
CX(CX_GREC, "", "",
  "!BONUS GEOMETRY: distances and projections, and the equations used as constraints.\n!Distance from a point to a plane or line: the formula, the foot of the perpendicular, and the check that P - F is perpendicular.\n!Closest point on a curved surface (sphere, ellipse, paraboloid): Lagrange with the squared distance (Closest / farthest point).",
  "", "#Bonus geometry: the tools")
CX(CX_GEQ, "", "",
  "Sphere, center (a,b,c), radius r~=(x-a)^2+(y-b)^2+(z-c)^2=r^2\nPlane through (x0,y0,z0) with normal (A,B,C)~=A*(x-x0)+B*(y-y0)+C*(z-z0)=0\nEllipse~=x^2/a^2+y^2/b^2=1\nCircle~=(x-h)^2+(y-k)^2=r^2\nCylinder around the z-axis~=x^2+y^2=r^2\nLine through A along u~=(x,y,z)=A+t*u\nPoint to plane~=D=abs(A*x0+B*y0+C*z0-d)/sqrt(A^2+B^2+C^2)\nPoint to line (3D)~=D=abs(AP X u)/abs(u)\nProjection of a on b~=proj=((a . b)/(b . b))*b",
  "", "#Geometry: equations and formulas")
CX(CX_GPTS, "", "P~from~P~~(1,2,3);Q~to~Q~~(4,6,3)", "From P to Q~W=Q-P\nSquared distance (no root yet)~d2=dot(W,W)\nDistance~d=sqrt(d2)", "d2~~n;d~~n", "#Distance between two points")
CX(CX_GPLANE, "", "P~point~P~~(1,2,3);g~plane~g~~x+y+z=0", "The equation as G = 0~G=left(g)-right(g)\nThe variables~V=[x,y,z]\nNormal vector: the coefficients~N=grad(G,V)\nG at the point~GP=subst(G,V,P)\nDistance |G(P)| / |N|~D=abs(GP)/norm(N)\nThe foot: F = P - G(P)/(N . N) N~F=P-GP/dot(N,N)*N\nCheck: F is on it~=subst(G,V,F)=0\n!P - F is along N, perpendicular to the plane (line): F is the closest point.", "D~~n;F~~n", "#Point to plane")
CX(CX_GLINE2, "", "P~point~P~~(1,2);g~line~g~~3*x+4*y=5", "The equation as G = 0~G=left(g)-right(g)\nThe variables~V=[x,y]\nNormal vector: the coefficients~N=grad(G,V)\nG at the point~GP=subst(G,V,P)\nDistance |G(P)| / |N|~D=abs(GP)/norm(N)\nThe foot: F = P - G(P)/(N . N) N~F=P-GP/dot(N,N)*N\nCheck: F is on it~=subst(G,V,F)=0\n!P - F is along N, perpendicular to the plane (line): F is the closest point.", "D~~n;F~~n", "#Point to line (ax + by = c)")
CX(CX_GLINE3, "", "P~point~P~~(2,1,3);A~through~A~~(0,0,0);u~direction~u~~(1,1,1)", "From A to the point~W=P-A\nThe parameter of the foot~t=dot(W,u)/dot(u,u)\nThe foot F = A + t u~F=A+t*u\nP - F (perpendicular to u)~Q=P-F\nCheck: (P - F) . u = 0~=dot(Q,u)=0\nDistance |P - F|~D=norm(Q)", "D~~n;F~~n", "#Point to line (point, direction)")
CX(CX_GPROJ, "", "a~project~a~~(3,4,0);b~onto~b~~(1,0,0)", "a . b~ab=dot(a,b)\nb . b~bb=dot(b,b)\nThe projection (a . b)/(b . b) b~proj=ab/bb*b\nThe component of a along b~comp=ab/sqrt(bb)\nWhat is left (perpendicular to b)~perp=a-proj", "proj~~n;comp~~n", "#Projection of a vector")
// ==== practice quiz: 9 problems in the quiz's order (statement, hints, worked solution)
#define QH(id, title, text) CX(id, "", "", "!" text, "", "#" title)
QH(CX_Q1, "Q1 Lagrange", "Q1 (Lagrange). Find the maximum and minimum values of f(x, y) = x + 2y subject to x^2 + y^2 = 5.")
QH(CX_Q1H1, "Q1 hint 1", "Set grad f = lambda grad g with g = x^2 + y^2 - 5: 1 = 2 lambda x and 2 = 2 lambda y.")
QH(CX_Q1H2, "Q1 hint 2", "lambda cannot be 0 (then 1 = 0), so x = 1/(2 lambda) and y = 1/lambda, i.e. y = 2x. Put y = 2x in the circle.")
CX(CX_Q1S, "", "", "The function~f=x+2*y\nThe constraint~g=x^2+y^2-5\nLagrange~&xlag\n!Answer: max 5 at (1, 2), min -5 at (-1, -2). The circle is closed and bounded, so both exist.", AMM, "#Q1 solution")
QH(CX_Q2, "Q2 Lagrange", "Q2 (Lagrange, geometry). Find the point of the plane 2x + y - z = 5 closest to the origin, and the distance.")
QH(CX_Q2H1, "Q2 hint 1", "Minimize d^2 = x^2 + y^2 + z^2 (no root) subject to g = 2x + y - z - 5 = 0.")
QH(CX_Q2H2, "Q2 hint 2", "2x = 2 lambda, 2y = lambda, 2z = -lambda: the point is a multiple of the normal (2, 1, -1). Put it in the plane.")
CX(CX_Q2S, "", "", "The point~P=[0,0,0]\nThe plane~g=2*x+y-z-5\nClosest point~&xdist\n!Answer: (5/3, 5/6, -5/6), distance 5/sqrt6 = 5 sqrt6/6.", "d~~n;closest~~n", "#Q2 solution")
QH(CX_Q3, "Q3 Least squares", "Q3 (Least squares). Find the least squares line for (1, 2), (2, 3), (3, 5), (4, 4) and its SSE.")
QH(CX_Q3H1, "Q3 hint 1", "n = 4, sum x = 10, sum y = 14, sum x^2 = 30, sum xy = 39.")
QH(CX_Q3H2, "Q3 hint 2", "Normal equations: 4a + 10b = 14 and 10a + 30b = 39.")
CX(CX_Q3S, "", "", "Points~d=\"(1,2),(2,3),(3,5),(4,4)\"\n" LSQ1P "\n!Answer: y = 3/2 + (4/5) x, SSE = 9/5.", "a~~n;b~~n;SSE~~n", "#Q3 solution")
QH(CX_Q4, "Q4 Absolute extrema", "Q4 (Absolute extrema). Find the absolute max and min of f = x^2 - 2xy + 2y on the rectangle 0 <= x <= 3, 0 <= y <= 2.")
QH(CX_Q4H1, "Q4 hint 1", "Interior: f_x = 2x - 2y = 0, f_y = -2x + 2 = 0: (1, 1), f = 1.")
QH(CX_Q4H2, "Q4 hint 2", "Edges: y = 0 gives x^2 (0 to 9); x = 3 gives 9 - 4y; y = 2 gives (x - 2)^2; x = 0 gives 2y. Compare all.")
CX(CX_Q4S, "", "", "The function~f=x^2-2*x*y+2*y\nLeft~a=0\nRight~b=3\nBottom~c=0\nTop~d=2\nThe checklist~&xrect\n!Answer: max 9 at (3, 0); min 0 at (0, 0) and (2, 2).", AMM, "#Q4 solution")
QH(CX_Q5, "Q5 2nd partial test", "Q5 (Local extrema). Find and classify the critical points of f = x^4 + y^4 - 4xy + 1.")
QH(CX_Q5H1, "Q5 hint 1", "f_x = 4x^3 - 4y = 0 gives y = x^3; then f_y = 4y^3 - 4x = 0 gives x^9 = x: x = 0, 1, -1.")
QH(CX_Q5H2, "Q5 hint 2", "f_xx = 12x^2, f_yy = 12y^2, f_xy = -4: D = 144x^2 y^2 - 16 at each point.")
CX(CX_Q5S, "", "", "The function~f=x^4+y^4-4*x*y+1\nClassify~&xd2\n!Answer: (0, 0) saddle (D = -16); (1, 1) and (-1, -1) local minima, f = -1.", "type~~n", "#Q5 solution")
QH(CX_Q6, "Q6 Optimization", "Q6 (Optimization). An open-top box must hold 32 cubic units. Find the dimensions that use the least material.")
QH(CX_Q6H1, "Q6 hint 1", "Choose x, y (base), z (height) > 0. Minimize S = xy + 2xz + 2yz (one bottom, four sides). Limit: xyz = 32.")
QH(CX_Q6H2, "Q6 hint 2", "By symmetry x = y; then z = 32/x^2 and S = x^2 + 128/x: S' = 2x - 128/x^2 = 0.")
CX(CX_Q6S, "", "", "The material~f=x*y+2*x*z+2*y*z\nThe volume~g=x*y*z-32\nPositive sides~pos=1\nLagrange~&xlag\n!Answer: base 4 by 4, height 2: S = 48 square units. S grows without bound as any side -> 0 or very large, so this is the minimum.", AMM, "#Q6 solution")
QH(CX_Q7, "Q7 Critical points", "Q7 (Critical points). Find all critical points of f = x^3 + y^3 - 3xy.")
QH(CX_Q7H1, "Q7 hint 1", "f_x = 3x^2 - 3y = 0: y = x^2. Substitute in f_y = 3y^2 - 3x = 0.")
QH(CX_Q7H2, "Q7 hint 2", "x^4 - x = x(x - 1)(x^2 + x + 1) = 0: x = 0 or 1 (x^2 + x + 1 has no real root).")
CX(CX_Q7S, "", "", "The function~f=x^3+y^3-3*x*y\nSolve~&xcrit\n!Answer: (0, 0) and (1, 1).", "points~~n", "#Q7 solution")
QH(CX_Q8, "Q8 Critical points", "Q8 (Critical points). Find the critical points of f = sqrt(x^2 + y^2) + 2. Where do the partials fail?")
QH(CX_Q8H1, "Q8 hint 1", "f_x = x/sqrt(x^2 + y^2): never 0 together with f_y away from the origin.")
QH(CX_Q8H2, "Q8 hint 2", "At (0, 0) f is defined (f = 2) but f_x, f_y do not exist: a critical point that is not stationary.")
CX(CX_Q8S, "", "", "The function~f=sqrt(x^2+y^2)+2\nStationary points~&xcrit\nWhere derivatives fail~&xfail\n!Answer: only (0, 0), where the gradient does not exist; it is the minimum, f = 2.", "points~~n;nonsmooth~~n", "#Q8 solution")
QH(CX_Q9, "Q9 Bonus", "Q9 (Bonus geometry). Find the distance from (2, 1, 3) to the line through the origin with direction (1, 1, 1), and the closest point.")
QH(CX_Q9H1, "Q9 hint 1", "AP = (2, 1, 3); t = (AP . u)/(u . u) = 6/3 = 2.")
QH(CX_Q9H2, "Q9 hint 2", "Foot F = (2, 2, 2); P - F = (0, -1, 1) is perpendicular to u. Distance |P - F|.")
CX(CX_Q9S, "", "", "The point~P=[2,1,3]\nThe line~A=[0,0,0]\n~u=[1,1,1]\n" "From A to the point~W=P-A\nThe parameter of the foot~t=dot(W,u)/dot(u,u)\nThe foot F = A + t u~F=A+t*u\nP - F (perpendicular to u)~Q=P-F\nCheck: (P - F) . u = 0~=dot(Q,u)=0\nDistance |P - F|~D=norm(Q)" "\n!Answer: distance sqrt2 at the point (2, 2, 2).", "D~~n;F~~n", "#Q9 solution")
