// steps_ph.inc - included by steps.cc (FLOWCE_PHYS, HOSTGIAC): the Physics edition's guide (AP Physics C:
// Mechanics). Its first unit: momentum, impulse and collisions. Every problem of the guide is one row of PH[]:
// its axis, its fields (what the form asks for), its plan (the physical laws, in order: each line a step), its
// answers and its formula card. The form (focus_menu.cc) writes phy(k,"field","field",...): the fields as typed,
// in strings (3m, v0, 10,E and (0,0),(2,4) reach the solver untouched), which this file reads, works out with
// giac and writes as steps; the steps' answer goes to the console (steps_ph_answer, answer.cc).
//
// A row's strings:
//  ax  the positive direction: "up|down", "right|left", "2d" (east +x, north +y), "" none
//  fl  fields, ';' between them: name~word~label~default~hint. name: the plan's identifier, after a type:
//      ^ a vector in the plane: (3,-4), 10,E, 20,S, 15,N30E or 12,210 (degrees from east, counterclockwise);
//      # corner points (t,F); @ an angle in degrees; $ a function (of t or x); none: a value or a symbol (3m, v0).
//      default: the value of an empty field ("": needed). word: before the label in the form.
//  pl  steps, '\n' between them: Title~target=expression (computed), Title~lhs=rhs@name (solved for name),
//      Title~=lhs=rhs (shown with the values, nothing computed), Title~&builtin, !text (a note). An empty title
//      goes on with the step above. A third part (Title~shown~computed) is the line shown in place of the plan's.
//  an  answers, ';' between them: name~unit~kind. kind: s signed (its direction from ax), m a size, n no
//      direction, v a vector in the plane (its size and its compass direction)
//  cd  the formula card: '$' lines math, the others text (what the symbols mean, when the formula holds)
#include "steps_c3core.inc"

struct phprob { const char * ax, * fl, * pl, * an, * cd; };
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
static const phprob PH[] = {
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
};
enum { PH_N = sizeof(PH) / sizeof(PH[0]) };
const char * steps_ph_part(int k,int part){ // (focus_menu.cc) row k's string: 0 axis, 1 fields, 4 its card
  if (k<1 || k>PH_N) return 0;
  const phprob & p=PH[k-1];
  return part==0?p.ax:part==1?p.fl:part==2?p.pl:part==3?p.an:p.cd;
}
int steps_ph_count(){ return PH_N; }

// ---- the steps' lines: a titled step (its title as text), a line going on with it, a note
static NOINL void PT(const std::string & title,const gen & m){ S(R_PHT,m,string2gen(title,false)); }
static NOINL void PC(const gen & m){ S(R_PHC,m); }
static NOINL void PN(const std::string & t){ S(R_PHN,0,string2gen(t,false)); }
static NOINL void PL(const std::string & title,const gen & m){ if (title.empty()) PC(m); else PT(title,m); }

// ---- reading the fields
extern "C" bool khicas_implicit_mult(char * line,int maxlen); // (tiinput_glue.cc: the console's pre-pass)
static std::string phfrom(const std::string & s,size_t a){ return a>=s.size()?std::string():s.substr(a,s.size()-a); } // (uSTL: substr(pos) alone is broken)
static std::string phcut(const std::string & s,size_t n){ return n>=s.size()?s:s.substr(0,n); }
static NOINL gen phc(const gen & v,int i){ return (*v._VECTptr)[i]; } // (a vector's component)
static std::string phtrim(const std::string & s){
  size_t a=0,b=s.size(); while (a<b && s[a]==' ') ++a; while (b>a && s[b-1]==' ') --b; return s.substr(a,b-a);
}
static bool phdecimal_;
static NOINL gen phmath(const std::string & s0){ // a value or an expression as the console reads it: 3m, v0, v_0
  std::string s;
  for (size_t i=0;i<s0.size();++i){
    if (s0[i]=='_' && i && isalpha((unsigned char)s0[i-1]) && i+1<s0.size() && isalnum((unsigned char)s0[i+1])) continue; // (v_0: v0, one name)
    if (s0[i]=='.') phdecimal_=true;
    s+=s0[i];
  }
  s=phtrim(s);
  if (s.empty()) return undef;
  char b[256]; if (s.size()>=sizeof b-8) return undef;
  strcpy(b,s.c_str());
  khicas_implicit_mult(b,sizeof b);
  gen g(b,CTX);
  if (is_undef(g) || g.type==_STRNG) return undef;
  return c3x(g);
}
// the top-level commas of s: its parts
static NOINL std::vector<std::string> phsplit(const std::string & s){
  std::vector<std::string> r; int d=0; size_t a=0;
  for (size_t i=0;i<=s.size();++i){
    const char c=i<s.size()?s[i]:',';
    if (c=='(' || c=='[') ++d; else if (c==')' || c==']') --d;
    else if (c==',' && d==0){ r.push_back(phtrim(s.substr(a,i-a))); a=i+1; }
  }
  return r;
}
// a direction: degrees from east, counterclockwise (90: north), or the compass: N, SE, N30E (30 degrees from north
// toward east); its angle in degrees, undef if unread
static NOINL gen phdir(const std::string & s0){
  std::string s; for (size_t i=0;i<s0.size();++i) if (s0[i]!=' ') s+=(char)toupper((unsigned char)s0[i]);
  static const char cp[]="ENWS";
  const char * a=s.empty()?0:strchr(cp,s[0]);
  if (!a || !*a){
    if (s.size()>3 && s.compare(s.size()-3,3,"DEG")==0) s=phcut(s,s.size()-3);
    const gen d=s.empty()?gen(undef):phmath(s);
    return c3real(d)?d:gen(undef);
  }
  const int b1=int(a-cp)*90;
  if (s.size()==1) return b1;
  size_t j=1; while (j<s.size() && (isdigit((unsigned char)s[j]) || s[j]=='.')) ++j;
  const char * c=j==s.size()-1?strchr(cp,s[j]):0;
  if (!c || !*c) return undef;
  int b2=int(c-cp)*90, dl=b2-b1; if (dl>180) dl-=360; if (dl<-180) dl+=360;
  if (dl!=90 && dl!=-90) return undef;
  const gen n=j>1?phmath(s.substr(1,j-1)):gen(45);
  if (is_undef(n)) return undef;
  return c3s(gen(b1)+(dl>0?n:-n));
}
// a vector in the plane: (x,y), size,direction, or a number (along x)
static NOINL gen phvec(const std::string & s0){
  const std::string s=phtrim(s0);
  if (s.empty()) return undef;
  std::vector<std::string> p=phsplit(s);
  if (p.size()==1 && (s[0]=='(' || s[0]=='[') && (s[s.size()-1]==')' || s[s.size()-1]==']')) p=phsplit(s.substr(1,s.size()-2));
  if (p.size()==2 && (s[0]=='(' || s[0]=='[')){
    const gen x=phmath(p[0]),y=phmath(p[1]);
    if (is_undef(x) || is_undef(y)) return undef;
    return gen(makevecteur(x,y));
  }
  if (p.size()==2){
    const gen r=phmath(p[0]),d=phdir(p[1]);
    if (is_undef(r) || is_undef(d)) return undef;
    const gen t=d*cst_pi/180;
    return gen(makevecteur(c3s(r*cos(t,CTX)),c3s(r*sin(t,CTX))));
  }
  if (p.size()==1){ const gen x=phmath(p[0]); return is_undef(x)?gen(undef):gen(makevecteur(x,0)); }
  return undef;
}
static NOINL gen phpoints(const std::string & s){ // (0,0),(2,4),...: [[0,0],[2,4],...]
  std::vector<std::string> p=phsplit(s);
  vecteur r;
  for (size_t i=0;i<p.size();++i){
    const std::string & q=p[i];
    if (q.size()<5 || (q[0]!='(' && q[0]!='[') || (q[q.size()-1]!=')' && q[q.size()-1]!=']')) return undef; // ((0,0); [0,0]: the vectors' pre-pass)
    const std::vector<std::string> xy=phsplit(q.substr(1,q.size()-2));
    if (xy.size()!=2) return undef;
    const gen x=phmath(xy[0]),y=phmath(xy[1]);
    if (is_undef(x) || is_undef(y)) return undef;
    r.push_back(makevecteur(x,y));
  }
  return r.size()<2?gen(undef):gen(r);
}

// ---- values shown
static NOINL bool phvec2(const gen & g){ return g.type==_VECT && g._VECTptr->size()==2 && g._VECTptr->front().type!=_VECT; }
static NOINL std::string phdeg(double d){ // degrees, 2 decimals, trailing zeros dropped
  long q=(long)(d*100+(d<0?-0.5:0.5)); std::string s; if (q<0){ s+='-'; q=-q; }
  char b[24]; snprintf(b,sizeof b,"%ld",q/100); s+=b;
  const int f=int(q%100); if (f){ s+='.'; s+=char('0'+f/10); if (f%10) s+=char('0'+f%10); }
  return s;
}
// a vector's compass direction: "36.87 deg south of east" (its angle from the east or west axis toward north or south)
static NOINL std::string phcompass(const gen & v,std::string & ang){
  const double x=c3dbl(phc(v,0)),y=c3dbl(phc(v,1));
  if (x==0 && y==0){ ang="0"; return "none (zero vector)"; }
  if (y==0){ ang=x>0?"0":"180"; return x>0?"due east":"due west"; }
  if (x==0){ ang=y>0?"90":"270"; return y>0?"due north":"due south"; }
  ang=phdeg(atan(fabs(y)/fabs(x))*57.29577951308232);
  std::string s=ang+" deg "+(y>0?"north":"south")+" of "+(x>0?"east":"west");
  return s;
}
// the sign of a value, its symbols taken positive (m, v, v0): 1, -1 or 0
static NOINL int phsign(const gen & g){
  const vecteur l=lidnt(g); vecteur o(l.size(),1);
  const double d=c3dbl(subst(g,gen(l),gen(o),false,CTX));
  return d>0?1:d<0?-1:0;
}

// ---- the plan worked out
static vecteur * phN_,* phV_; // the names known, their values
static NOINL int phat(const gen & n){ return c3find(*phN_,n); }
static NOINL void phset(const gen & n,const gen & v){ const int j=phat(n); if (j>=0) (*phV_)[j]=v; else { phN_->push_back(n); phV_->push_back(v); } }
static NOINL gen phval(const gen & e){ return c3s(subst(e,gen(*phN_),gen(*phV_),false,CTX)); }
static NOINL gen phput(const gen & e){ return c3put(e,*phN_,*phV_); }
static NOINL bool phhasvec(const gen & e){
  const vecteur l=lidnt(e);
  EACH(it,l){ const int j=phat(*it); if (j>=0 && phvec2((*phV_)[j])) return true; }
  return false;
}
static NOINL std::string phsubname(const std::string & n,const char * c){ return n.find('_')==std::string::npos?n+"_"+c:n+c; }
// a value as a line shows it: exact, its decimal after it
static NOINL std::string phshow(const gen & v){ if (!phvec2(v)) return c3d(v); const gen x=phc(v,0),y=phc(v,1); return c3fs("[%d,%d]",&x,&y); }
// target = e: computed, shown with the values, then its value (a vector: each direction on its own)
// raw: the plan's text of e; custom: a line shown in its place (then no line with the values)
static NOINL bool phcompute(const std::string & title,const std::string & tn,const gen & e,const std::string & raw,bool custom){
  const gen T=txt(tn);
  const bool vec=phhasvec(e),same=raw==tn; // (same: v=v, the vector field itself; p_f-p_i=p_f-p_i: the title on the values' line)
  bool titled=title.empty();
  if (!same){ PL(title,txt(tn+"="+raw)); titled=true; }
  if (vec){
    vecteur r;
    for (int c=0;c<2;++c){
      vecteur V=*phV_;
      for (size_t i=0;i<V.size();++i) if (phvec2(V[i])) V[i]=phc(V[i],c);
      const gen p=c3put(e,*phN_,V),x=c3s(subst(e,gen(*phN_),gen(V),false,CTX));
      if (same) PT(c?"y-direction (north +)":title.empty()?"x-direction (east +)":title+": x-direction (east +)",txt(phsubname(tn,c?"y":"x")+"="+c3d(x)));
      else PT(c?"y-direction (north +)":"x-direction (east +)",txt(phsubname(tn,c?"y":"x")+"="+c3p(p)));
      if (same){ r.push_back(x); continue; }
      PC(txt(phsubname(tn,c?"y":"x")+"="+c3d(x)));
      r.push_back(x);
    }
    const gen v(r);
    phset(T,v);
    return true;
  }
  gen v;
  if (is(e,at_integrate) && arg(e).type==_VECT && arg(e)._VECTptr->size()==4){ // the antiderivative, then F(b)-F(a)
    const gen f=subst(arg(e,0),gen(*phN_),gen(*phV_),false,CTX),x=arg(e,1),a=phval(arg(e,2)),b=phval(arg(e,3));
    const gen F=c3s(symbolic(at_integrate,makesequence(f,x)));
    PL(titled?std::string():title,txt(tn+"="+c3p(phput(e))));
    titled=true;
    PC(txt(tn+"=("+c3p(c3put(F,vecteur(1,x),vecteur(1,b)))+")-("+c3p(c3put(F,vecteur(1,x),vecteur(1,a)))+")"));
    v=c3s(subst(F,x,b,false,CTX)-subst(F,x,a,false,CTX));
  }
  else {
    const gen p=phput(e);
    if (!custom && c3p(p)!=c3p(e)){ PL(titled?std::string():title,txt(tn+"="+c3p(p))); titled=true; }
    v=phval(e);
  }
  if (is_undef(v)) return false;
  PL(titled?std::string():title,txt(tn+"="+phshow(v)));
  phset(T,v);
  return true;
}
// lhs = rhs solved for name: the equation with the values in, then name's value (a positive one if there are two)
static NOINL bool phsolve(const std::string & title,const gen & L,const gen & R,const gen & n){
  PL(title,txt(c3p(L)+"="+c3p(R)));
  PC(txt(c3p(phput(L))+"="+c3p(phput(R))));
  const gen E=c3s(subst(L-R,gen(*phN_),gen(*phV_),false,CTX));
  const vecteur s=c3l(_solve(makesequence(symbolic(at_equal,makesequence(E,0)),n),CTX));
  vecteur ok;
  EACH(it,s) if (!is_undef(*it) && !has_i(ev(*it))) ok.push_back(c3s(*it));
  if (ok.empty()){ c3fail("no real solution: check the signs and values",-1); return false; }
  gen v=ok[0];
  if (ok.size()>1){
    EACH(it,ok) if (phsign(*it)>0){ v=*it; break; }
    PN("Two roots: the positive one is the physical one.");
  }
  PC(txt(c3p(n)+"="+phshow(v)));
  phset(n,v);
  return true;
}
// &graph: the corner points' trapezoids, each signed, their sum (into J, or A)
static NOINL bool phgraph(){
  const int j=phat(txt("P"));
  if (j<0) return false;
  const vecteur & P=*(*phV_)[j]._VECTptr;
  std::string s,parts; gen tot=0;
  PT("Area under F(t): one trapezoid per piece",txt("A_k=(F_k+F_(k+1))/2*(t_(k+1)-t_k)"));
  for (size_t i=0;i+1<P.size();++i){
    const gen t1=phc(P[i],0),f1=phc(P[i],1),t2=phc(P[i+1],0),f2=phc(P[i+1],1);
    const gen a=c3s((f1+f2)/2*(t2-t1));
    const bool cross=phsign(f1)*phsign(f2)<0;
    PC(txt(c3fs("A_%s=(%w+%w)/2*(%w-%w)=%d",std::string(1,char('1'+i)).c_str(),&f1,&f2,&t2,&t1,&a)));
    if (cross) PN("This piece crosses the axis: its part above counts +, below -; the trapezoid gives the net.");
    if (i) parts+="+"; parts+=c3fs("%w",&a);
    tot=tot+a;
  }
  tot=c3s(tot);
  PT("Add the signed areas",txt("A="+parts));
  PC(txt("A="+c3d(tot)));
  phset(txt("A"),tot);
  return true;
}
// &possible: the momenta after against the momentum before
static NOINL bool phpossible(){
  const int jp=phat(txt("p")),jq=phat(txt("q"));
  if (jp<0 || jq<0) return false;
  const gen p=(*phV_)[jp],q=(*phV_)[jq];
  const bool x=is_zero(c3s(phc(p,0)-phc(q,0))),y=is_zero(c3s(phc(p,1)-phc(q,1)));
  PT("Compare with the momentum before",txt("p="+phshow(p)));
  if (x && y) PN("POSSIBLE: the momenta after add up to the momentum before, in x and in y.");
  else PN(std::string("NOT POSSIBLE: ")+(x?"":"x ")+(!x && !y?"and ":"")+(y?"":"y ")+"does not match. Momentum must be the same before and after.");
  phset(txt("possible"),txt(x && y?"yes":"no"));
  return true;
}
// &extaxis: an outside impulse along x or y: the other component is still conserved
static NOINL bool phext(){
  const int ja=phat(txt("a")),jp=phat(txt("p"));
  if (ja<0 || jp<0) return false;
  const gen a=(*phV_)[ja],p=(*phV_)[jp];
  const int ax=a==txt("x")?0:a==txt("y")?1:-1;
  if (ax<0){ c3fail("the axis: x or y",4); return false; }
  const gen keep=phc(p,1-ax);
  PT(ax?"Outside impulse along y: p_y changes, p_x does not":"Outside impulse along x: p_x changes, p_y does not",txt(c3fs(ax?"p_x,after=%d":"p_y,after=%d",&keep)));
  PN(ax?"Only the x-component of the total momentum is conserved.":"Only the y-component of the total momentum is conserved.");
  phset(txt(ax?"p_x":"p_y"),keep);
  return true;
}

// ---- a problem: its fields read, its plan run, its answers
static gen * phcin_,* phcout_; // (the call the form last checked, its answer: the console's run of it takes them)
static const char * phcmsg_;
static bool phchecking_;
static NOINL gen phrun(int k,const vecteur & a){
  c3m_=0; c3bad_=-1; c3dec_=false; phdecimal_=false;
  const phprob & P=PH[k-1];
  vecteur N,V; phN_=&N; phV_=&V;
  // the axis, the fields
  if (!strcmp(P.ax,"up|down")) PN("Axis: up is +, down is -.");
  else if (!strcmp(P.ax,"right|left")) PN("Axis: right (or the first object's direction) is +.");
  else if (!strcmp(P.ax,"2d")) PN("Axes: x east (+), y north (+).");
  std::vector<std::string> fl;
  { const char * f=P.fl; for (;;){ const char * e=strchr(f,';'); fl.push_back(e?std::string(f,e):std::string(f)); if (!e) break; f=e+1; } }
  for (size_t i=0;i<fl.size();++i){
    const std::string & d=fl[i];
    const size_t t1=d.find('~'),t2=d.find('~',t1+1),t3=d.find('~',t2+1),t4=d.find('~',t3+1);
    std::string name=d.substr(0,t1),def=d.substr(t3+1,t4-t3-1);
    const char ty=strchr("^#@$",name[0])?name[0]:0;
    if (ty) name=phfrom(name,1);
    std::string s=i+1<a.size() && a[i+1].type==_STRNG?phtrim(*a[i+1]._STRNGptr):std::string();
    if (s.empty()) s=def;
    if (s.empty()) return c3fail("fill this in first",i);
    gen v=ty=='^'?phvec(s):ty=='#'?phpoints(s):phmath(s);
    if (is_undef(v)) return c3fail(ty=='^'?"a vector: (3,-4), 10,E, 20,S or 15,N30E":ty=='#'?"points: (0,0),(2,4),(4,0)":"can't read this value",i);
    if (ty=='@'){ const gen r=c3s(v*cst_pi/180); PT("Degrees to radians",txt(c3fs("%s=%p*pi/180=%p",name.c_str(),&v,&r))); v=r; }
    if (ty=='#'){ // (the times in order)
      const vecteur & q=*v._VECTptr;
      for (size_t j=0;j+1<q.size();++j) if (phsign(c3s(q[j+1][0]-q[j][0]))<=0) return c3fail("the times must increase from point to point",i);
    }
    N.push_back(txt(name)); V.push_back(v);
  }
  c3dec_=phdecimal_;
  // the plan
  for (const char * l=P.pl;*l;){
    const char * e=strchr(l,'\n');
    const std::string line=e?std::string(l,e):std::string(l);
    l=e?e+1:l+strlen(l);
    if (line[0]=='!'){ PN(phfrom(line,1)); continue; }
    const size_t t=line.find('~');
    const std::string title=line.substr(0,t);
    std::string ex=phfrom(line,t+1),shown;
    const size_t t2=ex.find('~');
    if (t2!=std::string::npos){ shown=ex.substr(0,t2); ex=phfrom(ex,t2+1); }
    bool ok=true;
    if (ex=="&graph") ok=phgraph();
    else if (ex=="&possible") ok=phpossible();
    else if (ex=="&extaxis") ok=phext();
    else if (ex[0]=='='){ // shown with the values, nothing computed
      const gen q(phfrom(ex,1),CTX);
      PL(title,txt(phfrom(ex,1)));
      if (is(q,at_equal)) PC(txt(c3p(phput(arg(q,0)))+"="+c3p(phput(arg(q,1)))));
    }
    else {
      const size_t at=ex.rfind('@');
      if (at!=std::string::npos){
        const gen q(ex.substr(0,at),CTX);
        if (!is(q,at_equal)) return c3fail("plan",-1);
        ok=phsolve(title,arg(q,0),arg(q,1),txt(phfrom(ex,at+1)));
      }
      else {
        const size_t eq=ex.find('=');
        const gen e(phfrom(ex,eq+1),CTX);
        ok=phcompute(title,ex.substr(0,eq),e,shown.empty()?phfrom(ex,eq+1):shown,!shown.empty());
      }
    }
    if (!ok) return c3m_?undef:c3fail("no answer for these values",-1);
  }
  // the answers
  const char * ax=P.ax; const char * bar=strchr(ax,'|');
  const std::string pos=bar?std::string(ax,bar):std::string(),neg=bar?std::string(bar+1):std::string();
  std::string out;
  for (const char * an=P.an;*an;){
    const char * e=strchr(an,';');
    const std::string d=e?std::string(an,e):std::string(an);
    an=e?e+1:an+strlen(an);
    const size_t t1=d.find('~'),t2=d.find('~',t1+1);
    const std::string n=d.substr(0,t1),u=d.substr(t1+1,t2-t1-1);
    const char kind=d[t2+1];
    const int j=phat(txt(n));
    if (j<0) continue;
    const gen v=V[j];
    if (n=="possible"){ PT("Answer: "+n+": "+c3p(v),txt(n+"="+c3p(v))); if (!out.empty()) out+=","; out+=n+"="+c3p(v); continue; }
    const bool num=phvec2(v)?c3real(phc(v,0)) && c3real(phc(v,1)):c3real(v);
    std::string a,head="Answer: ";
    if (kind=='v' && phvec2(v)){
      const gen vx0=phc(v,0),vy0=phc(v,1);
      const gen m=c3s(sqrt(phc(v,0)*phc(v,0)+phc(v,1)*phc(v,1),CTX));
      std::string ang; const std::string cps=num?phcompass(v,ang):std::string();
      PT("Its size: the Pythagorean theorem",txt(c3fs("abs(%s)=sqrt((%e)^2+(%e)^2)",n.c_str(),&vx0,&vy0)));
      PC(txt(c3fs("abs(%s)=%d",n.c_str(),&m)));
      if (num && !cps.empty() && cps[0]!='d' && cps[0]!='n'){
        const gen q=c3s(abs(phc(v,1),CTX)/abs(phc(v,0),CTX));
        PT("Its direction: the angle from the east-west axis",txt(c3fs("theta=atan(%e)=",&q)+ang+"^o"));
      }
      head+=c3fs("%s = %d",n.c_str(),&m)+(u.empty()?"":" "+u)+(num?", "+cps:"");
      a=c3fs("abs(%s)=%d",n.c_str(),&m)+(u.empty() || !num?"":"*("+u+")")+(num && !ang.empty()?",theta="+ang+"^o":"");
    }
    else {
      head+=n+" = "+phshow(v)+(u.empty() || !num?"":" "+u);
      if (kind=='s' && bar){
        const int sg=phsign(v);
        head+=sg>0?", "+pos:sg<0?", "+neg:"";
        if (sg && !num) head+=" (for positive symbols)";
        if (sg<0 && pos=="up") head+=": still moving down";
      }
      if (kind=='m') head+=" (a size: no direction)";
      a=n+"="+phshow(v)+(u.empty() || !num?"":"*("+u+")");
    }
    for (size_t i=head.find('*');i!=std::string::npos;i=head.find('*',i)) head.replace(i,1,"\xc2\xb7"); // (kg*m/s: kg·m/s)
    PT(head,txt(a));
    if (!out.empty()) out+=",";
    out+=a;
  }
  if (out.empty()) return txt("done");
  return txt(out);
}
// a Physics call: phy(k,"field",...): its row k (1..PH_N), its arguments in a; 0 if g is none
static NOINL int phcall(const gen & g,vecteur & a){
#ifdef PHDEBUG
  fprintf(stderr,"phcall %d %d %s\n",is(g,at_of),arg(g).type,g.print(CTX).c_str());
#endif
  if (!is(g,at_of) || arg(g).type!=_VECT || arg(g)._VECTptr->size()!=2 || !named(arg(g,0),"phy")) return 0;
  const gen & x=arg(g,1);
  a=x.type==_VECT && x.subtype==_SEQ__VECT?*x._VECTptr:vecteur(1,x);
  if (a.empty() || a[0].type!=_INT_ || a[0].val<1 || a[0].val>PH_N) return 0;
  return a[0].val;
}
static NOINL bool ph_steps(const gen & input){
  vecteur a;
  const int k=phcall(input,a);
  if (!k) return false;
  if (is_undef(phrun(k,a))) PN(c3m_?c3m_:"no answer");
  return true;
}
bool steps_ph_answer(gen & g,const char ** msg,GIAC_CONTEXT){
  *msg=0;
  if (!phchecking_ && phcin_ && !is_undef(*phcin_) && *phcin_==g){ // (the form's check just worked it out)
    g=*phcout_; *msg=phcmsg_; *phcin_=undef;
    return true;
  }
  vecteur a;
  ctx_=contextptr;
  const int k=phcall(g,a);
  if (!k) return false;
  std::vector<step_t> tmp;
  std::vector<step_t> * o=out_;
  gen x(identificateur("x")),* ov=var_;
  out_=&tmp; var_=&x; depth_=0;
  const gen r=phrun(k,a);
  out_=o; var_=ov;
  if (is_undef(r)){ *msg=c3m_?c3m_:"no answer"; return true; }
  g=r;
  return true;
}
// (focus_menu.cc) a form's call worked out before it is run: -1 if it has an answer, else the field its error is about
int steps_ph_check(const char * call,const char ** msg,GIAC_CONTEXT){
  gen g(call,contextptr);
  if (!phcin_){ phcin_=new gen; phcout_=new gen; }
  *phcin_=g;
  *msg=0;
  phchecking_=true;
  const bool r=steps_ph_answer(g,msg,contextptr);
  phchecking_=false;
  *phcout_=g; phcmsg_=*msg;
  if (!r){ *phcin_=undef; return -1; }
  if (!*msg) return -1;
  *phcin_=undef;
  return c3bad_>=0?c3bad_:99;
}
extern giac::context * contextptr; // (main.cc; the host build: tools/hostgiac/driver.cc)
int steps_ph_check_ui(const char * call,const char ** msg){ return steps_ph_check(call,msg,contextptr); }
// the problem's header on the steps page: its governing equation (the plan's first line), or its formula
static NOINL gen ph_problem(const gen & input){
  vecteur a;
  const int k=phcall(input,a);
  if (!k) return 0;
  { const char * c=PH[k-1].cd; if (*c=='$'){ const char * e=strchr(c,'\n'); return txt(e?std::string(c+1,e):std::string(c+1)); } }
  for (const char * l=PH[k-1].pl;*l;){
    const char * e=strchr(l,'\n');
    std::string line=e?std::string(l,e):std::string(l);
    l=e?e+1:l+strlen(l);
    if (line[0]=='!' || line.find('&')!=std::string::npos) continue;
    line=phfrom(line,line.find('~')+1);
    if (line.find('~')!=std::string::npos) line=phfrom(line,line.find('~')+1);
    if (line[0]=='=') line=phfrom(line,1);
    const size_t at=line.rfind('@'); if (at!=std::string::npos) line=phcut(line,at);
    return txt(line);
  }
  const char * c=PH[k-1].cd;
  if (*c=='$'){ const char * e=strchr(c,'\n'); return txt(e?std::string(c+1,e):std::string(c+1)); }
  return 0;
}
#include "steps_ph_concepts.inc" // (the concept cards)
