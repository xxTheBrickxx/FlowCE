// steps_ae_rows.inc - the Aerospace Engineering edition's rows (FLOWCE_PH_AE), as an X-macro list:
// AE(id, axis, fields, plan, answers, card): the format is steps_ph.inc's (its top), plus steps_ae.inc's field types
// (|<dim>name a quantity in any unit: h length, v speed, A area, F force, p pressure, t temperature, d density;
// _name text) and builtins. Included by steps_ae_src.inc (the rows as text: phzip.sh, the host build) and
// steps_ae_ids.h (their ids: focus_menu.cc's lists). Append rows anywhere: the menus use the ids.
#include "steps_ae_dg.h"
#define FRHO "|drho~density~rho~1.225~any unit: 1.225kg/m^3, 0.002377slug/ft^3"
#define FV "|vV~speed~V~~any unit: 50m/s, 97kt, 112mph, 164ft/s"
#define FS "|AS~wing area~S~~any unit: 20m^2, 215ft^2"
#define FCL "C_L~lift coef.~C_L~~e.g. 0.5"
#define FCD "C_D~drag coef.~C_D~~e.g. 0.04"
#define FL_ "|FL~lift~L~~any unit: 15312N, 3442lb, 15kN"
#define FD_ "|FD~drag~D~~any unit: 1225N, 275lb"
#define FH "|hh~altitude~h~~any unit: 5000m, 16404ft, 5km"
#define OUT_F(n) n "_lb=" n "/4.448222"
#define CL_LIFT "$L=1/2*rho*V^2*S*C_L\nL: lift, rho: air density, V: true airspeed\nS: wing (reference) area, C_L: lift coefficient\nq=1/2*rho*V^2: dynamic pressure"
#define CL_DRAG "$D=1/2*rho*V^2*S*C_D\nD: drag, C_D: drag coefficient\nsame rho, V, S as the lift equation\nL/D=C_L/C_D"
#define ISA_N "Exponent g/(R L): g=9.80665, R=287.05, L=0.0065~n=9.80665/(287.05*0.0065)\n"
#define ISA_T "Standard temperature (troposphere): T = T0 - L h~T=288.15-0.0065*h\n"
#define ISA_P "Pressure: P = P0 (T/T0)^(g/(R L))~P=101325*(T/288.15)^n\n"
#define ISA_R "Density: ideal gas, rho = P/(R T)~rho=P/(287.05*T)\n"
#define ISA_CHK "<11000-h|Troposphere (0 to 11000 m = 36089 ft): these formulas hold.|ABOVE 11 km: the troposphere formulas do not hold. Use Atmosphere > Above 11 km.|At the tropopause.\n"
#define ISA_CARD "$T=T0-L*h\n$P=P0*(T/T0)^(g/(R*L))\n$rho=P/(R*T)\nT0=288.15 K, P0=101325 Pa, rho0=1.225 kg/m^3\ng=9.80665, R=287.05 J/(kg K), L=0.0065 K/m\nvalid 0-11000 m (36089 ft)"
#define OUT_T "In Celsius~T_C=T-273.15\nIn Fahrenheit~T_F=(T-273.15)*9/5+32\n"
#define OUT_P "In kPa~P_kPa=P/1000\nIn inches of mercury~P_inHg=P/3386.39\nIn lb/ft^2~P_psf=P/47.88026\n"
#define OUT_RHO "In slug/ft^3~rho_slug=rho/515.3788\n"
#define WB_CARD "$CG=(sum(W*arm))/(sum(W))\n$M=W*arm\nmoment = weight x arm; arm from the datum\n(+ aft of the datum, - ahead of it)\nany units: lb and in, kg and m (the same throughout)"
#define WB_W "W~total weight~W~~before the change: 1300"
#define WB_CG "CG~CG~CG~~before the change: 49.23"
#define WB_SIGN "<dCG|The CG moved AFT (toward larger arms).|The CG moved FORWARD (toward smaller arms).|The CG did not move.\n"

// ==== lift and drag
AE(AE_L, "", FRHO ";" FV ";" FS ";" FCL,
  "Dynamic pressure~q=1/2*rho*V^2\nLift equation: L = q S C_L~L=q*S*C_L\nIn pounds-force: 1 lbf = 4.448222 N~" OUT_F("L"),
  "q~Pa~n;L~N~n;L_lb~lbf~n", CL_LIFT)
AE(AE_D, "", FRHO ";" FV ";" FS ";" FCD,
  "Dynamic pressure~q=1/2*rho*V^2\nDrag equation: D = q S C_D~D=q*S*C_D\nIn pounds-force~" OUT_F("D"),
  "q~Pa~n;D~N~n;D_lb~lbf~n", CL_DRAG)
AE(AE_LDALL, "", FRHO ";" FV ";" FS ";" FCL ";" FCD,
  "Dynamic pressure~q=1/2*rho*V^2\nLift~L=q*S*C_L\nDrag~D=q*S*C_D\nLift-to-drag ratio~LD=L/D\nIn pounds-force~" OUT_F("L") "\n~" OUT_F("D"),
  "q~Pa~n;L~N~n;D~N~n;LD~~n;L_lb~lbf~n;D_lb~lbf~n", CL_LIFT)
AE(AE_Q, "", FRHO ";" FV,
  "Dynamic pressure~q=1/2*rho*V^2\nIn lb/ft^2~q_psf=q/47.88026",
  "q~Pa~n;q_psf~lb/ft^2~n", "$q=1/2*rho*V^2\nq: dynamic pressure (Pa = N/m^2)\nL=q*S*C_L, D=q*S*C_D")
AE(AE_LD, "", "L~lift or C_L~L~~lift (any unit) or C_L;D~drag or C_D~D~~drag (same unit) or C_D",
  "Lift-to-drag ratio~LD=L/D\n!L/D = C_L/C_D: q and S cancel. Higher L/D: a more efficient wing; glide ratio = L/D (distance per height lost).",
  "LD~~n", "$L/D=C_L/C_D\nsame units for L and D (any)\nglide ratio = L/D")
AE(AE_RHOL, "", FL_ ";" FV ";" FS ";" FCL,
  "Lift equation, solved for rho~L=1/2*rho*V^2*S*C_L@rho\nIn slug/ft^3~rho_slug=rho/515.3788",
  "rho~kg/m^3~n;rho_slug~slug/ft^3~n", CL_LIFT)
AE(AE_VL, "", FL_ ";" FRHO ";" FS ";" FCL,
  "Lift equation~=L=1/2*rho*V^2*S*C_L\nSolved for V: V = sqrt(2 L/(rho S C_L))~V=sqrt(2*L/(rho*S*C_L))\nIn knots~V_kt=V/0.514444\nIn mph~V_mph=V/0.44704\nIn ft/s~V_fts=V/0.3048",
  "V~m/s~n;V_kt~kt~n;V_mph~mph~n;V_fts~ft/s~n", CL_LIFT)
AE(AE_SL, "", FL_ ";" FRHO ";" FV ";" FCL,
  "Lift equation, solved for S~L=1/2*rho*V^2*S*C_L@S\nIn ft^2~S_ft2=S/0.09290304",
  "S~m^2~n;S_ft2~ft^2~n", CL_LIFT)
AE(AE_CLL, "", FL_ ";" FRHO ";" FV ";" FS,
  "Lift equation, solved for C_L~L=1/2*rho*V^2*S*C_L@C_L", "C_L~~n", CL_LIFT)
AE(AE_CDD, "", FD_ ";" FRHO ";" FV ";" FS,
  "Drag equation, solved for C_D~D=1/2*rho*V^2*S*C_D@C_D", "C_D~~n", CL_DRAG)
AE(AE_VD, "", FD_ ";" FRHO ";" FS ";" FCD,
  "Drag equation~=D=1/2*rho*V^2*S*C_D\nSolved for V: V = sqrt(2 D/(rho S C_D))~V=sqrt(2*D/(rho*S*C_D))\nIn knots~V_kt=V/0.514444\nIn mph~V_mph=V/0.44704",
  "V~m/s~n;V_kt~kt~n;V_mph~mph~n", CL_DRAG)
AE(AE_SD, "", FD_ ";" FRHO ";" FV ";" FCD,
  "Drag equation, solved for S~D=1/2*rho*V^2*S*C_D@S\nIn ft^2~S_ft2=S/0.09290304", "S~m^2~n;S_ft2~ft^2~n", CL_DRAG)
AE(AE_RHOD, "", FD_ ";" FV ";" FS ";" FCD,
  "Drag equation, solved for rho~D=1/2*rho*V^2*S*C_D@rho\nIn slug/ft^3~rho_slug=rho/515.3788", "rho~kg/m^3~n;rho_slug~slug/ft^3~n", CL_DRAG)
AE(AE_LALT, "", FH ";" FV ";" FS ";" FCL ";C_D~drag coef.~C_D~0~optional: e.g. 0.04",
  ISA_CHK ISA_T ISA_N ISA_P ISA_R "Dynamic pressure~q=1/2*rho*V^2\nLift~L=q*S*C_L\nIn pounds-force~" OUT_F("L") "\nDrag (0 if no C_D)~D=q*S*C_D\n~" OUT_F("D"),
  "T~K~n;P~Pa~n;rho~kg/m^3~n;q~Pa~n;L~N~n;L_lb~lbf~n;D~N~n;D_lb~lbf~n", ISA_CARD)
AE(AE_RATIO, "", "r_rho~rho2/rho1~rho ratio~1~new/old density (1: same);r_V~V2/V1~V ratio~1~new/old speed: 2 = doubled;r_S~S2/S1~S ratio~1~new/old wing area;r_C~C2/C1~C ratio~1~new/old C_L (or C_D)",
  "Lift (or drag) is proportional to rho V^2 S C~ratio=r_rho*r_V^2*r_S*r_C\n!L2/L1 = (rho2/rho1)(V2/V1)^2(S2/S1)(C_L2/C_L1); the same for drag with C_D. Speed counts squared: double V, 4 times the lift. Half the density, half the lift (if all else stays fixed).\n!To keep the same lift when one factor drops, another must rise: e.g. at altitude (lower rho) the aircraft flies faster or at a higher angle of attack (C_L).",
  "ratio~~n", "$L_2/L_1=(rho_2/rho_1)*(V_2/V_1)^2*(S_2/S_1)*(C_L2/C_L1)\nfactors not changed: ratio 1")
AE(AE_ALTCMP, "", "|hh_1~altitude 1~h_1~~any unit: 0ft;|hh_2~altitude 2~h_2~~any unit: 10000ft",
  "Temperatures~T_1=288.15-0.0065*h_1\n~T_2=288.15-0.0065*h_2\n" ISA_N "Pressures~P_1=101325*(T_1/288.15)^n\n~P_2=101325*(T_2/288.15)^n\nDensities~rho_1=P_1/(287.05*T_1)\n~rho_2=P_2/(287.05*T_2)\nDensity ratio = lift ratio (same V, S, C_L)~ratio=rho_2/rho_1\n!Higher: T, P and rho all drop. At the same true airspeed, wing and angle of attack, lift and drag drop by the density ratio. To keep the lift, fly faster (V up by sqrt(rho_1/rho_2)) or at a higher angle of attack.\nSpeed needed for the same lift~r_V=sqrt(rho_1/rho_2)",
  "ratio~~n;r_V~~n", ISA_CARD)

// ==== atmosphere (ISA)
AE(AE_TH, "", FH, ISA_CHK ISA_T OUT_T "In feet~h_ft=h/0.3048", "T~K~n;T_C~C~n;T_F~F~n", ISA_CARD)
AE(AE_PH, "", FH, ISA_CHK ISA_T ISA_N ISA_P OUT_P, "T~K~n;P~Pa~n;P_kPa~kPa~n;P_inHg~inHg~n;P_psf~lb/ft^2~n", ISA_CARD)
AE(AE_RH, "", FH, ISA_CHK ISA_T ISA_N ISA_P ISA_R OUT_RHO "Ratio to sea level~sigma=rho/1.225", "T~K~n;P~Pa~n;rho~kg/m^3~n;rho_slug~slug/ft^3~n;sigma~~n", ISA_CARD)
AE(AE_HT, "", "|tT~temperature~T~~any unit: 255.65K, -17.5C, 0.5F",
  "Solve T = T0 - L h for h~T=288.15-0.0065*h@h\nIn feet~h_ft=h/0.3048\n<11000-h|In the troposphere: valid.|Above 11 km the temperature stops falling: no single altitude.|At the tropopause.",
  "h~m~n;h_ft~ft~n", ISA_CARD)
AE(AE_HP, "", "|pP~pressure~P~~any unit: 54020Pa, 15.95inHg, 1128psf",
  ISA_N "Temperature from the pressure: T = T0 (P/P0)^(1/n)~T=288.15*(P/101325)^(1/n)\nAltitude: h = (T0 - T)/L~h=(288.15-T)/0.0065\nIn feet~h_ft=h/0.3048\n<11000-h|In the troposphere: valid.|Above 11 km: use Above 11 km.|At the tropopause.",
  "T~K~n;h~m~n;h_ft~ft~n", ISA_CARD)
AE(AE_RPT, "", "|pP~pressure~P~~any unit: 101325Pa, 29.92inHg;|tT~temperature~T~~any unit: 15C, 59F, 288.15K",
  "Ideal gas law: rho = P/(R T), T in kelvins~rho=P/(287.05*T)\n" OUT_RHO, "rho~kg/m^3~n;rho_slug~slug/ft^3~n", "$rho=P/(R*T)\nR=287.05 J/(kg K) for dry air\nT in kelvins (or rankine with R=1716)")
AE(AE_STRAT, "", FH,
  "<20000-h|Lower stratosphere (11 to 20 km): T constant.|Above 20 km: this model stops (T rises again).|At 20 km.\nTemperature: constant~T=216.65\nPressure at 11 km~P_11=22632.1\nPressure falls exponentially: P = P11 e^(-g(h-11000)/(R T))~P=P_11*exp(-9.80665*(h-11000)/(287.05*T))\n" ISA_R OUT_P OUT_RHO,
  "T~K~n;P~Pa~n;rho~kg/m^3~n;rho_slug~slug/ft^3~n", "$T=216.65\n$P=22632*exp(-g*(h-11000)/(R*T))\n11000-20000 m (36089-65617 ft)")
AE(AE_NASAE, "", "h~altitude~h~~in FEET (number only): 10000",
  "<36152-h|Troposphere (h < 36152 ft).|Above 36152 ft: NASA's stratosphere: T = -70 F, p = 473.1 e^(1.73 - 0.000048 h).|At the tropopause.\nTemperature (F)~T=59-0.00356*h\nPressure (lb/ft^2)~p=2116*((T+459.7)/518.6)^5.256\nDensity (slug/ft^3)~rho=p/(1718*(T+459.7))",
  "T~F~n;p~lb/ft^2~n;rho~slug/ft^3~n", "$T=59-0.00356*h\n$p=2116*((T+459.7)/518.6)^5.256\n$rho=p/(1718*(T+459.7))\nNASA Glenn Earth Atmosphere Model, English units\nh in ft, T in F, p in lb/ft^2, rho in slug/ft^3")
AE(AE_NASAM, "", "h~altitude~h~~in METERS (number only): 3000",
  "<11000-h|Troposphere (h < 11000 m).|Above 11000 m: NASA's stratosphere: T = -56.46 C, p = 22.65 e^(1.73 - 0.000157 h).|At the tropopause.\nTemperature (C)~T=15.04-0.00649*h\nPressure (kPa)~p=101.29*((T+273.1)/288.08)^5.256\nDensity (kg/m^3)~rho=p/(0.2869*(T+273.1))",
  "T~C~n;p~kPa~n;rho~kg/m^3~n", "$T=15.04-0.00649*h\n$p=101.29*((T+273.1)/288.08)^5.256\n$rho=p/(0.2869*(T+273.1))\nNASA Glenn Earth Atmosphere Model, metric\nh in m, T in C, p in kPa")

// ==== weight and balance (any consistent units)
AE(AE_WB, "", "_n~names~items~?~optional: empty,pilot,pass,fuel,bags;[w~weights~W~~1000,200,100 (lb, kg...);[x~arms~arm~~40,70,100 (in from datum, - ahead);[lim~limits~fwd,aft~?~optional: fwd,aft[,max weight]",
  "Weight and balance table~&mt", "W~~n;M~~n;CG~~n", WB_CARD)
AE(AE_WBCHG, "", "[w~weights~W~~now: 1000,200,100;[x~arms~arm~~40,70,100;[dw~changes~dW~~+ added, - removed: -100,100;[dx~at arms~arm~~where: 100,60;[lim~limits~fwd,aft~?~optional: fwd,aft[,max weight]",
  "Original table, the changes, the revised table~&mt", "W~~n;CG~~n;W_new~~n;CG_new~~n", WB_CARD)
AE(AE_MOVE, "", WB_W ";" WB_CG ";w~weight moved~w~~100;x_1~from arm~x_1~~100;x_2~to arm~x_2~~60",
  "Moment before: M = W CG~M=W*CG\nMoving w changes the moment by w (x_2 - x_1)~dM=w*(x_2-x_1)\nNew moment (total weight unchanged)~M_new=M+dM\nNew CG = new moment / weight~CG_new=M_new/W\nCG shift: w d / W~dCG=w*(x_2-x_1)/W\n" WB_SIGN,
  "M_new~~n;CG_new~~n;dCG~~n", "$dCG=w*d/W\n$CG_new=(W*CG+w*(x_2-x_1))/W\nw: weight moved, d: distance moved\nW: total weight (unchanged by a move)")
AE(AE_HOWFAR, "", WB_W ";" WB_CG ";CG_new~wanted CG~CG_new~~target CG;w~weight to move~w~~e.g. 100",
  "Shift wanted~dCG=CG_new-CG\nw d / W = dCG, solved for d~w*d/W=dCG@d\n<d|Move it AFT (+, toward larger arms) by d.|Move it FORWARD (toward smaller arms) by |d|.|No move needed.\n!Check: the new position must exist (inside the cabin or baggage area).",
  "d~~n", "$d=W*dCG/w\nd: how far w must move (+ aft)")
AE(AE_HOWMUCH, "", WB_W ";" WB_CG ";CG_new~wanted CG~CG_new~~target CG;d~distance~d~~how far it moves (+ aft): -40",
  "Shift wanted~dCG=CG_new-CG\nw d / W = dCG, solved for w~w*d/W=dCG@w\n<W-abs(w)|Possible: less than the total weight (an item that heavy must exist and be movable).|IMPOSSIBLE: more weight than the whole aircraft. Move it farther or pick another fix.|Only if everything moves: not practical.\n<w|Positive: move it in the direction of d.|Negative: move it the other way.|Nothing to move.",
  "w~~n", "$w=W*dCG/d\nw: weight to move a distance d")
AE(AE_ADD, "", WB_W ";" WB_CG ";w~weight added~w~~e.g. 50;x~at arm~x~~arm of the new weight",
  "Moment before~M=W*CG\nAdded moment~dM=w*x\nNew weight~W_new=W+w\nNew moment~M_new=M+dM\nNew CG~CG_new=M_new/W_new\nShift~dCG=CG_new-CG\n" WB_SIGN "!Added aft of the old CG: the CG moves aft; ahead of it: forward.",
  "W_new~~n;M_new~~n;CG_new~~n;dCG~~n", "$CG_new=(W*CG+w*x)/(W+w)")
AE(AE_REMOVE, "", WB_W ";" WB_CG ";w~weight removed~w~~e.g. 50;x~from arm~x~~where it was",
  "<W-w|Possible.|IMPOSSIBLE: removing more than the aircraft weighs.|Nothing would be left.\nMoment before~M=W*CG\nRemoved moment~dM=w*x\nNew weight~W_new=W-w\nNew moment~M_new=M-dM\nNew CG~CG_new=M_new/W_new\nShift~dCG=CG_new-CG\n" WB_SIGN "!Removed aft of the CG: the CG moves forward; removed ahead of it: aft.",
  "W_new~~n;M_new~~n;CG_new~~n;dCG~~n", "$CG_new=(W*CG-w*x)/(W-w)")
AE(AE_WHERE, "", WB_W ";" WB_CG ";w~weight added~w~~e.g. 50;CG_new~wanted CG~CG_new~~target CG",
  "Balance the moments: new total moment = old + w x~(W+w)*CG_new=W*CG+w*x@x\n!x: where the added weight must go. Check it is a real place in the aircraft.",
  "x~~n", "$x=((W+w)*CG_new-W*CG)/w")
AE(AE_FUEL, "", WB_W ";" WB_CG ";g~fuel burned~gal~~gallons (or 0 and type lb in r);x~fuel arm~x~~fuel tank arm;r~lb per gal~r~6~6 for avgas, 6.7 jet fuel",
  "Fuel weight burned~w=g*r\nNew weight~W_new=W-w\nNew moment~M_new=W*CG-w*x\nNew CG~CG_new=M_new/W_new\nShift~dCG=CG_new-CG\n" WB_SIGN,
  "w~~n;W_new~~n;CG_new~~n;dCG~~n", "$w=gal*6\n$CG_new=(W*CG-w*x)/(W-w)\navgas 6 lb/gal, jet fuel about 6.7 lb/gal")

// ==== centroids
AE(AE_COMP, "", "_n~names~parts~?~optional: plate,hole;[A~areas~A~~holes negative: 24,-3.14;[x~x-bars~x~~each part's centroid x: 3,4;[y~y-bars~y~~each part's centroid y: 2,2",
  "Composite centroid: sum(A x)/sum(A), sum(A y)/sum(A)~&mt", "A~~n;xbar~~n;ybar~~n", "$xbar=sum(A*x)/sum(A)\n$ybar=sum(A*y)/sum(A)\nholes: negative area")
AE(AE_RECT, "", "b~width~b~~base (x);h~height~h~~(y);x_0~corner x~x_0~0~lower-left corner;y_0~corner y~y_0~0~lower-left corner",
  "Area~A=b*h\nCentroid x: halfway across~xbar=x_0+b/2\nCentroid y: halfway up~ybar=y_0+h/2", "A~~n;xbar~~n;ybar~~n", "$xbar=b/2\n$ybar=h/2\nfrom the corner; square: b = h")
AE(AE_TRI, "", "[x~x's~x~~the 3 vertices: 0,6,0;[y~y's~y~~the 3 vertices: 0,0,4",
  "Centroid: average of the vertices (where the medians meet)~xbar=sum(x)/3\n~ybar=sum(y)/3\nArea~A=abs((x[1]-x[0])*(y[2]-y[0])-(x[2]-x[0])*(y[1]-y[0]))/2",
  "xbar~~n;ybar~~n;A~~n", "$xbar=(x_1+x_2+x_3)/3\n$ybar=(y_1+y_2+y_3)/3\n1/3 of the way up from each side")
AE(AE_RTRI, "", "b~base~b~~along x;h~height~h~~along y",
  "Area~A=b*h/2\nFrom the right-angle corner: one third of each leg~xbar=b/3\n~ybar=h/3", "A~~n;xbar~~n;ybar~~n", "$xbar=b/3\n$ybar=h/3\nfrom the right angle")
AE(AE_SEMI, "", "r~radius~r~~",
  "Area~A=pi*r^2/2\nOn the axis of symmetry~xbar=0\nAbove the diameter~ybar=4*r/(3*pi)", "A~~n;ybar~~n", "$ybar=4*r/(3*pi)\nfrom the flat edge; xbar on the center line")
AE(AE_QUART, "", "r~radius~r~~",
  "Area~A=pi*r^2/4\nFrom each straight edge~xbar=4*r/(3*pi)\n~ybar=4*r/(3*pi)", "A~~n;xbar~~n;ybar~~n", "$xbar=4*r/(3*pi)\nquarter circle, from the corner")
AE(AE_TRAP, "", "a~top~a~~top (short) side;b~bottom~b~~bottom side;h~height~h~~",
  "Area~A=(a+b)*h/2\nCentroid height above the bottom side~ybar=h*(b+2*a)/(3*(a+b))", "A~~n;ybar~~n", "$ybar=h*(b+2*a)/(3*(a+b))\nfrom the bottom side b; a=b: h/2")
AE(AE_CIRC, "", "r~radius~r~~;x_0~center x~x_0~0~;y_0~center y~y_0~0~",
  "Area~A=pi*r^2\nCentroid: the center (symmetry)~xbar=x_0\n~ybar=y_0", "A~~n;xbar~~n;ybar~~n", "$A=pi*r^2\ncentroid at the center")

// ==== VOR
AE(AE_VORA, "", "R~radial~R~~your radial (from the station): 090;C~OBS~C~~course set on the OBS: 270;H~heading~H~?~optional: aircraft heading;dist~distance~dist~?~optional: NM from the station",
  "The instrument~&vor", "", "$flag: FROM if abs(R-C)<90, TO if >90\n$needle: 2 deg per dot, 10 deg full scale\nR: radial (from the station), C: OBS course\nheading does not change the indication")
AE(AE_VORB, "", "C~OBS~C~~course on the OBS: 090;_f~flag~TO/FROM~~to or from;n~needle~dots~0~+ right, - left: -2 (5 full)",
  "Where am I?~&vorb", "", "$FROM: R=C-2*n\n$TO: R=C+180+2*n\nn: dots, + right")
AE(AE_RECIP, "", "C~course~C~~a course, radial or heading: 090",
  "Reciprocal: add 180, take off 360 if over~Rc=irem(C+180,360)\n!To fly TO the station inbound on radial C: set the OBS to the reciprocal (Rc): TO flag, needle centered on the radial.\n!To fly outbound ON radial C: set the OBS to C itself: FROM flag.\n!A radial always points FROM the station; the course to fly inbound is its reciprocal.",
  "Rc~deg~n", "$Rc=C+180 (or C-180)\nreciprocal of 090 is 270; of 300 is 120")
AE(AE_VORQ, "", "n~question~n~1~any number: a new question",
  "Practice~&vorq", "", "#VOR practice")
AE(AE_VOREX, "", "",
  "On radial 090 (east of the station)~R=90\nOBS 090~C=90\nIndication~&vor\nOBS 270~C=270\nIndication~&vor\nOff course: radial 096, OBS 090~R=96\n~C=90\nIndication~&vor",
  "", "#VOR examples")
// ==== unit conversion
AE(AE_CVV, "", "|vx~speed~x~~100kt, 50m/s, 112mph, 164ft/s", "Every unit~&conv", "", "#Speed")
AE(AE_CVH, "", "|hx~length~x~~5000ft, 1500m, 2km, 3mi, 10nmi", "Every unit~&conv", "", "#Length, altitude")
AE(AE_CVA, "", "|Ax~area~x~~174ft^2, 16.2m^2", "Every unit~&conv", "", "#Area")
AE(AE_CVF, "", "|Fx~force~x~~2400lb, 10kN, 500N", "Every unit~&conv", "", "#Force")
AE(AE_CVP, "", "|px~pressure~x~~29.92inHg, 101.3kPa, 2116psf, 1atm", "Every unit~&conv", "", "#Pressure")
AE(AE_CVT, "", "|tx~temperature~x~~59F, 15C, 288.15K, 518.67R", "Every unit~&conv", "", "#Temperature")
AE(AE_CVD, "", "|dx~density~x~~0.002377slug/ft^3, 1.225kg/m^3", "Every unit~&conv", "", "#Density")

// ==== formula sheet (pages)
AE(AE_FLIFT, "", "",
  "Lift~=L=1/2*rho*V^2*S*C_L\nDrag~=D=1/2*rho*V^2*S*C_D\nDynamic pressure~=q=1/2*rho*V^2\nLift-to-drag ratio~=L/D=C_L/C_D\nRatio form~=L_2/L_1=(rho_2/rho_1)*(V_2/V_1)^2*(S_2/S_1)*(C_L2/C_L1)\n!rho: air density (kg/m^3 or slug/ft^3), V: true airspeed (m/s or ft/s), S: wing area (m^2 or ft^2), C_L, C_D: coefficients (no units). SI gives N; slug-ft-s gives lbf. Every solver here accepts any unit and converts.",
  "", "#Lift and drag")
AE(AE_FATM, "", "",
  "Temperature~=T=288.15-0.0065*h\nPressure~=P=101325*(T/288.15)^5.256\nDensity~=rho=P/(287.05*T)\nInverse: altitude from T~=h=(288.15-T)/0.0065\nInverse: T from P~=T=288.15*(P/101325)^(1/5.256)\n!ISA troposphere, 0 to 11000 m (36089 ft). T0 = 288.15 K (15 C, 59 F), P0 = 101325 Pa (29.92 inHg, 2116 lb/ft^2), rho0 = 1.225 kg/m^3 (0.002377 slug/ft^3), lapse rate 6.5 K/km (about 2 C or 3.57 F per 1000 ft).\n!NASA Glenn classroom model (ft, F): T = 59 - 0.00356 h, p = 2116 ((T+459.7)/518.6)^5.256, rho = p/(1718 (T+459.7)).",
  "", "#Atmosphere")
AE(AE_FWB, "", "",
  "Moment~=M=W*arm\nCenter of gravity~=CG=M_total/W_total\nMoving a weight~=dCG=w*d/W\nAdding a weight~=CG_new=(W*CG+w*x)/(W+w)\nRemoving a weight~=CG_new=(W*CG-w*x)/(W-w)\nComposite centroid~=xbar=sum(A*x)/sum(A)\n!Arms are measured from the datum (+ aft). CG too far forward: nose-heavy, hard to flare, higher stall speed. Too far aft: unstable in pitch, stall/spin recovery may be impossible.",
  "", "#Weight and balance")
AE(AE_FVOR, "", "",
  "!A radial is a magnetic bearing FROM the station. The OBS selects a course. The CDI and TO/FROM flag depend only on the aircraft's POSITION, never its heading.\n!FROM if your radial is within 90 deg of the OBS course; TO if more than 90 deg; OFF when abeam (90).\n!Needle: 2 deg per dot, full scale 10 deg. It shows which side the course is on (fly toward it) when your heading roughly matches the course. Reciprocal = course +/- 180.\n!Reverse sensing: flying a heading opposite the selected course; set the OBS to match your direction of flight.",
  "", "#VOR rules")
