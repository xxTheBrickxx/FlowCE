// steps_ph_ucm.inc - included by steps_ph.inc inside PH[] (FLOWCE_PH_UCM): the Physics edition's unit 2, uniform
// circular motion. Rows u0..u84 in this order (focus_menu.cc's UR(k) points at them: keep the order, append new
// rows at the end). Solve by situation (u0-u46), Formulas & diagrams (u47-u58, pages), FRQ Coach (u59-u84: the
// six free-response problems of the unit's packet, each part a page or a form; the forms of one FRQ share their
// values by name, so a part takes what an earlier part was given). Diagrams: focus_steps.cc draw_diag (2 px units;
// f a real force, a acceleration or net force, v velocity, c a component, dashed).
// Original explanations; no worksheet text. Tests: tests/physics/ucm_cases.txt, tests/physics/ucm_check.py.

// ---- diagrams
#define TH "\xce\xb8" // (θ)
#define PI_ "\xcf\x80" // (π)
#define DG_CIRC "%h52;o44,26,22;p44,26;k44,26,66,26;t52,24,R;d66,26;v66,26,66,8,v;a66,26,54,26,a_r;r44,26,27,200,245;t80,12,v: along the tangent;t80,26,a_r: to the center;t80,40,ccw shown"
#define DG_FLAT "%h50;L4,38,142,38;b62,24,22,14;f73,24,73,4,F_N;f73,31,73,49,mg;f62,38,40,38,f_s;a124,16,104,16,a;t4,30,<- center"
#define DG_BANK "%h50;L20,46,120,10;d78,25;f78,25,70,4,F_N;f78,25,78,46,mg;c78,25,70,25;c78,25,78,4;a46,8,26,8,a;t2,22,<- center;u20,46,16,0,20;t40,44," TH
#define DG_CREST "%h58;u73,52,36,35,145;p73,52;t77,55,center;d73,16;f73,16,73,3,F_N;f73,16,73,34,mg;a104,18,104,32,a;t108,27,in: down"
#define DG_DIP "%h60;u73,6,36,215,325;p73,6;t77,9,center;d73,42;f73,42,73,24,F_N;f73,42,73,58,mg;a104,40,104,26,a;t108,34,in: up"
#define DG_TOP "%h56;o73,32,22;p73,32;L73,32,73,10;d73,10;f69,10,69,21,F_T;f77,10,77,30,mg;a104,8,104,22,a;t108,16,in: down"
#define DG_BOT "%h62;o73,26,22;p73,26;L73,26,73,48;d73,48;f73,48,73,34,F_T;f73,48,73,61,mg;a104,50,104,36,a;t108,44,in: up"
#define DG_ANG "%h60;o73,30,24;p73,30;k73,30,73,56;L73,30,90,47;d90,47;f90,47,81,38,F_T;f90,47,90,60,mg;u73,30,9,270,315;t62,47,phi"
#define DG_CONE "%h60;k73,2,73,58;L73,4,52,40;d52,40;e73,40,21,5;f52,40,57,31,F_T;f52,40,52,58,mg;a52,49,68,49,a;u73,4,10,240,270;t69,18," TH ";t55,16,L;k52,40,73,40;t60,38,R"
#define DG_ROD "%h72;k110,2,110,70;t113,8,axis;L92,68,92,10;t95,36,rod;l92,10,74,48;d74,48;e110,48,36,5;u92,10,12,240,270;t83,30," TH ";t75,24,L;k74,48,110,48;t80,45,R;k92,66,110,66;t99,65,r;a14,20,40,20,a;t4,30,to the axis"
#define DG_FORCE2 "%h46;d30,26;c30,26,30,8,F_T cos" TH ";c30,26,46,26,F_T sin" TH ";f30,26,30,44,mg;a92,26,116,26,a (net, inward)"
#define DG_BOWL "%h50;u73,8,40,180,360;l33,8,113,8;p73,8;d38,28;k73,8,38,28;t58,12,R_b;k73,8,73,48;u73,8,9,210,270;t76,24," TH ";f38,28,52,20,F_N;f38,28,38,44,mg;a44,36,62,36,a;k30,28,30,48;t22,40,h;t82,32,r = R_b sin " TH
#define DG_TUBE "%h64;l70,16,70,42;l76,16,76,42;L73,16,118,20;d118,20;e73,18,46,7;f118,20,104,18,F_T;f118,20,118,32,m_1 g;L73,42,73,48;b67,48,12,8;f73,48,73,40,F_T;f73,56,73,63,m_2 g;t122,18,m_1;t82,54,m_2;t92,14,r;t80,44,mark"
#define DG_TILT "%h44;l40,8,40,42;l46,8,46,42;L43,8,118,20;d118,20;f118,20,102,17,F_T;f118,20,118,36,m_1 g;k43,8,124,8;t92,6,horizontal;t60,22,tilt"
#define DG_OVR1 "%h52;k73,2,73,50;k73,4,50,34;d50,34;f50,34,61,21,F_T;f50,34,50,50,mg;u73,4,9,233,270;t66,22," TH
#define DG_PENNY "%h52;O73,26,24;p73,26;d73,6;f73,6,73,19,f_s;v73,6,58,6,v;r73,26,28,60,100;k73,26,73,6;t76,18,r;a106,8,106,18,a;t110,14,in"
#define DG_HREL "%h48;L4,44,142,44;d20,10;v20,10,38,10,v;k20,10,20,44;t10,28,h;l20,10,40,12;l40,12,60,18;l60,18,80,28;l80,28,100,44;t104,40,x"
#define DG_UREL "%h50;o50,30,18;p50,30;d68,30;v68,30,68,8,v;k68,8,68,2;t72,20,straight up;L4,49,142,49"
#define DG_OVAL "%h50;l43,7,103,7;l43,43,103,43;u43,25,18,90,270;u103,25,18,-90,90;p103,25;d121,25;v121,25,121,11,v;a121,25,110,25,a;d73,7;v73,7,59,7,v;t76,15,straight: a = 0;t8,48,start"
#define DG_ABC "%h62;o73,30,24;p73,30;L4,55,142,55;d73,54;t76,61,A;d97,30;t100,33,B;d79,7;t83,6,C;r73,30,28,300,340"
#define DG_B "%h56;o60,28,22;p60,28;d82,28;v82,28,82,8,v;r60,28,26,300,340;t86,31,B;k82,8,82,2;t86,10,up only"
#define DG_GRAPH "%h54;l14,48,144,48;l14,48,14,4;k14,48,136,10;d70,31;d82,27;d94,24;d106,20;t104,54,x = P^2 (s^2);t18,8,y = 4" PI_ "^2 r/g (s^2);t96,32,slope = mu_s"
// ---- fields
#define UG "g~gravity~g~9.8~m/s^2: 9.8 on Earth"
#define UGS "g~gravity~g~g~m/s^2 (empty: the letter g)"
#define UM "m~mass~m~~kg (or a letter: m)"
#define UV "v~speed~v~~m/s"
#define UR "R~radius~R~~m, center to the object"
#define URATE "*f~rate~P or f~~2s (period), 2.5Hz, 33rpm, 4rad/s"
#define UMU "mu~static~mu_s~~static friction coefficient"
#define UTH "@theta~angle~theta~~degrees"
// ---- formula cards (F5 in a form)
#define UC_KIN "$v=2*pi*R/P=omega*R\n$omega=2*pi*f=2*pi/P\n$f=1/P\nrpm = 60 f (rev/min); 1 rev = 2" PI_ " rad\nP: period (s); f: rev/s (Hz); omega: rad/s"
#define UC_NET "$a_r=v^2/R=omega^2*R\n$sum(F_in)=m*v^2/R\nsum of the real forces toward the center\nuniform: constant speed, a_t = 0"
#define UC_FLAT "$f_s=m*v^2/R<=mu_s*F_N\n$v_max=sqrt(mu_s*g*R)\n$mu_min=v^2/(g*R)\nstatic friction: what is needed, up to\nmu_s F_N at the edge of slipping"
#define UC_TURN "$mu_s*m*g=m*omega^2*R\n$omega_c=sqrt(mu_s*g/R)\n$R_max=mu_s*g/omega^2\none turntable: the same omega everywhere"
#define UC_BANK "$tan(theta)=v^2/(g*R)\n$F_N*cos(theta)=m*g\n$F_N*sin(theta)=m*v^2/R\nno friction (design speed); " TH " from horizontal\ncenter on the low side; a horizontal, inward"
#define UC_VERT "$m*g-F_N=m*v^2/R\n$F_N-m*g=m*v^2/R\n$F_N+m*g=m*v^2/R\ncrest; dip; inside a loop at the top\nF_N < 0: contact lost"
#define UC_STR "$F_T+m*g=m*v^2/L\n$F_T-m*g=m*v^2/L\n$F_T=m*v^2/L+m*g*cos(phi)\ntop; bottom; phi up from the bottom\nF_T < 0: slack (no longer a circle)"
#define UC_CONE "$R=L*sin(theta)\n$tan(theta)=v^2/(g*R)\n$F_T=m*g/cos(theta)\n$cos(theta)=g/(omega^2*L)\n" TH " from the vertical; L string, R circle"
#define UC_ROD "$R=r+L*sin(theta)\n$v=sqrt(g*R*tan(theta))\n$P=2*pi*R/v\nr: rod to axis; L: string; R: orbit radius\n" TH " from the vertical"
#define UC_REL "$x=v*t\n$t=sqrt(2*h/g)\n$y_max=y_0+v_y^2/(2*g)\nit leaves along the tangent, then only gravity"
#define UC_TUBE "$g=4*pi^2*m_1*r/(m_2*P^2)\n$m_2*g=m_1*v^2/r\n$v=2*pi*r/P\nP: time for N revolutions / N\nstring treated as horizontal (fast swing)"
#define UC_BOWL "$cos(theta)=g/(omega^2*R_b)\n$h=R_b*(1-cos(theta))\n$r=R_b*sin(theta)\nsmooth bowl; " TH " from the vertical\nR_b: the bowl; r: the block's circle"
// ---- shared plans
#define PL_TUBE "Hanging m_2 at rest: F_T = m_2 g~=F_T=m_2*g\nThe string pulls m_1 inward (string ~ horizontal)~=F_T=m_1*v^2/r\nSpeed: one circle per period~v=2*pi*r*f\nSet the two tensions equal, solve for g~m_2*g=m_1*v^2/r@g\n!In terms of the period: g = 4 pi^2 m_1 r/(m_2 P^2)."
#define PL_BOT "Inward (up): F_T - m g = m v^2/L~F_T-m*g=m*v^2/L@v"
#define PL_ROD DG_ROD "\n!The orbit's radius is measured from the AXIS: the rod's offset r plus (out) or minus (in) the string's reach L sin(theta).\nOrbit radius~R=r+s*L*sin(theta)\nVertical: no acceleration~=F_T*cos(theta)=m*g\nInward: the net force~=F_T*sin(theta)=m*v^2/R\nDivide: tan(theta) = v^2/(g R)~v=sqrt(g*R*tan(theta))\nPeriod~P=2*pi*R/v"
#define FL_ROD(L, r, t, s, g) "L~string~L~" L "~length, m;r~offset~r~" r "~rod to the axis, m;@theta~angle~theta~" t "~degrees from the vertical;%s~sphere~side~" s "~out (away from the axis) or in;g~gravity~g~" g "~m/s^2"
#define PL_BOWL DG_BOWL "\n!R_b: the bowl's radius. The block's circle has radius r = R_b sin(theta), theta from the vertical. Smooth bowl: no friction.\nAngular speed~omega=2*pi*f\nVertical: no acceleration~=F_N*cos(theta)=m*g\nInward: the circle's radius is R_b sin(theta)~=F_N*sin(theta)=m*omega^2*R_b*sin(theta)\n!Off the bottom (sin(theta) not 0) divide: F_N = m omega^2 R_b, so cos(theta) = g/(omega^2 R_b).\nThe ratio~c=g/(omega^2*R_b)\n<1-c|An off-axis circle exists: cos(theta) < 1.|NO off-axis solution: omega^2 R_b < g. The model allows only the bottom (theta = 0, r = 0): the block stays there.|At the edge: theta = 0.\nAngle from the vertical~theta=acos(min(c,1))\nHeight above the bottom: R_b - R_b cos(theta)~h=R_b*(1-cos(theta))\nThe circle's radius~r=R_b*sin(theta)"
#define PL_MU "%h52;O73,26,24;p73,26;d73,6;f73,6,73,19,f_s;v73,6,58,6,v;r73,26,28,60,100;k73,26,73,6;t76,18,r;a106,8,106,18,a;t110,14,in"

// ---- Solve by situation. A: speed, period, rpm, a_r
  // u0 convert
  {"", URATE ";R~radius~R~R~m (empty: keep the letter R)",
   "Period: the time for one revolution~P=1/f\nAngular speed: 2 pi radians per revolution~omega=2*pi*f\nRevolutions per minute~rpm=60*f\nSpeed: one circumference per period~v=2*pi*R/P\n!The same as omega R. f in rev/s = Hz, omega in rad/s, P in s.",
   "P~s~n;f~Hz~n;omega~rad/s~n;rpm~~n;v~m/s~m", UC_KIN},
  // u1 radius from v and the rate
  {"", UV ";" URATE, "Angular speed~omega=2*pi*f\nv = omega R, so~R=v/omega", "R~m~m", UC_KIN},
  // u2 n revolutions
  {"", "n~revs~n~~revolutions: 10 (2.5 ok);" URATE ";R~radius~R~R~m (empty: R)",
   "Period~P=1/f\nTime for n revolutions~t=n*P\nDistance: n circumferences along the path~s=2*pi*R*n\nDisplacement: the chord from start to end~disp=2*R*abs(sin(pi*n))\n!Whole revolutions: back at the start, displacement 0 (average velocity 0) though the distance is 2 pi R n. Half a turn: displacement 2R.",
   "t~s~n;s~m~m;disp~m~m", "$t=n*P\n$s=2*pi*R*n\n$disp=2*R*abs(sin(pi*n))\ndistance (path) vs displacement (chord)"},
  // u3 a_r and the net force
  {"", UM ";" UV ";" UR, DG_CIRC "\nCentripetal acceleration, toward the center~a_r=v^2/R\nNewton's 2nd law, inward: the net force~F_net=m*a_r\n!F_net = m v^2/R is the SUM of the real forces' inward parts (tension, normal, friction, gravity). Never draw it as one more force.",
   "a_r~m/s^2~m;F_net~N~m", UC_NET},
  // u4 a_r from the rate
  {"", URATE ";" UR, "Angular speed~omega=2*pi*f\nCentripetal acceleration~a_r=omega^2*R\nSpeed~v=omega*R", "a_r~m/s^2~m;v~m/s~m", UC_NET},
  // u5 speed from the net force
  {"", "F~force~F_net~~net inward force, N;" UM ";" UR, "Newton's 2nd law, inward: F = m v^2/R~F=m*v^2/R@v", "v~m/s~m", UC_NET},
  // u6 ratios m, v, R
  {"", "k_m~mass x~k_m~1~new mass / old (1: same);k_v~speed x~k_v~1~new speed / old;k_R~radius x~k_R~1~new radius / old",
   "!New over old. a_r = v^2/R and F = m v^2/R: the speed's factor counts squared.\nAcceleration ratio~a_new/a_old=k_v^2/k_R\nForce ratio~F_new/F_old=k_m*k_v^2/k_R\n!Speed held fixed: a larger R gives a SMALLER a_r. Angular speed held fixed (one spinning disk): a larger R gives a LARGER a_r = omega^2 R (next row).",
   "a_new/a_old~~n;F_new/F_old~~n", "$a_r=v^2/R\n$F=m*v^2/R\nsay what is held fixed: v, or omega"},
  // u7 ratios at fixed omega
  {"", "k_w~omega x~k_omega~1~new omega / old (1: same);k_R~radius x~k_R~~new radius / old",
   "Acceleration ratio: a_r = omega^2 R~a_new/a_old=k_w^2*k_R\nSpeed ratio: v = omega R~v_new/v_old=k_w*k_R\n!Points of one spinning disk share omega: farther out is faster and has MORE acceleration. At the same SPEED instead, farther out has LESS (a = v^2/R).",
   "a_new/a_old~~n;v_new/v_old~~n", "$a_r=omega^2*R\n$v=omega*R\none disk: the same omega for every point"},
  // u8 speed ratio, same force
  {"", "k_F~force x~k_F~1~new force / old;k_m~mass x~k_m~1~new mass / old;k_R~radius x~k_R~~new radius / old",
   "From F = m v^2/R: v = sqrt(F R/m)~v_new/v_old=sqrt(k_F*k_R/k_m)", "v_new/v_old~~n", "$v=sqrt(F*R/m)\nsame force, half the radius: v/sqrt(2)"},
  // u9 directions
  {"", "@phi~at~position~~top, bottom, left, right, or deg from +x;%d~turning~sense~ccw~ccw or cw (as drawn);%s~speed~speed~constant~constant, speeding or slowing",
   "Where it is, which way it turns~&dir", "", "$a_r=v^2/R\nv: along the tangent, the way it moves\na_r: toward the center; a_t: along v (speeding)\nor against v (slowing); angles from +x, ccw"},
  // u10 calculus
  {"", "$phi~angle~phi(t)~~in rad, in t: 2t^2+t;R~radius~R~~m;t_1~at~t~~the time, s",
   "Angular velocity: omega = d phi/dt~omega=diff(phi,t)\nAngular acceleration: alpha = d omega/dt~alpha=diff(omega,t)\nAt that time~omega_1=subst(omega,t,t_1)\n~alpha_1=subst(alpha,t,t_1)\nTangential acceleration (changes the speed)~a_t=R*alpha_1\nRadial acceleration (changes the direction)~a_r=omega_1^2*R\nSpeed~v=omega_1*R\nTotal: a_t and a_r are perpendicular~a=sqrt(a_t^2+a_r^2)",
   "omega_1~rad/s~n;alpha_1~rad/s^2~n;a_t~m/s^2~n;a_r~m/s^2~m;a~m/s^2~m", "$omega=diff(phi,t)\n$alpha=diff(omega,t)\n$a_t=R*alpha\n$a_r=omega^2*R\nfixed R; phi in radians"},
  // u11 a track: snapshot, straight parts
  {"", "", DG_OVAL "\n!Distance: along the track. Displacement: the straight line from the start to where the car is now (small near the end of a lap).\n!On a curve the direction of v changes, so a is not 0, even at constant speed. It points to the LOCAL center of curvature (the center of the circle that fits the curve there), not the center of the whole track.\n!On a straight part at constant speed: a = 0. A snapshot alone can't show a speed change (a_t): only a curve's a_r is certain.\n!The net force points like a: on a curve, toward that local center (tilted forward or back if the speed changes).",
   "", "$a_r=v^2/R\nR: the local radius of curvature"},
// ---- B: flat turns, turntables (static friction)
  // u12 top speed
  {"", UMU ";" UR ";" UG, DG_FLAT "\n!Level road or turntable: F_N up, mg down, static friction f_s toward the center, the only inward force.\nVertical: no acceleration~=F_N=m*g\nInward: friction supplies m v^2/R~=f_s=m*v^2/R\nAt the edge of slipping, f_s = mu_s F_N~=mu*m*g=m*v^2/R\nThe mass cancels~v_max=sqrt(mu*g*R)",
   "v_max~m/s~m", UC_FLAT},
  // u13 least mu_s
  {"", UV ";" UR ";" UG, DG_FLAT "\nAt the edge of slipping: mu_s m g = m v^2/R~mu_min=v^2/(g*R)\n!Any mu_s at least this holds the turn.", "mu_min~~n", UC_FLAT},
  // u14 least radius
  {"", UV ";" UMU ";" UG, "At the edge of slipping: mu_s m g = m v^2/R~R_min=v^2/(mu*g)\n!A tighter turn (smaller R) needs more than mu_s m g: it slides outward.", "R_min~m~m", UC_FLAT},
  // u15 turntable: slipping rate at R
  {"", UMU ";" UR ";" UG, PL_MU "\nAt the edge of slipping: mu_s m g = m omega^2 R~omega_c=sqrt(mu*g/R)\nIn rev/s (Hz)~f_c=omega_c/(2*pi)\nPeriod~P_c=1/f_c\nrpm~rpm_c=60*f_c\n!Faster (a shorter period) and it slips.",
   "omega_c~rad/s~n;f_c~Hz~n;P_c~s~n;rpm_c~~n", UC_TURN},
  // u16 turntable: farthest spot
  {"", UMU ";" URATE ";" UG, "Angular speed~omega=2*pi*f\nAt the edge of slipping: mu_s m g = m omega^2 R~R_max=mu*g/omega^2\n!Farther out than R_max it slips: a_r = omega^2 R grows with R.", "R_max~m~m", UC_TURN},
  // u17 friction now: does it slip?
  {"", UM ";" UR ";" URATE ";" UMU ";mu_k~kinetic~mu_k~mu_k~kinetic coefficient (optional)",
   "!g = 9.8 m/s^2. Static friction is what is NEEDED, up to mu_s F_N.\nAngular speed~omega=2*pi*f\nFriction needed for the circle~f_need=m*omega^2*R\nThe most static friction can give~f_max=mu*m*49/5\n<f_need-f_max|SLIPS: it needs more than static friction can give. Sliding, kinetic friction mu_k m g acts instead, and it moves outward on the table.|Holds: friction is f_need, LESS than mu_s F_N. Use mu_s F_N only at the edge of slipping; mu_k only once it slides.|Exactly at the edge: f = mu_s F_N.\nKinetic friction (if it slides)~f_k=mu_k*m*49/5\nFriction acting now: needed if it holds, kinetic if it slides~f=when(f_need<=f_max,f_need,f_k)",
   "f~N~m", UC_FLAT},
  // u18 closer to the axis
  {"", UMU ";R_1~now~R_1~~m;R_2~closer~R_2~~m (smaller);" UG,
   "!Same penny, same surface: mu_s is the same everywhere. Two 'speeds' at the edge of slipping:\nThe turntable's rate it can take: omega_max = sqrt(mu_s g/R)~omega_1=sqrt(mu*g/R_1)\n~omega_2=sqrt(mu*g/R_2)\nThe penny's own (tangential) speed then: v_max = sqrt(mu_s g R)~v_1=sqrt(mu*g*R_1)\n~v_2=sqrt(mu*g*R_2)\n!Closer to the axis the TURNTABLE can spin faster (larger omega_max), but the penny's tangential speed at slipping is SMALLER. 'Faster' must say which.\n!Read as the penny's speed v (v^2/(g r) = mu_s fixed, so smaller r needs smaller v), the answer is No. Read as the turntable's rate (the knob), the student is right.",
   "omega_1~rad/s~n;omega_2~rad/s~n;v_1~m/s~m;v_2~m/s~m", UC_TURN},
// ---- C: banked curves
  // u19 design speed
  {"", UTH ";" UR ";" UG, DG_BANK "\n!No friction: only F_N and mg act. Their sum, the net force, is horizontal, toward the center.\nVertical: no acceleration~=F_N*cos(theta)=m*g\nInward (horizontal)~=F_N*sin(theta)=m*v^2/R\nDivide: tan(theta) = v^2/(g R)~v=sqrt(g*R*tan(theta))\n!The mass cancels. a_r = v^2/R has no g in it; the angle that needs no friction does.",
   "v~m/s~m", UC_BANK},
  // u20 bank angle
  {"", UV ";" UR ";" UG, DG_BANK "\nNo friction: tan(theta) = v^2/(g R)~theta=atan(v^2/(g*R))", "theta~~d", UC_BANK},
  // u21 radius
  {"", UV ";" UTH ";" UG, "No friction: tan(theta) = v^2/(g R)~R=v^2/(g*tan(theta))", "R~m~m", UC_BANK},
  // u22 with friction: the speed range
  {"", UTH ";" UR ";" UMU ";" UG,
   DG_BANK "\n!Faster than the design speed it tends to slide UP the bank: friction points DOWN the slope. Slower: friction points UP the slope.\nTop speed: friction down the slope, at mu_s F_N~q_max=(sin(theta)+mu*cos(theta))/(cos(theta)-mu*sin(theta))\n<-q_max|No top speed: mu_s is larger than cot(theta), friction holds any speed.||\n~v_max=sqrt(g*R*q_max)\nLowest speed: friction up the slope~q_min=(sin(theta)-mu*cos(theta))/(cos(theta)+mu*sin(theta))\n<-q_min|No lowest speed: mu_s is at least tan(theta), it can even stop on the bank (v_min = 0).||\n~v_min=sqrt(g*R*max(q_min,0))\nDesign speed (no friction needed)~v_0=sqrt(g*R*tan(theta))",
   "v_min~m/s~m;v_0~m/s~m;v_max~m/s~m", "$v_max=sqrt(g*R*(sin(theta)+mu_s*cos(theta))/(cos(theta)-mu_s*sin(theta)))\n$v_min=sqrt(g*R*(sin(theta)-mu_s*cos(theta))/(cos(theta)+mu_s*sin(theta)))\nfaster: friction down the slope; slower: up"},
  // u23 friction needed at a speed, its direction
  {"", UM ";" UTH ";" UR ";" UV ";" UG,
   DG_BANK "\n!Axes: inward (horizontal) and vertical. Friction f is taken DOWN the slope (+); negative means up the slope.\nInward~=F_N*sin(theta)+f*cos(theta)=m*v^2/R\nVertical~=F_N*cos(theta)-f*sin(theta)=m*g\nSolving the two~f=m*(v^2/R*cos(theta)-g*sin(theta))\n~F_N=m*(g*cos(theta)+v^2/R*sin(theta))\n<f|f > 0: friction points DOWN the slope (faster than design: it tends to slide up and out).|f < 0: friction points UP the slope (slower than design: it tends to slide down and in).|f = 0: the design speed, no friction needed.\nLeast mu_s that holds~mu_min=abs(f)/F_N",
   "f~N~n;F_N~N~m;mu_min~~n", UC_BANK},
  // u24 Earth and Moon
  {"", UV ";" UR ";g_1~planet 1~g_1~9.8~Earth: 9.8;g_2~planet 2~g_2~9.8/6~Moon: 9.8/6",
   "Centripetal acceleration: v^2/R, no g in it~a_r=v^2/R\n!Same v and R: the SAME a_r on both. g changes the forces and the bank angle, not a_r.\nNo-friction bank angle, planet 1~theta_1=atan(v^2/(g_1*R))\nPlanet 2~theta_2=atan(v^2/(g_2*R))",
   "a_r~m/s^2~m;theta_1~~d;theta_2~~d", "$a_r=v^2/R\n$tan(theta)=v^2/(g*R)\nweaker gravity: a steeper bank, same v and R"},
// ---- D: hills, dips, loops, strings
  // u25 crest: normal force
  {"", UM ";" UV ";" UR ";" UG, DG_CREST "\n!On top of a hill (outside the curve) the center is BELOW: inward is down.\nInward (down): m g - F_N = m v^2/R~=m*g-F_N=m*v^2/R\nNormal force: the apparent weight~F_N=m*g-m*v^2/R\n<F_N|The road still pushes up: it stays on and feels lighter than m g.|NEGATIVE: the road would have to pull it down. It can't: at this speed the car leaves the road (the contact assumption failed).|F_N = 0: weightless, at the edge of leaving the road.",
   "F_N~N~n", UC_VERT},
  // u26 crest: leaves the road
  {"", UR ";" UG, DG_CREST "\nIt leaves the road when F_N = 0: m g = m v^2/R~v_max=sqrt(g*R)\n!At this speed the driver feels weightless at the top (apparent weight 0). Faster: it leaves the road.", "v_max~m/s~m", UC_VERT},
  // u27 dip: normal force
  {"", UM ";" UV ";" UR ";" UG, DG_DIP "\n!At the bottom of a dip (inside the curve) the center is ABOVE: inward is up. The normal force points up.\nInward (up): F_N - m g = m v^2/R~=F_N-m*g=m*v^2/R\nNormal force (apparent weight) = m g + m a~F_N=m*g+m*v^2/R\nAs a multiple of the weight~F_N/(m*g)=1+v^2/(g*R)",
   "F_N~N~m;F_N/(m*g)~~n", UC_VERT},
  // u28 dip: speed from F_N
  {"", UM ";F_N~normal~F_N~~N (or 2m*g);" UR ";" UG, DG_DIP "\nInward (up): F_N - m g = m v^2/R~F_N-m*g=m*v^2/R@v", "v~m/s~m", UC_VERT},
  // u29 loop top: normal force
  {"", UM ";" UV ";" UR ";" UG, DG_TOP "\n!Inside a loop at the top: the track pushes DOWN, toward the center; gravity is down too.\nInward (down): F_N + m g = m v^2/R~=F_N+m*g=m*v^2/R\nNormal force~F_N=m*v^2/R-m*g\n<F_N|The track pushes: it stays on the track.|NEGATIVE: the track would have to pull. It can't: below sqrt(g R) it leaves the track before the top.|F_N = 0: just keeps contact (the least speed).\nThe least speed that keeps contact (F_N = 0)~v_min=sqrt(g*R)",
   "F_N~N~n;v_min~m/s~m", UC_VERT},
  // u30 string, top: tension
  {"", UM ";" UV ";L~string~L~~length = radius, m;" UG, DG_TOP "\n!A string at the top: tension and gravity both point down, to the center.\nInward (down): F_T + m g = m v^2/L~=F_T+m*g=m*v^2/L\nTension (= m a - m g)~F_T=m*v^2/L-m*g\n<F_T|Taut: the string pulls.|NEGATIVE: a string can't push. It is slack before the top: the ball leaves the circle.|F_T = 0: the slowest speed that keeps it taut.\nLeast speed at the top~v_min=sqrt(g*L)",
   "F_T~N~n;v_min~m/s~m", UC_STR},
  // u31 string, bottom: tension
  {"", UM ";" UV ";L~string~L~~length = radius, m;" UG, DG_BOT "\n!At the bottom the center is above: tension up, gravity down.\nInward (up): F_T - m g = m v^2/L~=F_T-m*g=m*v^2/L\nTension: the largest on the circle~F_T=m*g+m*v^2/L", "F_T~N~m", UC_STR},
  // u32 string, bottom: speed from the tension
  {"", "F_T~tension~F_T~~N, or 4m*g (4 times the weight);m~mass~m~m~kg (empty: m);L~string~L~L~m (empty: L);" UGS, DG_BOT "\n" PL_BOT, "v~m/s~m", UC_STR},
  // u33 any angle, with energy
  {"", UM ";L~radius~L~~string length or loop radius, m;v_b~bottom~v_b~~speed at the bottom, m/s;a~angle~phi~~deg up from the bottom: 90 side, 180 top;" UG,
   DG_ANG "\n!phi from the bottom. Energy: only gravity does work (the string or track is perpendicular to v). Inward: toward the center.\nAngle in radians~ph=a*pi/180\nHeight above the bottom~h=L*(1-cos(ph))\nSpeed there: v^2 = v_b^2 - 2 g h~v=sqrt(max(v_b^2-2*g*h,0))\n<2*g*h-v_b^2|It can't get this high: it runs out of speed lower down.||\nInward: gravity's inward part is -m g cos(phi)~=F_T-m*g*cos(ph)=m*v^2/L\nTension (inside a track: the normal force)~F_T=m*v^2/L+m*g*cos(ph)\n<F_T|Taut: the string pulls (the track pushes).|NEGATIVE: a string can't push: it went slack before this point and the ball left the circle as a projectile (a track: contact lost).|F_T = 0: exactly at the edge of going slack.",
   "v~m/s~m;F_T~N~n;h~m~m", UC_STR},
  // u34 loop: launch speed
  {"", UR ";" UG, DG_TOP "\nAt the top, the least speed (F_N = 0, gravity alone inward)~v_top=sqrt(g*R)\nEnergy from the bottom: v_b^2 = v_top^2 + 2 g (2R)~v_b=sqrt(5*g*R)\nFrom rest down a frictionless ramp: m g h = m v_b^2/2~h=5*R/2\n!The top's least speed sqrt(g R) is not the launch speed: it slows on the way up (gravity changes the speed; no uniform speed here).",
   "v_top~m/s~m;v_b~m/s~m;h~m~m", UC_VERT},
// ---- E: horizontal circles, cones, rods
  // u35 conical: speed, R, period
  {"", "L~string~L~~length, m (not the radius);@theta~angle~theta~~degrees from the VERTICAL;" UG,
   DG_CONE "\n!theta from the vertical; the circle's radius is R = L sin(theta), not L.\nOrbit radius~R=L*sin(theta)\nVertical: no acceleration~=F_T*cos(theta)=m*g\nInward (horizontal)~=F_T*sin(theta)=m*v^2/R\nDivide: tan(theta) = v^2/(g R)~v=sqrt(g*R*tan(theta))\nPeriod~P=2*pi*R/v",
   "R~m~m;v~m/s~m;P~s~n", UC_CONE},
  // u36 conical: angle from the rate
  {"", "L~string~L~~length, m;" URATE ";" UG, DG_CONE "\nAngular speed~omega=2*pi*f\nFrom F_T = m omega^2 L and F_T cos(theta) = m g~c=g/(omega^2*L)\n<1-c|A cone exists (cos(theta) < 1).|Too slow: omega^2 L < g, no cone; it hangs straight down.|\nAngle from the vertical~theta=acos(min(c,1))\nOrbit radius~R=L*sin(theta)",
   "theta~~d;R~m~m", UC_CONE},
  // u37 conical: tension
  {"", UM ";" UTH ";" UG, DG_CONE "\nVertical: F_T cos(theta) = m g~F_T=m*g/cos(theta)\n!More than the weight: only the tension's vertical part holds the ball up.", "F_T~N~m", UC_CONE},
  // u38 overhead ball: radius
  {"", UV ";" UTH ";" UG, DG_CONE "\nVertical~=F_T*cos(theta)=m*g\nInward~=F_T*sin(theta)=m*v^2/R\nDivide: tan(theta) = v^2/(g R)~R=v^2/(g*tan(theta))", "R~m~m", UC_CONE},
  // u39 rod off-center
  {"", FL_ROD("", "", "", "out", "9.8"), PL_ROD, "R~m~m;v~m/s~m;P~s~n", UC_ROD},
  // u40 mass through a hole
  {"", UM ";" UV ";r~radius~r~~m;" UG, DG_TUBE "\n!The hanging mass M is at rest: F_T = M g. The same string pulls m inward: F_T = m v^2/r.\nBalance of M with the circle of m~M*g=m*v^2/r@M", "M~kg~m", "$M*g=m*v^2/r\nfrictionless hole or tube; string ~ horizontal"},
  // u41 tube: g from the period
  {"", "m_1~swinging~m_1~~kg;m_2~hanging~m_2~~kg;r~radius~r~~m (tube top to m_1);" URATE, PL_TUBE, "g~m/s^2~m", UC_TUBE},
// ---- F: released from a circle
  // u42 horizontally
  {"", UV ";h~height~h~~release height above the ground, m;" UG, DG_HREL "\n!Released moving horizontally: no vertical speed at first, and no horizontal force (no air).\nFall time: h = g t^2/2~t=sqrt(2*h/g)\nHorizontal distance~x=v*t\n!t does not depend on v: from the SAME height, double v gives double x.", "t~s~n;x~m~m", UC_REL},
  // u43 straight up
  {"", UV ";y_0~height~y_0~~release height above the ground, m;" UG, DG_UREL "\n!Released moving straight up: it rises, stops, falls back along the same vertical line.\nRise above the release point: v^2 = 2 g dy~dy=v^2/(2*g)\nHighest point above the ground~y_max=y_0+dy\nTime to the top~t_up=v/g", "dy~m~m;y_max~m~m;t_up~s~n", UC_REL},
  // u44 anywhere on a vertical circle
  {"", "R~radius~R~~circle's radius, m;H~center~H~~center's height above the ground, m;" UV ";@phi~at~position~~top, right... or deg from +x;%d~turning~sense~ccw~ccw or cw",
   "!g = 9.8 m/s^2.\nWhere it is, which way it goes~&dir\nRelease point (from the center)~x_0=R*cos(phi)\n~y_0=H+R*sin(phi)\nVelocity along the tangent~v_x=-d*v*sin(phi)\n~v_y=d*v*cos(phi)\nFlight: 0 = y_0 + v_y t - 4.9 t^2, the later root~t=(v_y+sqrt(v_y^2+2*49/5*y_0))/(49/5)\nHorizontal distance from the release point~dx=v_x*t\nHighest point above the ground (it rises only if v_y > 0)~y_max=y_0+max(v_y,0)^2/(2*49/5)",
   "v_x~m/s~n;v_y~m/s~n;t~s~n;dx~m~n;y_max~m~m", UC_REL},
// ---- G: rotating bowl
  // u45 angle, height, radius
  {"", "R_b~bowl~R_b~~bowl's radius (not the circle's), m;" URATE ";" UG, PL_BOWL, "theta~~d;h~m~m;r~m~m", UC_BOWL},
  // u46 rate for an angle
  {"", "R_b~bowl~R_b~~bowl's radius, m;" UTH ";" UG, DG_BOWL "\nFrom cos(theta) = g/(omega^2 R_b)~omega=sqrt(g/(R_b*cos(theta)))\nIn rev/s (Hz)~f=omega/(2*pi)\nPeriod~P=1/f", "omega~rad/s~n;f~Hz~n;P~s~n", UC_BOWL},
// ---- Formulas & diagrams (pages: nothing to fill in)
  // u47 kinematics
  {"", "", DG_CIRC "\nSpeed~=v=2*pi*R/P\n~=v=omega*R\nAngular speed~=omega=2*pi*f\nFrequency and period~=f=1/P\nCentripetal acceleration~=a_r=v^2/R\n~=a_r=omega^2*R\n!rpm = 60 f. One revolution = 2 pi rad. Angle fields take degrees (or pi/6rad); rate fields take 2s, 2.5Hz, 33rpm or 4rad/s.", "", "$v=omega*R"},
  // u48 net inward force
  {"", "", DG_CIRC "\nNewton's 2nd law, inward~=sum(F_in)=m*v^2/R\nAlong the axis of the circle~=sum(F_perp)=0\n!Draw only real forces: gravity, normal, tension, friction. 'Centripetal force' is their inward sum: never an extra arrow. Take inward as +.", "", "$sum(F_in)=m*v^2/R"},
  // u49 flat turn
  {"", "", DG_FLAT "\nFriction supplies the inward force~=f_s=m*v^2/R\nStatic friction's limit~=f_s<=mu_s*F_N\nTop speed~=v_max=sqrt(mu_s*g*R)\nTurntable: slipping rate~=omega_c=sqrt(mu_s*g/R)\n!Below the limit friction is only what is needed (not mu_s F_N). mu_k applies once it slides.", "", "$f_s=m*v^2/R"},
  // u50 banked
  {"", "", DG_BANK "\nNo friction~=tan(theta)=v^2/(g*R)\nVertical~=F_N*cos(theta)=m*g\nInward~=F_N*sin(theta)=m*v^2/R\n!With friction: faster than design, friction down the slope; slower, up the slope.", "", "$tan(theta)=v^2/(g*R)"},
  // u51 crest and dip
  {"", "", DG_CREST "\nCrest: inward is down~=m*g-F_N=m*v^2/R\n" DG_DIP "\nDip: inward is up~=F_N-m*g=m*v^2/R\n!Crest: it leaves the road at v = sqrt(g R) (F_N = 0).", "", "$m*g-F_N=m*v^2/R"},
  // u52 loop and string
  {"", "", DG_TOP "\nTop: both point to the center~=F_T+m*g=m*v^2/L\n" DG_BOT "\nBottom~=F_T-m*g=m*v^2/L\nAny angle phi up from the bottom~=F_T=m*v^2/L+m*g*cos(phi)\nEnergy~=v^2=v_b^2-2*g*L*(1-cos(phi))\n!Least speed at the top sqrt(g L); a full loop needs sqrt(5 g L) at the bottom. F_T < 0: slack.", "", "$F_T+m*g=m*v^2/L"},
  // u53 conical pendulum
  {"", "", DG_CONE "\nCircle's radius~=R=L*sin(theta)\nAngle and speed~=tan(theta)=v^2/(g*R)\nTension~=F_T=m*g/cos(theta)\nAngle and rate~=cos(theta)=g/(omega^2*L)", "", "$R=L*sin(theta)"},
  // u54 rod off-center
  {"", "", DG_ROD "\nOrbit radius, from the axis~=R=r+L*sin(theta)\nSpeed~=v=sqrt(g*R*tan(theta))\nPeriod~=P=2*pi*R/v", "", "$R=r+L*sin(theta)"},
  // u55 bowl
  {"", "", DG_BOWL "\nAngle~=cos(theta)=g/(omega^2*R_b)\nHeight above the bottom~=h=R_b*(1-cos(theta))\nThe circle's radius~=r=R_b*sin(theta)\n!Needs omega^2 R_b > g; slower, it stays at the bottom.", "", "$cos(theta)=g/(omega^2*R_b)"},
  // u56 release
  {"", "", DG_HREL "\nReleased horizontally~=x=v*t\n~=t=sqrt(2*h/g)\n" DG_UREL "\nReleased straight up~=y_max=y_0+v^2/(2*g)\n!It leaves along the tangent at the release point; then only gravity acts.", "", "$x=v*t"},
  // u57 calculus
  {"", "", DG_CIRC "\n!omega = d phi/dt and alpha = d omega/dt (phi in radians).\nTangential: changes the speed~=a_t=R*alpha\nRadial: changes the direction~=a_r=omega^2*R\nTheir sizes add as perpendicular vectors~=a=sqrt(a_t^2+a_r^2)\n!Uniform circular motion: alpha = 0, a_t = 0, a = a_r.", "", "$a_t=R*alpha"},
  // u58 method
  {"", "", "!1. Find the circle: its center and radius R (from the axis, not along a string or the bowl).\n!2. Free-body diagram: real forces only (gravity, normal, tension, friction). Mark the acceleration separately: toward the center.\n!3. Axes: one inward (+ toward the center), one perpendicular to the circle's plane (often vertical).\n!4. Inward: sum of the forces' inward parts = m v^2/R. Perpendicular: sum = 0 (or m a_t along the path).\n!5. Write v = 2 pi R/P or omega R if a period or rate is given.\n!6. Solve. A negative normal force or tension means the contact or the taut string failed: redo without it.",
   "", "$sum(F_in)=m*v^2/R"},
// ---- FRQ Coach. FRQ 1: two masses, a string through a tube
  // u59 (a) equipment and procedure
  {"", "", DG_TUBE "\n!EQUIPMENT: meterstick (r), stopwatch (time), marker or tape (a mark on the string just below the tube), masses of various sizes (several m_2). m_1 and m_2 are known: no balance. Not needed: spring scale, protractor.\n!MEASURE: r, from the top of the tube to the center of m_1; t, the time for 10 revolutions (P = t/10).\n!PROCEDURE: 1. Set r and mark the string just below the tube. 2. Swing m_1 in a horizontal circle, adjusting the speed so the mark stays at the tube's bottom: m_2 then hangs at REST, so F_T = m_2 g. 3. Time 10 revolutions; P = t/10. 4. Repeat 3 times and average. 5. Change m_2, keep r, repeat.\n!CONTROLS: the same r (the mark held in place), the same m_1, a horizontal circle.\n!UNCERTAINTY: timing 10 revolutions spreads the reaction-time error (about 0.2 s) over 10 periods: 10 times smaller per period. Repeat and average; use several m_2 values.",
   "", UC_TUBE},
  // u60 (b) derive g
  {"", "m_1~swinging~m_1~m_1~kg (empty: m_1);m_2~hanging~m_2~m_2~kg (empty: m_2);r~radius~r~r~m (empty: r);*f~rate~P~Ps~period, 2.1s (empty: P s)", PL_TUBE, "g~m/s^2~m", UC_TUBE},
  // u61 (c) choose five trials
  {"", "[r~list~r~0.3,0.3,0.3,0.3,0.3,0.3,0.4,0.4~m, one per trial;[M~list~m_2~0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2~kg, one per trial;[F~list~F_T~4.8,6.0,6.9,11,8.7,9.9,11,12.0~N, one per trial;[v~list~v~3.8,4.2,4.5,4.8,5.1,5.4,6.6,6.9~m/s, one per trial;" UG,
   "Trials to use for F_T against v (m_1 fixed)~&trials\n!Answer pattern: hold r fixed (most trials share one r: the control), drop the trial whose F_T disagrees with m_2 g (the others agree within a few percent), keep five.",
   "trials~~n", "$F_T=m_2*g\n$F_T=m_1*v^2/r\nkeep r fixed; check F_T against m_2 g"},
  // u62 (d) m_2 starts moving up
  {"", "m_2~hanging~m_2~m_2~kg (empty: m_2);a~accel~a~a~m/s^2, up + (empty: a);" UGS,
   "!Velocity is not acceleration. Moving up at a steady speed: a = 0 and F_T = m_2 g, unchanged. 'Starts moving upward' from rest: it speeds up, so a points UP.\nNewton's 2nd law on m_2, up +~F_T-m_2*g=m_2*a@F_T\n<a|a up: F_T = m_2 (g + a) > m_2 g, the tension INCREASES.|a down: the tension decreases.|a = 0: the tension stays m_2 g (constant velocity, even while moving).\n!Starting upward means a > 0 at that moment: increase.",
   "F_T~N~m", "$F_T-m_2*g=m_2*a\nup +; a is the acceleration, not the velocity"},
  // u63 (e) can the string be horizontal?
  {"", "", DG_TILT "\n!No, not exactly. In words: m_1's weight pulls down, and the string is the only thing that can hold m_1 up. A horizontal string has no vertical part, so nothing would balance the weight: the string must slant down from the tube.\n!Faster swinging makes the tilt smaller but never zero: the tension's horizontal part grows with v^2 while its vertical part must still equal m_1 g.\nWith numbers: the tilt below horizontal~=tan(beta)=g*r/v^2\n!The packet's model (F_T = m_1 v^2/r, r the string length) treats the string as horizontal: a good approximation when v^2 is much larger than g r. Some keys also accept Yes with that reasoning; 'very nearly horizontal, never exactly' is the safe answer.",
   "", "$tan(beta)=g*r/v^2"},
// ---- FRQ 2: a ball swung overhead, the string breaks
  // u64 (a) forces
  {"", "", DG_OVR1 "\n!Two real forces only: tension F_T along the string, toward the hand, and gravity m g, down. Nothing else touches the ball.\n" DG_FORCE2 "\n!Their components (dashed) and the acceleration (red, horizontal, toward the axis): F_T cos(theta) balances m g; F_T sin(theta) is the net force, inward. 'Centripetal force' names that net force: do not add it as a third arrow.",
   "", "$F_T*sin(theta)=m*v_0^2/R"},
  // u65 (b) derive R
  {"", "v~speed~v_0~v_0~m/s (empty: v_0);@theta~angle~theta~theta~from the vertical (empty: theta);" UGS,
   DG_FORCE2 "\nVertical: no acceleration~=F_T*cos(theta)=m*g\nInward: the net force~=F_T*sin(theta)=m*v^2/R\nDivide: tan(theta) = v^2/(g R)~=tan(theta)=v^2/(g*R)\nSolve for R~R=v^2/(g*tan(theta))", "R~m~m", UC_CONE},
  // u66 (c) fall time
  {"", "h~height~h~h~m above the ground (empty: h);" UGS,
   DG_HREL "\n!The string breaks: the ball moves along the tangent of a HORIZONTAL circle, so its velocity v_1 is horizontal. Vertical start speed 0; gravity alone acts.\nVertical: h = g t^2/2~h=g*t^2/2@t\n!t depends only on h and g, not on v_1.", "t~s~n", UC_REL},
  // u67 (d) double the speed
  {"", "v~speed~v_1~v_1~when it breaks, m/s (empty: v_1);k~factor~k~2~speed multiplied by;h~height~h~h~m (empty: h);" UGS,
   "Fall time (part c)~t=sqrt(2*h/g)\nDistance before~x=v*t\nDistance with k v from the SAME height~x_k=k*v*t\nRatio~x_k/x=x_k/x\n!Yes, twice as far, IF the release height h is the same: t does not depend on the speed. Careful: with the same string a faster swing makes theta larger and lifts the ball, so h changes. 'Twice as far' assumes h held fixed (distance measured horizontally from the release point, no air).",
   "t~s~n;x~m~m;x_k~m~m;x_k/x~~n", UC_REL},
// ---- FRQ 3: a vertical circle, tension 4 m g at the bottom
  // u68 (a) speed at the bottom
  {"", "F_T~tension~F_T~4m*g~N (empty: 4 m g);m~mass~m~m~kg (empty: m);L~string~L~L~m (empty: L);" UGS,
   DG_BOT "\n!The ball just clears the ground at the bottom, A. There the center is above: tension up, gravity down.\n" PL_BOT, "v~m/s~m", UC_STR},
  // u69 (b) rank the tensions
  {"", "", DG_ABC "\n!Inward at any point: F_T - m g cos(phi) = m v^2/L, phi up from A. Gravity's inward part: -m g at A (it points away from the center), 0 at B (tangential), about +m g near the top, C (toward the center).\nAt A (bottom)~=F_T_A=m*g+m*v_A^2/L\nAt B (side)~=F_T_B=m*v_B^2/L\nAt C (near the top)~=F_T_C=m*v_C^2/L-m*g\n!Ranking: F_T at A > at B > at C.\n!Paragraph chain: (1) the net inward force is m v^2/L. (2) The ball slows from A to C, so the inward force needed drops. (3) At A gravity points away from the center, so the string supplies m g MORE than m v^2/L; at B gravity has no inward part; near C gravity already supplies inward force, so the string supplies less. (4) Both effects make the tension decrease from A to B to C.\n!Taut check, with energy alone (v_A^2 = 3 g L): F_T = m g (1 + 3 cos(phi)) reaches 0 at cos(phi) = -1/3, phi = 109.5 deg: past B the string would go slack before the top. Staying on the circle up to C needs energy added (the hand keeps swinging it): the packet's 'continues to move in a circle' assumes that.",
   "", "$F_T=m*v^2/L+m*g*cos(phi)"},
  // u70 (c)(i) released at B
  {"", "", DG_B "\n!Student 1: straight up, then straight back down. In words: the ball moves counterclockwise, so at B (the rightmost point) its velocity is tangent to the circle and points straight UP. Once released nothing pushes it sideways: no horizontal velocity, no horizontal force. Gravity slows it, stops it and brings it back down the same vertical line.\n!Student 2 would need a sideways velocity at the release: true at the bottom (moving right) or the top (moving left), not at B.",
   "", "$v_x=0"},
  // u71 (c)(ii) maximum height
  {"", "v~speed~v_0~v_0~at B, m/s (empty: v_0);L~string~L~L~m (empty: L);" UGS,
   DG_UREL "\n!B is level with the center: L above A, and A is at the ground. At B the velocity is straight up.\nRise above B: 0 = v_0^2 - 2 g dy~dy=v^2/(2*g)\nHighest point above the ground~y_max=L+dy\n!With energy alone from the bottom (v_A^2 = 3 g L): v_B^2 = g L, so dy = L/2 and y_max = 3L/2. The packet's answer y = v_0^2/(2g) + y_0 is the same with y_0 = L.",
   "dy~m~m;y_max~m~m", UC_REL},
// ---- FRQ 4: a penny on a turntable
  // u72 (a) design the experiment
  {"", "", PL_MU "\n!EQUIPMENT: meterstick or ruler, stopwatch (or a phone video), the turntable with its speed knob.\n!MEASURE: r, from the turntable's center to the penny; t, the time for 10 revolutions at the fastest setting where the penny does NOT slide (P = t/10). The mass is not needed for mu_s.\n!PROCEDURE: 1. Place the penny at a measured r. 2. Raise the speed in small steps until it slides; go back one step (it holds). 3. Time 10 revolutions there; P = t/10. 4. Repeat 3 times. 5. Repeat at several r.\n!CONTROLS: the same penny and surface (clean, dry), placed the same way, small speed steps.\n!UNCERTAINTY: time 10 revolutions; bracket the slipping point (last setting that holds, first that slips); repeat and average; graph several r.",
   "", "$mu_s=4*pi^2*r/(g*P^2)"},
  // u73 (b) derive mu_s
  {"", "r~radius~r~r~m (empty: r);*f~rate~P~Ps~at the edge of slipping (empty: P s);" UGS,
   PL_MU "\n!At the edge of slipping static friction is at its maximum, mu_s F_N, and it alone supplies the inward force.\nVertical~=F_N=m*g\nInward, at the edge~=mu*m*g=m*v^2/r\nSpeed from the period~v=2*pi*r*f\nSolve for mu_s~mu*m*g=m*v^2/r@mu", "mu~~n", UC_TURN},
  // u74 (c) the graph
  {"", "", DG_GRAPH "\n!The graph: y = 4 pi^2 r/g (s^2) against x = P^2 (s^2), one point per position r.\nPart (b) rearranged into a line~=4*pi^2*r/g=mu*P^2\n!So the slope is mu_s, with no units (s^2 over s^2), through the origin. Read from two far-apart points of the line, not data points.\n!Maximum static friction: f_max = mu_s m g. The slope gives mu_s; with the penny's mass m (known, or weighed) YES, f_max follows; each point also gives it, f_max = m 4 pi^2 r/P^2. The graph alone, without m, gives only mu_s.\n!Swap the axes (y = P^2, x = 4 pi^2 r/g) and the slope is 1/mu_s. A label written 4 pi r^2/g is a typo: only 4 pi^2 r/g has units s^2.",
   "", "$4*pi^2*r/g=mu_s*P^2"},
  // u75 (c) graph my data
  {"", "[r~list~r~~m, one per position: 0.05,0.08,0.1;[P~list~P~~s, the period at each (t/10);" UG ";m~mass~m~m~penny's mass, kg (empty: m)",
   "Points: x = P^2 and y = 4 pi^2 r/g (both in s^2)~P^2~x=evalf(P.^2)\n~4*pi^2*r/g~y=evalf(4*pi^2*r/g)\nBest line~&fit\n!Model y = mu_s x: a line through the origin, so mu_s = s_0 (no units). A large intercept b means a systematic error (r to the wrong point, timing).\nMaximum static friction: needs the mass m~f_max=s_0*m*g",
   "s_0~~n;f_max~N~m", "$4*pi^2*r/g=mu_s*P^2\nslope s_0 = mu_s (s^2 / s^2: no units)"},
  // u76 (c) from a fitted slope
  {"", "s~slope~s~~your line's slope;%k~axes~swapped~0~0: y = 4pi^2 r/g vs x = P^2, 1: swapped;m~mass~m~m~kg (empty: m);" UG,
   "!y = 4 pi^2 r/g against x = P^2: slope = mu_s. Swapped (y = P^2): slope = 1/mu_s. Both axes in s^2: no units.\nmu_s from the slope~mu=when(k==0,s,1/s)\nMaximum static friction~f_max=mu*m*g", "mu~~n;f_max~N~m", "$4*pi^2*r/g=mu_s*P^2\nslope = mu_s, or 1/mu_s with the axes swapped"},
// ---- FRQ 5: a sphere on a string from an off-center rod
  // u77 (a) forces, net force, acceleration
  {"", "", DG_ROD "\n!Applied forces (black): tension F_T along the string, toward the rod's tip, and gravity m g, down. Only these two.\n!Net force and acceleration (red): horizontal, toward the axis of rotation (not toward the rod). The net force is the sum of F_T and m g, not a third force.\n" DG_FORCE2 "\n!Components (dashed): F_T cos(theta) up balances m g; F_T sin(theta), toward the axis, is the net force.",
   "", "$F_T*sin(theta)=m*v^2/R"},
  // u78 (b) derive v
  {"", FL_ROD("L", "r", "theta", "out", "g"), PL_ROD, "v~m/s~m", UC_ROD},
  // u79 (c) calculate v
  {"", FL_ROD("0.5", "0.2", "30", "out", "9.8"), PL_ROD, "R~m~m;v~m/s~m;P~s~n", UC_ROD},
  // u80 (d) period
  {"", "L~string~L~0.5~length, m;r~offset~r~0.2~rod to the axis, m;@theta~angle~theta~30~degrees from the vertical;v~speed~v~?~m/s (empty: from part c);" UG,
   "Orbit radius (outward)~R=r+L*sin(theta)\n?Speed (part c)~v=sqrt(g*R*tan(theta))\nPeriod: one circumference at speed v~P=2*pi*R/v", "P~s~n", UC_ROD},
  // u81 (e) rod moved inward, same speed
  {"", "L~string~L~0.5~m;r~before~r~0.2~rod to the axis before, m;r_2~after~r_2~0.1~closer to the axis, m;@theta~angle~theta~30~degrees, before;" UG,
   "!Held FIXED: the sphere's speed v (from before). Changed: the rod's offset, r to r_2, closer to the axis.\nOrbit radius before~R=r+L*sin(theta)\nThe fixed speed~v=sqrt(g*R*tan(theta))\nNew angle: tan(t_2) g (r_2 + L sin(t_2)) = v^2 (solved numerically)~t_2=fsolve(tan(x)*g*(r_2+L*sin(x))=v^2,x=theta)\n<t_2-theta|LARGER angle: at the same v a smaller circle needs more inward force, so the string tilts more (tan(theta) = v^2/(g R)).|Smaller angle.|The same angle.",
   "v~m/s~m;t_2~~d", UC_ROD},
// ---- FRQ 6: a block in a rotating hemispherical bowl
  // u82 (a) forces and acceleration
  {"", "", DG_BOWL "\n!Applied forces (black): the normal force F_N, perpendicular to the bowl's surface, so along the radius toward the bowl's center; gravity m g, down. Smooth bowl: no friction.\n!Acceleration (red): horizontal, toward the axis (the center of the block's circle), not toward the bowl's center.\n!Geometry: R_b is the bowl's radius; the block's circle has r = R_b sin(theta); its height above the bottom is h = R_b - R_b cos(theta).",
   "", "$r=R_b*sin(theta)"},
  // u83 (b) derive theta
  {"", "R_b~bowl~R_b~R~bowl radius, m (empty: the letter R);*f~rate~f~fHz~(empty: f Hz);" UGS,
   DG_BOWL "\nAngular speed~omega=2*pi*f\nVertical~=F_N*cos(theta)=m*g\nInward: the circle's radius is R_b sin(theta)~=F_N*sin(theta)=m*omega^2*R_b*sin(theta)\n!Divide by sin(theta): F_N = m omega^2 R_b; put it in the vertical equation:\nSo~cos(theta)=g/(omega^2*R_b)\n!theta = arccos(g/(4 pi^2 f^2 R_b)). A key writing tan(theta) = 4 pi^2 r f^2/g uses R_b as the circle's radius; the circle's radius is R_b sin(theta).",
   "cos(theta)~~n", UC_BOWL},
  // u84 (c)(d) theta and the height
  {"", "R_b~bowl~R_b~0.1~bowl's radius, m;*f~rate~f~2.5Hz~Hz;" UG, PL_BOWL "\n!A key giving 68 deg for 0.1 m and 2.5 Hz used R_b as the circle's radius (tan(theta) = omega^2 R_b/g). With r = R_b sin(theta): 66.6 deg.",
   "theta~~d;h~m~m;r~m~m", UC_BOWL},
