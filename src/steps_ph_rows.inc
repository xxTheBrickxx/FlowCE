// steps_ph_rows.inc - the Physics edition's problems, as text: PH_SRC[], one row per problem (the format: steps_ph.inc's
// top). Not compiled into the calculator's app: tools/personal/phzip.sh compresses these rows into steps_ph_z.inc (the
// app decodes one row at a time, steps_ph.inc phrow); the host build compiles both and checks they agree. After any
// change here or in steps_ph_ucm.inc: bash tools/personal/phzip.sh.
// ---- shared pieces
#define PH_MV "m~mass~m~~mass in kg: 3, or m;"
#define PH_VIF "v_i~before~v_i~~velocity just before, signed: + or -;v_f~after~v_f~~velocity just after, signed (sticks: 0)"
#define PH_P "Momentum p = m v, before and after~p_i=m*v_i\n~p_f=m*v_f\n"
#define PH_DP PH_P "Change in momentum: final minus initial~p_f-p_i=p_f-p_i\n"
#define PH_ALL3 PH_DP "Its size (what |p_f - p_i| asks)~abs(p_f-p_i)=abs(p_f-p_i)\nChange in the size of p (|p_f| - |p_i|)~abs(p_f)-abs(p_i)=abs(p_f)-abs(p_i)\n" \
  "!p_f - p_i is a vector change: a reversal adds the two sizes. |p_f| - |p_i| only compares the sizes, so it is a different number.\n"
#define PH_CBOUNCE "$J_net=p_f-p_i=m*v_f-m*v_i\n$p=m*v\nv_i, v_f: signed velocities (+ along the axis)\nJ_net: impulse of the NET force (all forces)\nholds for any motion: Newton's 2nd law over time"
#define PH_CFORCE "$F_avg=J_net/dt\n$J_net=J_contact+J_gravity, J_gravity=-m*g*dt\ndt: contact time (s); up is +\nF_avg: average force over dt; contact force\n= the floor's or wall's push alone"
#define PH_DROP "Speed at impact from the drop (m g h = m v^2/2)~v_i=-sqrt(2*g*h_1)\nSpeed after, from the rebound height~v_f=sqrt(2*g*h_2)\n"
#define PH_G "g~gravity~g~9.8~free-fall acceleration, m/s^2"
#define PH_CSTICK "$m_1*v_1+m_2*v_2=(m_1+m_2)*v\nv: the common velocity after they join\nvalid when no outside impulse acts during\nthe hit (friction, a push): the hit is short\nkinetic energy is NOT conserved"
#define PH_F12 "m_1~mass~m_1~~first object's mass;v_1~velocity~v_1~~first object's velocity, signed;m_2~mass~m_2~~second object's mass;v_2~velocity~v_2~0~second's velocity, signed (empty: at rest)"
#define PH_CELAS "$m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f\n$v_1-v_2=-(v_1f-v_2f)\n$v_1f=((m_1-m_2)*v_1+2*m_2*v_2)/(m_1+m_2)\nelastic: kinetic energy conserved too\nequal masses swap velocities"
#define PH_V2D "^v_1~velocity~v_1~~10,E or 20,S or (3,-4) or 15,N30E;m_2~mass~m_2~~second object's mass;^v_2~velocity~v_2~~speed,direction or (x,y) components"
#define PH_C2D "$m_1*v_1+m_2*v_2=(m_1+m_2)*v\none equation for x (east +), one for y (north +)\nvelocities: (x,y), or speed,direction: 10,E\n15,N30E: 30 deg from north toward east\nvalid: no outside impulse during the hit"
#define PH_CEXP "$M*v_0=m_1*v_1+m_2*v_2\n$v_cm=(m_1*v_1+m_2*v_2)/(m_1+m_2)\nM=m_1+m_2: total mass; v_0 before\ninternal forces only: momentum and v_cm\ndo not change (the explosion is internal)"
#define PH_CSPR "$U=k*x^2/2\n$m_1*v_1+m_2*v_2=(m_1+m_2)*v\nat max compression both move together\n(same v, can be nonzero); the spring holds\nthe kinetic energy lost: U=K_before-K_after"
static const phprob PH_SRC[] = {
#ifdef FLOWCE_PH_MOM // (unit 1: momentum, impulse and collisions)
  // 1-3 it bounces off a floor (up +): p_f - p_i, |p_f - p_i|, |p_f| - |p_i|: all three worked, the one asked boxed
  {"up|down", PH_MV PH_VIF, PH_ALL3, "p_f-p_i~kg*m/s~s", PH_CBOUNCE},
  {"up|down", PH_MV PH_VIF, PH_ALL3, "abs(p_f-p_i)~kg*m/s~m", PH_CBOUNCE},
  {"up|down", PH_MV PH_VIF, PH_ALL3, "abs(p_f)-abs(p_i)~kg*m/s~n", PH_CBOUNCE},
  // 4 average net force, 5 average contact force (gravity counts), 6 floor's impulse with no contact time
  {"up|down", PH_MV PH_VIF ";dt~contact~dt~~contact time in s", PH_DP "Impulse of the net force~J_net=p_f-p_i\nAverage net force~F_net=J_net/dt", "F_net~N~s", PH_CFORCE},
  {"up|down", PH_MV PH_VIF ";dt~contact~dt~~contact time in s;" PH_G, PH_DP "Impulse of the net force~J_net=p_f-p_i\nGravity's impulse (down: -)~J_g=-m*g*dt\nNet = contact + gravity, so~J_c=J_net-J_g\nAverage contact force (the floor alone)~F_c=J_c/dt", "F_c~N~s", PH_CFORCE},
  {"up|down", PH_MV PH_VIF, PH_DP "Impulse of the net force~J_net=p_f-p_i\n!No contact time: assume a short impact. Gravity's impulse m g dt is then tiny next to J_net, so the floor's impulse is about J_net.\nFloor's impulse (short-impact approximation)~J_c=J_net", "J_c~N*s~s", PH_CFORCE},
  // 7 v_f from the impulse, 8 contact time from the average net force
  {"up|down", PH_MV "v_i~before~v_i~~velocity before, signed;J~impulse~J_net~~net impulse, signed", "Impulse-momentum theorem~J=m*v_f-m*v_i@v_f", "v_f~m/s~s", PH_CBOUNCE},
  {"up|down", PH_MV PH_VIF ";F~force~F_net~~average net force, signed", PH_DP "Impulse of the net force~J_net=p_f-p_i\nContact time: dt = J_net / F_net~dt=J_net/F", "dt~s~n", PH_CFORCE},
  // 9 forces given: the velocity after (it may still move down)
  {"up|down", PH_MV "v_i~before~v_i~~velocity before, signed (down: -);F_c~contact~F_c~~average upward contact force, N;dt~time~dt~~how long it pushes, s;" PH_G,
   "Net force: the contact force up, gravity down~F_net=F_c-m*g\nImpulse of the net force~J_net=F_net*dt\nVelocity after: v_f = v_i + J_net / m~v_f=v_i+J_net/m", "v_f~m/s~s", PH_CFORCE},
  // 10 dropped from h_1, rebounds to h_2: impulse; 11 with the contact time: the floor's average force
  {"up|down", PH_MV "h_1~dropped~h_1~~drop height, m;h_2~rebound~h_2~~rebound height, m;" PH_G, PH_DROP PH_DP "Impulse of the net force~J_net=p_f-p_i", "J_net~N*s~s",
   "$v=sqrt(2*g*h)\n$J_net=m*v_f-m*v_i\nup is +: v_i<0 (falling), v_f>0 (rising)\nh_1: drop height, h_2: rebound height\nno air resistance"},
  {"up|down", PH_MV "h_1~dropped~h_1~~drop height, m;h_2~rebound~h_2~~rebound height, m;dt~contact~dt~~contact time, s;" PH_G,
   PH_DROP PH_DP "Impulse of the net force~J_net=p_f-p_i\nGravity's impulse (down: -)~J_g=-m*g*dt\nNet = contact + gravity, so~J_c=J_net-J_g\nAverage force of the floor~F_c=J_c/dt", "F_c~N~s",
   "$v=sqrt(2*g*h)\n$F_c=(J_net+m*g*dt)/dt\nup is +; the floor's push alone\nno air resistance"},
  // 12 rebound height from the speed after, 13 impact speed from the drop height
  {"", "v~speed~v~~speed leaving the floor, m/s;" PH_G, "Energy: m v^2/2 = m g h~m*v^2/2=m*g*h@h", "h~m~m", "$h=v^2/(2*g)\nkinetic energy at the floor = potential\nenergy at the top; no air resistance"},
  {"", "h~height~h~~drop height, m;" PH_G, "Energy: m g h = m v^2/2~m*g*h=m*v^2/2@v", "v~m/s~m", "$v=sqrt(2*g*h)\nthe speed just before it hits"},
  // 14-18 a wall or a puck (right +): the same as the floor's, sideways
  {"right|left", PH_MV PH_VIF, PH_ALL3, "p_f-p_i~kg*m/s~s", PH_CBOUNCE},
  {"right|left", PH_MV PH_VIF, PH_ALL3, "abs(p_f-p_i)~kg*m/s~m", PH_CBOUNCE},
  {"right|left", PH_MV PH_VIF, PH_ALL3, "abs(p_f)-abs(p_i)~kg*m/s~n", PH_CBOUNCE},
  {"right|left", PH_MV PH_VIF ";dt~contact~dt~~contact time in s", PH_DP "Impulse of the net force~J_net=p_f-p_i\nAverage net force~F_net=J_net/dt", "J_net~N*s~s;F_net~N~s", "$J_net=m*v_f-m*v_i\n$F_avg=J_net/dt\nright is +: v signed\nsideways: gravity does not act along the axis"},
  {"right|left", PH_MV "v_i~before~v_i~~velocity before, signed;J~impulse~J_net~~net impulse, signed", "Impulse-momentum theorem~J=m*v_f-m*v_i@v_f", "v_f~m/s~s", PH_CBOUNCE},
  // 19 J from F(t), 20 v_f from F(t)
  {"right|left", "$F~force~F(t)~~F in t: 10+6t^2 (signed);t_1~from~t_1~0~start time, s;t_2~to~t_2~~end time, s", "Impulse: the area under F(t)~J=integrate(F,t,t_1,t_2)", "J~N*s~s",
   "$J=integrate(F(t),t,t_1,t_2)\n$p_f=p_i+J\nF(t): the net force, signed\narea below the t-axis counts negative"},
  {"right|left", "$F~force~F(t)~~F in t: 10+6t^2 (signed);t_1~from~t_1~0~start time, s;t_2~to~t_2~~end time, s;m~mass~m~~mass in kg;v_i~before~v_i~0~velocity at t_1 (empty: at rest)",
   "Impulse: the area under F(t)~J=integrate(F,t,t_1,t_2)\nImpulse-momentum: p_f = p_i + J~v_f=v_i+J/m", "J~N*s~s;v_f~m/s~s", "$J=integrate(F(t),t,t_1,t_2)\n$v_f=v_i+J/m\nF(t): the net force on the mass m"},
  // 21-23 a graph: the corner points; J, v_f, the net work (kinetic energy)
  {"right|left", "#P~graph~(t,F)~~corners: (0,0),(2,4),(4,0),(6,-2)", "&graph\nImpulse = the signed area~J=A", "J~N*s~s", "$J=sum(area of each piece)\none trapezoid between corners: (F_1+F_2)/2*dt\nbelow the t-axis: negative area\nenter every corner, crossings too"},
  {"right|left", "#P~graph~(t,F)~~corners: (0,0),(2,4),(4,0),(6,-2);m~mass~m~~mass in kg;v_i~before~v_i~0~velocity at the start, signed", "&graph\nImpulse = the signed area~J=A\nImpulse-momentum: p_f = p_i + J~v_f=v_i+J/m", "J~N*s~s;v_f~m/s~s",
   "$J=sum(signed areas)\n$v_f=v_i+J/m\nthe graph is the net force"},
  {"right|left", "#P~graph~(t,F)~~corners: (0,0),(2,4),(4,0),(6,-2);m~mass~m~~mass in kg;v_i~before~v_i~0~velocity at the start, signed", "&graph\nImpulse = the signed area~J=A\nImpulse-momentum: p_f = p_i + J~v_f=v_i+J/m\nNet work = change in kinetic energy~W=m*v_f^2/2-m*v_i^2/2", "W~J~n",
   "$W_net=K_f-K_i=m*v_f^2/2-m*v_i^2/2\nwork-energy theorem; v_f from the impulse"},
  // 24 a graph of the force's size: its direction asked
  {"right|left", "#P~graph~(t,abs(F))~~corners of the size graph: (0,0),(1,5),(3,0);s~sign~s~~direction: 1 for +, -1 for -", "&graph\nThe graph gives the size; the direction is its sign~J=s*A", "J~N*s~s",
   "$J=s*(area)\na graph of |F| has no sign: the problem's\nwords give the direction (s=1 or -1)"},
  // 25 v(t) given: F = m dv/dt at a time
  {"right|left", PH_MV "$v~velocity~v(t)~~v in t: 3t^2-2t;t_1~at~t~~the time, s", "Acceleration: a = dv/dt~a=diff(v,t)\nNet force F = m a, at that time~m*a(t_1)~F=m*subst(a,t,t_1)", "F~N~s",
   "$F_net=m*dv/dt\nconstant mass; v(t): velocity in m/s\nthe net force, at the time asked"},
  // 26 net work from the speeds, 27 work of F(x), 28 its speed after
  {"", PH_MV "v_i~before~v_i~~speed before, m/s;v_f~after~v_f~~speed after, m/s", "Net work = change in kinetic energy~W=m*v_f^2/2-m*v_i^2/2", "W~J~n", "$W_net=m*v_f^2/2-m*v_i^2/2\nwork-energy theorem: net work, all forces"},
  {"right|left", "$F~force~F(x)~~F in x: 6x^2-2x (signed);x_1~from~x_1~0~start position, m;x_2~to~x_2~~end position, m", "Work: the area under F(x)~W=integrate(F,x,x_1,x_2)", "W~J~n",
   "$W=integrate(F(x),x,x_1,x_2)\nF along the motion; area below the axis: -"},
  {"right|left", "$F~force~F(x)~~net force in x: 6x^2-2x;x_1~from~x_1~0~start position, m;x_2~to~x_2~~end position, m;m~mass~m~~mass in kg;v_i~before~v_i~0~speed at x_1",
   "Work: the area under F(x)~W=integrate(F,x,x_1,x_2)\nWork-energy: m v_f^2/2 = m v_i^2/2 + W~m*v_f^2/2=m*v_i^2/2+W@v_f", "v_f~m/s~m", "$W=integrate(F(x),x,x_1,x_2)\n$m*v_f^2/2=m*v_i^2/2+W\nF: the net force"},
  // 29 they stick: v, 30 the kinetic energy lost, 31-33 one input missing
  {"right|left", PH_F12, "Momentum before = momentum after~m_1*v_1+m_2*v_2=(m_1+m_2)*v@v", "v~m/s~s", PH_CSTICK},
  {"right|left", PH_F12, "Momentum before = momentum after~m_1*v_1+m_2*v_2=(m_1+m_2)*v@v\nKinetic energy before~K_i=m_1*v_1^2/2+m_2*v_2^2/2\nKinetic energy after~K_f=(m_1+m_2)*v^2/2\nLost to heat, sound, deformation~K_lost=K_i-K_f\nThe fraction lost~K_lost/K_i=K_lost/K_i", "K_lost~J~n;K_lost/K_i~~n", PH_CSTICK},
  {"right|left", "m_1~mass~m_1~~first object's mass;v_1~velocity~v_1~~first object's velocity, signed;v_2~velocity~v_2~0~second's velocity before (empty: at rest);v~after~v~~common velocity after, signed",
   "Momentum before = momentum after~m_1*v_1+m_2*v_2=(m_1+m_2)*v@m_2", "m_2~kg~m", PH_CSTICK},
  {"right|left", "m_1~mass~m_1~~first object's mass;m_2~mass~m_2~~second object's mass;v_2~velocity~v_2~0~second's velocity before (empty: at rest);v~after~v~~common velocity after, signed",
   "Momentum before = momentum after~m_1*v_1+m_2*v_2=(m_1+m_2)*v@v_1", "v_1~m/s~s", PH_CSTICK},
  {"right|left", "m_1~mass~m_1~~first object's mass;v_1~velocity~v_1~~first object's velocity, signed;m_2~mass~m_2~~second object's mass;v~after~v~~common velocity after, signed",
   "Momentum before = momentum after~m_1*v_1+m_2*v_2=(m_1+m_2)*v@v_2", "v_2~m/s~s", PH_CSTICK},
  // 34 elastic: both velocities after; 35 v_1f known: v_2f; 36 v_2f known: v_1f
  {"right|left", PH_F12, "Momentum is conserved~=m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f\nElastic: the relative velocity reverses~=v_1-v_2=-(v_1f-v_2f)\nSolving the two together~v_1f=((m_1-m_2)*v_1+2*m_2*v_2)/(m_1+m_2)\n~v_2f=((m_2-m_1)*v_2+2*m_1*v_1)/(m_1+m_2)\nCheck: the kinetic energy is the same~K_i=m_1*v_1^2/2+m_2*v_2^2/2\n~K_f=m_1*v_1f^2/2+m_2*v_2f^2/2",
   "v_1f~m/s~s;v_2f~m/s~s", PH_CELAS},
  {"right|left", PH_F12 ";v_1f~after~v_1f~~first object's velocity after, signed", "Momentum is conserved~m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f@v_2f\nKinetic energy before~K_i=m_1*v_1^2/2+m_2*v_2^2/2\nKinetic energy after~K_f=m_1*v_1f^2/2+m_2*v_2f^2/2\nLost (0: elastic; negative: impossible without stored energy)~K_lost=K_i-K_f",
   "v_2f~m/s~s;K_lost~J~n", "$m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f\nmomentum alone; they separate but some\nkinetic energy may be lost (inelastic)"},
  {"right|left", PH_F12 ";v_2f~after~v_2f~~second object's velocity after, signed", "Momentum is conserved~m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f@v_1f\nKinetic energy before~K_i=m_1*v_1^2/2+m_2*v_2^2/2\nKinetic energy after~K_f=m_1*v_1f^2/2+m_2*v_2f^2/2\nLost (0: elastic; negative: impossible without stored energy)~K_lost=K_i-K_f",
   "v_1f~m/s~s;K_lost~J~n", "$m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f\nmomentum alone; inelastic: K may drop"},
  // 37 they stick at an angle, 38 one velocity after known, 39 is this pair possible, 40 outside impulse along an axis, 41 a vector
  {"2d", "m_1~mass~m_1~~first object's mass;" PH_V2D, "Momentum before, each direction~p=m_1*v_1+m_2*v_2\nTogether after: v = p / (m_1 + m_2)~v=p/(m_1+m_2)", "v~m/s~v", PH_C2D},
  {"2d", "m_1~mass~m_1~~first object's mass;" PH_V2D ";^v_1f~after~v_1f~~first object's velocity after", "Momentum before, each direction~p=m_1*v_1+m_2*v_2\nThe second's momentum after: the rest~p_2f=p-m_1*v_1f\nIts velocity~v_2f=p_2f/m_2", "v_2f~m/s~v",
   "$m_1*v_1+m_2*v_2=m_1*v_1f+m_2*v_2f\neach direction (x east, y north) on its own\nno outside impulse during the hit"},
  {"2d", "^p~before~p~~total momentum before: (x,y) or size,direction;^q_1~after~p_1f~~first object's momentum after;^q_2~after~p_2f~~second object's momentum after", "Total momentum after~q=q_1+q_2\n&possible", "possible~~n",
   "$p_1f+p_2f=p_before\ntip to tail, the arrows after must end where\nthe arrow before ends: both x and y match\nany pair whose sum differs is impossible"},
  {"2d", "m_1~mass~m_1~~first object's mass;" PH_V2D ";a~outside~axis~~the outside impulse acts along: x or y", "Momentum before, each direction~p=m_1*v_1+m_2*v_2\n&extaxis", "p_x~kg*m/s~n;p_y~kg*m/s~n",
   "$J_ext=0 along an axis: p along it conserved\nan outside push along y (the ground, a wall)\nchanges p_y only: p_x stays the same"},
  {"2d", "^v~vector~v~~(3,-4), 10,E, 20,S or 15,N30E", "The vector, in components~v=v", "v~~v", "$abs(v)=sqrt(v_x^2+v_y^2)\n$theta=atan(abs(v_y)/abs(v_x))\nx: east, y: north; N30E: from north, 30 deg\ntoward east"},
  // 42 two pieces (at rest or moving), 43 three pieces in the plane, 44 gun and bullet (speed relative to the gun), 45 thrown at an angle
  {"right|left", "m_1~piece 1~m_1~~mass of a piece: 3m/4;v_1~velocity~v_1~~its velocity after, signed: -v0/2;m_2~piece 2~m_2~~mass of the other piece: m/4;v_0~before~v_0~0~velocity before (empty: at rest)",
   "Total mass (the pieces together)~M=m_1+m_2\nMomentum before = momentum after~M*v_0=m_1*v_1+m_2*v_2@v_2", "v_2~m/s~s", PH_CEXP},
  {"2d", "m_1~piece 1~m_1~~mass of piece 1;^v_1~velocity~v_1~~its velocity: 10,E or (3,4);m_2~piece 2~m_2~~mass of piece 2;^v_2~velocity~v_2~~its velocity;m_3~piece 3~m_3~~mass of piece 3",
   "!From rest: the total momentum is 0 before and after.\nThe third piece's momentum: the rest~p_3=-(m_1*v_1+m_2*v_2)\nIts velocity~v_3=p_3/m_3", "v_3~m/s~v", "$m_1*v_1+m_2*v_2+m_3*v_3=0\nfrom rest; each direction on its own"},
  {"right|left", "M~gun~M~~gun, cannon or boat mass;m~bullet~m~~bullet, ball or diver mass;u~relative~u~~its speed relative to the gun, signed",
   "!u is measured from the moving gun: the ground velocity of the bullet is v_b = V + u.\nFrom rest: 0 = M V + m v_b~0=M*V+m*(V+u)@V\nThe bullet's velocity (ground)~v_b=V+u", "V~m/s~s;v_b~m/s~s", "$0=M*V+m*v_b\n$v_b=V+u\nV: gun (recoil), v_b: bullet, both vs ground\nu: relative to the gun"},
  {"right|left", "M~launcher~M~~mass that recoils (cart, cannon);m~ball~m~~mass thrown;v~speed~v~~its speed vs ground, m/s;@th~angle~theta~~above horizontal, degrees",
   "!Vertically the ground pushes back; horizontally nothing does: only p_x is conserved.\nHorizontal momentum: 0 = M V + m v cos(theta)~0=M*V+m*v*cos(th)@V", "V~m/s~s", "$0=M*V+m*v*cos(theta)\nfrom rest on a frictionless surface\nonly the horizontal component is conserved"},
  // 46 a spring pushes them apart, 47 v_cm, 48 v_cm after an outside impulse, 49 recoil energy K = p^2/2m
  {"right|left", "m_1~mass~m_1~~first mass;m_2~mass~m_2~~second mass;v_1~velocity~v_1~~first's velocity after, signed",
   "From rest: momentum stays 0~0=m_1*v_1+m_2*v_2@v_2\nThe spring's energy became kinetic energy~U=m_1*v_1^2/2+m_2*v_2^2/2", "v_2~m/s~s;U~J~n", "$0=m_1*v_1+m_2*v_2\n$U=m_1*v_1^2/2+m_2*v_2^2/2\nreleased from rest, no friction"},
  {"right|left", PH_F12, "Center of mass velocity~v_cm=(m_1*v_1+m_2*v_2)/(m_1+m_2)\n!Collisions and explosions inside the system do not change v_cm: only an outside impulse does.", "v_cm~m/s~s", PH_CEXP},
  {"right|left", "M~total~M~~total mass of the system;v~before~v_cm~~center of mass velocity before;J~outside~J_ext~~outside impulse, signed",
   "Outside impulse changes the total momentum: M v_cm' = M v_cm + J~M*w=M*v+J@w", "w~m/s~s", "$M*v_cm'=M*v_cm+J_ext\nonly outside forces change v_cm"},
  {"", "m_1~mass~m_1~~first mass;m_2~mass~m_2~~second mass;p~momentum~p~~the size each gets, kg*m/s",
   "!Pushed apart from rest: equal and opposite momenta (and equal impulses).\nKinetic energy K = p^2/(2m)~K_1=p^2/(2*m_1)\n~K_2=p^2/(2*m_2)\nThe lighter one gets more energy~K_1/K_2=K_1/K_2", "K_1~J~n;K_2~J~n", "$K=p^2/(2*m)\nsame size p: K is larger for the smaller m"},
  // 50 elastic then sticks; 51 max compression; 52 a spring law; 53-54 ballistic pendulum; 55 the dart; 56 spring release then sticks
  {"right|left", "m_1~block 1~m_1~~first block's mass;m_2~block 2~m_2~~second block's mass;m_3~block 3~m_3~~third block's mass;v_1~velocity~v_1~~first block's velocity",
   "Stage 1, elastic (momentum and kinetic energy)~v_1a=(m_1-m_2)*v_1/(m_1+m_2)\n~v_2a=2*m_1*v_1/(m_1+m_2)\nStage 2, block 2 sticks to block 3 (momentum)~m_2*v_2a=(m_2+m_3)*v_23@v_23", "v_2a~m/s~s;v_23~m/s~s",
   "$v_2a=2*m_1*v_1/(m_1+m_2)\n$m_2*v_2a=(m_2+m_3)*v_23\nstage 1 elastic, stage 2 sticks\neach stage's result goes into the next"},
  {"right|left", PH_F12 ";k~spring~k~~spring constant, N/m",
   "At max compression they share one velocity (momentum)~m_1*v_1+m_2*v_2=(m_1+m_2)*v@v\nKinetic energy before~K_i=m_1*v_1^2/2+m_2*v_2^2/2\nKinetic energy at max compression~K_f=(m_1+m_2)*v^2/2\nThe spring stores the difference~U=K_i-K_f\nIdeal spring: U = k x^2/2~U=k*x_max^2/2@x_max", "v~m/s~s;U~J~n;x_max~m~m", PH_CSPR},
  {"", PH_MV "v~speed~v~~speed when it reaches the spring, m/s;$F~spring~F(x)~~spring force at compression x: -50x-10x^3",
   "Kinetic energy at the spring~K=m*v^2/2\nStored energy: U = -integral of F from 0 to x_max~K=-integrate(F,x,0,x_max)@x_max", "x_max~m~m",
   "$U=-integrate(F_spring(x),x,0,x_max)\nF_spring: restoring, so negative for x>0\nall kinetic energy stored at x_max (at rest)"},
  {"", "m~bullet~m~~bullet mass;M~block~M~~block mass;v~speed~v~~bullet speed before;" PH_G,
   "Stage 1, it sticks (momentum)~m*v=(m+M)*V@V\nStage 2, it swings up (energy)~(m+M)*V^2/2=(m+M)*g*h@h", "V~m/s~m;h~m~m", "$m*v=(m+M)*V\n$V^2/2=g*h\nstage 1 the hit: momentum (energy is lost)\nstage 2 the swing: energy"},
  {"", "m~bullet~m~~bullet mass;M~block~M~~block mass;h~rise~h~~height it swings up, m;" PH_G,
   "Stage 2 backward, the swing (energy)~(m+M)*V^2/2=(m+M)*g*h@V\nStage 1 backward, the hit (momentum)~m*v=(m+M)*V@v", "V~m/s~m;v~m/s~m", "$m*v=(m+M)*V\n$V^2/2=g*h\nstage 1 the hit: momentum; stage 2: energy"},
  {"", PH_MV "L~barrel~L~~barrel length, m;h~height~h~~launch height above the floor, m;d~distance~d~~horizontal distance to landing, m;" PH_G,
   "Stage 2 backward, the flight: fall time from h~t_f=sqrt(2*h/g)\nHorizontal speed is constant~v=d/t_f\nStage 1, the barrel: work = kinetic energy~F*L=m*v^2/2@F", "v~m/s~m;F~N~m",
   "$t=sqrt(2*h/g)\n$v=d/t\n$F*L=m*v^2/2\nlaunched horizontally; F: average force"},
  {"right|left", "k~spring~k~~spring constant, N/m;x~stretch~x~~compression, m;m_1~mass~m_1~~mass the spring launches;m_2~mass~m_2~~mass it then sticks to (at rest)",
   "Stage 1, the spring: k x^2/2 = m_1 v_1^2/2~k*x^2/2=m_1*v_1^2/2@v_1\nStage 2, it sticks (momentum)~m_1*v_1=(m_1+m_2)*v@v", "v_1~m/s~m;v~m/s~m", "$k*x^2/2=m_1*v_1^2/2\n$m_1*v_1=(m_1+m_2)*v"},
#endif
#ifdef FLOWCE_PH_UCM // (unit 2: uniform circular motion, after the first unit's rows)
#include "steps_ph_ucm.inc"
#endif
};
