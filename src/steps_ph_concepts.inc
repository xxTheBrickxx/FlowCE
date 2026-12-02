// steps_ph_concepts.inc - included by steps_ph.inc: the Physics guide's concept cards (focus_menu.cc: Which is bigger?
// Concepts, and the concept rows of a family). Each the short physical argument; '$' lines math, the others text.
static const char * const PHC[]={
  "$F_AonB=-F_BonA\nNewton's 3rd law: while they touch, the forces\nare equal in size and opposite, for the same\ntime: equal and opposite impulses (J_A=-J_B)\n$abs(dv_A)/abs(dv_B)=m_B/m_A\nthe lighter one's velocity changes more",
  "$J=m*(v_f-v_i)\nbounce: v_f reverses, so |dp|=m(v+v'): bigger\nstick (stops): |dp|=m v\nthe bouncing object gets the larger impulse,\nso (same dt) the larger average force",
  "speed |v| has no sign; velocity v does (axis)\n$p_f-p_i\nvector change: a reversal adds both sizes\n$abs(p_f)-abs(p_i)\nchange in size: may be 0 or negative\nread which one the question asks",
  "$F_avg=(p_f-p_i)/dt\nthe same change in momentum over a longer\ncontact time means a smaller average force:\nairbags, bent knees, padding, follow-through\nthe impulse (area under F(t)) is the same",
  "$p_1f+p_2f=p_1i+p_2i\nplace the arrows after tip to tail: their sum\nmust end where the total arrow before ends\n(same x and same y); otherwise impossible.\nTry it: the outcome check in 'at an angle'",
  "$J_ext=0 along x: p_x conserved\nan outside push along one axis (the ground,\na wall, friction along y) changes only that\ncomponent; the other component of the total\nmomentum is the same before and after",
  "$v_cm=(m_1*v_1+m_2*v_2)/(m_1+m_2)\ninside forces come in 3rd-law pairs and\ncancel: the total momentum, so v_cm, stays.\nthe pieces fly apart; the center of mass\nkeeps moving as before (until it lands)",
  "$v_1f=(m_1-m_2)*v_1/(m_1+m_2)\n$v_2f=2*m_1*v_1/(m_1+m_2)\nelastic, target at rest. equal masses: swap\nheavy into light: light leaves near 2v_1\nlight into heavy: bounces back near -v_1",
  "$v=(m_1*v_1+m_2*v_2)/(m_1+m_2)\nthe spring shrinks while the back cart is\nfaster; at max compression they move at the\nsame velocity (not zero if p is not zero).\nU = kinetic energy lost at that moment",
  "$p_before=p_after\nwhen the net outside impulse is 0: no outside\nforce, or forces that cancel, or a hit so\nshort that gravity and friction add little.\nkinetic energy: only in elastic collisions",
};
const char * steps_ph_concept(int i){ return i>=0 && i<(int)(sizeof PHC/sizeof *PHC)?PHC[i]:0; }
