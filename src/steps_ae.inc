// steps_ae.inc - included by steps_ph.inc (FLOWCE_AERO): the Aerospace Engineering edition's additions to the guide's
// engine. Field types: |<dim>name a quantity with a unit (converted to SI, the conversion shown as a step), _name a
// text (kept as typed). Plan builtins: &mt (a moment table: weight and balance, or a composite area's centroid),
// &vor (the VOR instrument for an aircraft's radial and the OBS course), &vorb (the radial from an instrument),
// &vorq (a generated VOR question), &conv (the last quantity in every unit of its kind). Diagrams: draw_diag's codes,
// with X (red thick line), Z (red text), D (small dot) for this edition.

// ---- quantities with units: the unit after the number (50kt, 3000ft, 15C, 29.92inHg); SI if none
struct aeu_t { char d; const char * u, * f; };
static const aeu_t AEU[]={
  {'h',"m","1"},{'h',"km","1000"},{'h',"ft","0.3048"},{'h',"mi","1609.344"},{'h',"nmi","1852"},{'h',"in","0.0254"},
  {'v',"m/s","1"},{'v',"kt","0.514444"},{'v',"kts","0.514444"},{'v',"knots","0.514444"},{'v',"knot","0.514444"},
  {'v',"mph","0.44704"},{'v',"ft/s","0.3048"},{'v',"fps","0.3048"},{'v',"km/h","0.277778"},{'v',"kph","0.277778"},
  {'A',"m^2","1"},{'A',"m2","1"},{'A',"ft^2","0.09290304"},{'A',"ft2","0.09290304"},{'A',"sqft","0.09290304"},{'A',"in^2","0.00064516"},
  {'F',"n","1"},{'F',"kn","1000"},{'F',"lb","4.448222"},{'F',"lbf","4.448222"},{'F',"lbs","4.448222"},
  {'p',"pa","1"},{'p',"kpa","1000"},{'p',"hpa","100"},{'p',"mb","100"},{'p',"mbar","100"},{'p',"atm","101325"},
  {'p',"inhg","3386.39"},{'p',"psf","47.88026"},{'p',"lb/ft^2","47.88026"},{'p',"lb/ft2","47.88026"},{'p',"psi","6894.757"},
  {'t',"k",""},{'t',"c",""},{'t',"f",""},{'t',"r",""},
  {'d',"kg/m^3","1"},{'d',"kg/m3","1"},{'d',"slug/ft^3","515.3788"},{'d',"slug/ft3","515.3788"},{'d',"slugs/ft^3","515.3788"},{'d',"slugs/ft3","515.3788"},
};
static NOINL const char * aesi(char d){
  return d=='h'?"m":d=='v'?"m/s":d=='A'?"m^2":d=='F'?"N":d=='p'?"Pa":d=='t'?"K":"kg/m^3";
}
static char aedim_; static double aesiv_; // (the last quantity read: &conv)
static NOINL gen aeunit(const std::string & s0,char dim,const std::string & name){
  std::string s,l; for (size_t i=0;i<s0.size();++i) if (s0[i]!=' '){ s+=s0[i]; l+=(char)tolower((unsigned char)s0[i]); }
  int best=-1; size_t bl=0;
  for (int i=0;i<(int)(sizeof(AEU)/sizeof(AEU[0]));++i){
    if (AEU[i].d!=dim) continue;
    const size_t n=strlen(AEU[i].u);
    if (l.size()>n && n>bl && !l.compare(l.size()-n,n,AEU[i].u)){
      const char c=l[l.size()-n-1];
      if ((c>='0' && c<='9') || c=='.' || c==')'){ best=i; bl=n; }
    }
  }
  const std::string num=best<0?s:s.substr(0,s.size()-bl),unit=best<0?std::string():s.substr(s.size()-bl,bl);
  const gen v=phmath(num);
  if (is_undef(v) || !c3real(v)) return undef;
  const char * si=aesi(dim);
  gen r;
  if (dim=='t'){
    const char u=best<0?'k':AEU[best].u[0];
    if (u=='k'){ r=v; PT("Temperature in kelvins (K)",txt(c3fs("%s=%d",name.c_str(),&v))); }
    else if (u=='c'){ r=ev(v+gen(273.15)); PT("Celsius to kelvins: add 273.15",txt(c3fs("%s=%w+273.15=%s",name.c_str(),&v,c3g6(c3dbl(r)).c_str()))); }
    else if (u=='f'){ r=ev((v-32)*gen(5)/gen(9)+gen(273.15)); PT("Fahrenheit to kelvins: (F - 32) 5/9 + 273.15",txt(c3fs("%s=(%w-32)*5/9+273.15=%s",name.c_str(),&v,c3g6(c3dbl(r)).c_str()))); }
    else { r=ev(v*gen(5)/gen(9)); PT("Rankine to kelvins: times 5/9",txt(c3fs("%s=%w*5/9=%s",name.c_str(),&v,c3g6(c3dbl(r)).c_str()))); }
  }
  else if (best<0 || !strcmp(AEU[best].f,"1")){
    r=v;
    PT(std::string(best<0?"No unit typed: SI assumed (":"Already in SI (")+si+")",txt(c3fs("%s=%d",name.c_str(),&v)));
  }
  else {
    r=ev(v*gen(AEU[best].f,CTX));
    PT("Convert to SI: 1 "+unit+" = "+AEU[best].f+" "+si,txt(c3fs("%s=%w*%s=%s",name.c_str(),&v,AEU[best].f,c3g6(c3dbl(r)).c_str())));
  }
  aedim_=dim; aesiv_=c3dbl(r);
  return gen(c3g6(c3dbl(r)),CTX);
}
// compact lines (snprintf, not string chains: they doubled the code's size)
static char aeb_[8][24]; static unsigned char aebi_;
static NOINL const char * g6(double d){ char * b=aeb_[aebi_++&7]; const std::string t=c3g6(d); strncpy(b,t.c_str(),23); b[23]=0; return b; }
static NOINL void aePT(const char * t,const char * f,...){ char b[220]; va_list ap; va_start(ap,f); vsnprintf(b,sizeof b,f,ap); va_end(ap); PT(t,txt(b)); }
static NOINL void aePN(const char * f,...){ char b[300]; va_list ap; va_start(ap,f); vsnprintf(b,sizeof b,f,ap); va_end(ap); PN(b); }
static NOINL gen aeg(double d){ return gen(c3g6(d),CTX); }
// &conv: the last quantity in every unit of its kind
static NOINL bool aeconv(){
  if (!aedim_) return false;
  aePN("In SI: %s %s",g6(aesiv_),aesi(aedim_));
  if (aedim_=='t'){ const double K=aesiv_; aePN("Celsius: C = K - 273.15 = %s",g6(K-273.15)); aePN("Fahrenheit: F = (K - 273.15) 9/5 + 32 = %s",g6((K-273.15)*1.8+32)); aePN("Rankine: R = K 9/5 = %s",g6(K*1.8)); return true; }
  const char * last="";
  for (int i=0;i<(int)(sizeof(AEU)/sizeof(AEU[0]));++i){
    if (AEU[i].d!=aedim_ || !strcmp(AEU[i].f,"1") || !strcmp(AEU[i].f,last)) continue;
    last=AEU[i].f;
    aePN("%s: divide by %s = %s",AEU[i].u,AEU[i].f,g6(aesiv_/atof(AEU[i].f)));
  }
  return true;
}
// ---- angles in compass degrees
static NOINL double ae360(double a){ while (a<0) a+=360; while (a>=360) a-=360; return a; }
static NOINL double ae180(double a){ a=ae360(a); return a>180?a-360:a; }
static NOINL std::string aedg3(double a){ char b[8]; snprintf(b,sizeof b,"%03d",(int)floor(ae360(a)+0.5)%360); return b; }
static NOINL double aenum(const char * n,double def){ const int j=phat(txt(n)); if (j<0) return def; const gen & g=(*phV_)[j]; return g.type==_STRNG?def:c3dbl(g); }
static NOINL bool aehas(const char * n){ return phat(txt(n))>=0; }

// the instrument: card turned so the course C is under the top index, the needle (dots, + right), the flag
// (1 TO, -1 FROM, 0 OFF); with the map (R >= 0): the station, the course line, the aircraft on radial R, its
// heading H (< 0: none)
static NOINL void aevorpic(double C,double dots,int flag,double R,double H){
  char b[1500]; int k=snprintf(b,sizeof b,"h74;O32,36,31;O32,36,22");
  const int cx=32,cy=36;
  static const char * const LB[]={"N","3","6","E","12","15","S","21","24","W","30","33"};
  for (int i=0;i<36 && k<1300;++i){
    const double a=(i*10-C)*0.01745329,sn=sin(a),cs=cos(a),r0=i%3?29:27;
    k+=snprintf(b+k,sizeof b-k,";l%d,%d,%d,%d",cx+(int)lround(r0*sn),cy-(int)lround(r0*cs),cx+(int)lround(31*sn),cy-(int)lround(31*cs));
    if (i%3==0){ const int n=strlen(LB[i/3]); k+=snprintf(b+k,sizeof b-k,";T%d,%d,%s",cx+(int)lround(24.5*sn)-n*2+1,cy-(int)lround(24.5*cs)+3,LB[i/3]); }
  }
  k+=snprintf(b+k,sizeof b-k,";X%d,%d,%d,%d",cx,cy-31,cx,cy-27);
  for (int d=-5;d<=5;++d) if (d) k+=snprintf(b+k,sizeof b-k,";D%d,%d",cx+4*d,cy);
  const double cl=dots>5?5:dots<-5?-5:dots;
  const int nx=cx+(int)lround(4*cl);
  k+=snprintf(b+k,sizeof b-k,";L%d,%d,%d,%d",nx,cy-17,nx,cy+17);
  if (flag>0) k+=snprintf(b+k,sizeof b-k,";L%d,%d,%d,%d;L%d,%d,%d,%d;L%d,%d,%d,%d;T%d,%d,TO",cx+10,cy-6,cx+14,cy-12,cx+14,cy-12,cx+18,cy-6,cx+10,cy-6,cx+18,cy-6,cx+9,cy-14);
  else if (flag<0) k+=snprintf(b+k,sizeof b-k,";L%d,%d,%d,%d;L%d,%d,%d,%d;L%d,%d,%d,%d;T%d,%d,FR",cx+10,cy+6,cx+14,cy+12,cx+14,cy+12,cx+18,cy+6,cx+10,cy+6,cx+18,cy+6,cx+10,cy+19);
  else k+=snprintf(b+k,sizeof b-k,";Z%d,%d,OFF",cx+9,cy-8);
  k+=snprintf(b+k,sizeof b-k,";t%d,73,OBS %s",cx-12,aedg3(C).c_str());
  if (R>=0){
    const int mx=112,my=36;
    const double c=C*0.01745329,r=R*0.01745329;
    k+=snprintf(b+k,sizeof b-k,";k%d,%d,%d,%d;c%d,%d,%d,%d",mx-(int)lround(32*sin(c)),my+(int)lround(32*cos(c)),mx,my,mx,my,mx+(int)lround(32*sin(c)),my-(int)lround(32*cos(c)));
    for (int i=0;i<6;++i){ const double a0=i*1.0472,a1=a0+1.0472; k+=snprintf(b+k,sizeof b-k,";L%d,%d,%d,%d",mx+(int)lround(3*cos(a0)),my+(int)lround(3*sin(a0)),mx+(int)lround(3*cos(a1)),my+(int)lround(3*sin(a1))); }
    const int ax=mx+(int)lround(24*sin(r)),ay=my-(int)lround(24*cos(r));
    k+=snprintf(b+k,sizeof b-k,";l%d,%d,%d,%d;d%d,%d;t%d,8,N;l%d,2,%d,6",mx,my,ax,ay,ax,ay,mx-1,141,141);
    k+=snprintf(b+k,sizeof b-k,";t%d,%d,R%s",ax+(ax>mx?3:-16),ay+(ay>my?9:-3),aedg3(R).c_str());
    if (H>=0){ const double h=H*0.01745329; k+=snprintf(b+k,sizeof b-k,";v%d,%d,%d,%d",ax,ay,ax+(int)lround(11*sin(h)),ay-(int)lround(11*cos(h))); }
    k+=snprintf(b+k,sizeof b-k,";t%d,73,course %s (dashed)",mx-26,aedg3(C).c_str());
  }
  PD(b);
}
// what the instrument shows on radial R with the OBS on C: the flag (1 TO, -1 FROM, 0 OFF) and the needle (dots, + right)
static NOINL int aevorcalc(double R,double C,double & dots,double & d){
  d=ae180(R-C);
  const int flag=fabs(fabs(d)-90)<0.5?0:fabs(d)<90?-1:1;
  const double e=flag<0?d:ae180(R-C-180);
  dots=flag<0?-e/2:e/2;
  return flag;
}
static const char * const AEFL[]={"FROM","OFF","TO"};
static NOINL const char * aeneedle(double dots){
  static char b[48];
  if (fabs(dots)<0.05) return "centered";
  snprintf(b,sizeof b,"%s%s dots %s",fabs(dots)>=5?"full scale, ":"",g6(fabs(dots)>5?5:fabs(dots)),dots>0?"RIGHT":"LEFT");
  return b;
}
// &vor: R (radial), C (OBS course), H (heading, optional), dist (NM, optional)
static NOINL bool aevor(){
  const double R=ae360(aenum("R",0)),C=ae360(aenum("C",0)),H=aehas("H")?ae360(aenum("H",0)):-1,D=aenum("dist",10);
  double dots,d;
  const int flag=aevorcalc(R,C,dots,d);
  char r3[8],c3[8],k3[8]; strcpy(r3,aedg3(R).c_str()); strcpy(c3,aedg3(C).c_str()); strcpy(k3,aedg3(C+180).c_str());
  aePT("Compare your radial with the selected course","R-C=%s-%s=%s",r3,c3,g6(d));
  if (flag<0) aePN("|R - C| < 90: flying course %s from here goes AWAY from the station: FROM.",c3);
  else if (flag>0) aePN("|R - C| > 90: you are on the reciprocal side (near radial %s); course %s leads TO the station: TO.",k3,c3);
  else aePN("|R - C| = 90: abeam the station: OFF (no TO or FROM).");
  if (flag){
    const double e=flag<0?d:ae180(R-C-180);
    aePT(flag<0?"Off course: radial minus course":"Off course: radial minus reciprocal","e=%s",g6(e));
    aePN("2 deg per dot, full scale 10 deg. Needle: %s%s",aeneedle(dots),fabs(dots)<0.05?" (on course).":" (the course is that way: fly toward the needle).");
  }
  aevorpic(C,dots,flag,R,H);
  if (H>=0){
    aePN("Heading does not change the indication: the VOR shows only your position (radial).");
    if (fabs(ae180(H-C))>90) aePN("REVERSE SENSING: heading more than 90 deg from the OBS course. Set the OBS near your heading (%s) for normal sensing.",k3);
  }
  if (D<1) aePN("Very close: cone of confusion over the station; the flag flips TO -> FROM at station passage.");
  char t[80]; snprintf(t,sizeof t,"Answer: %s, needle %s",AEFL[flag+1],aeneedle(dots));
  aePT(t,"flag=%s",AEFL[flag+1]);
  return true;
}
// &vorb: C (course on the OBS), _f (to or from), n (dots: + right, - left, 0 centered)
static NOINL bool aevorb(){
  const double C=ae360(aenum("C",0)),n=aenum("n",0);
  const int j=phat(txt("f"));
  const char f=j>=0 && (*phV_)[j].type==_STRNG && !(*phV_)[j]._STRNGptr->empty()?(char)tolower((unsigned char)(*(*phV_)[j]._STRNGptr)[0]):0;
  const int flag=f=='t'?1:f=='f'?-1:2;
  if (flag==2) return c3fail("type to or from",1),false;
  const double nn=n>5?5:n<-5?-5:n,R=flag<0?ae360(C-2*nn):ae360(C+180+2*nn);
  char c3[8],k3[8],r3[8]; strcpy(c3,aedg3(C).c_str()); strcpy(k3,aedg3(C+180).c_str()); strcpy(r3,aedg3(R).c_str());
  if (flag<0) aePN("FROM: you are on the course's side of the station, near radial %s.",c3); else aePN("TO: you are on the far side, near radial %s (the reciprocal).",k3);
  if (flag<0) aePT("Needle n dots (+ right): the course is that way, you are the other way. R = C - 2n","R=%s-2*(%s)=%s",c3,g6(nn),r3);
  else aePT("Needle n dots (+ right): R = C + 180 + 2n","R=%s+2*(%s)=%s",k3,g6(nn),r3);
  if (fabs(n)>=5) aePN("Full scale: 10 deg or more off: radial %s or beyond on that side.",r3);
  aePN("Heading cannot be read from the VOR: any heading here shows the same.");
  aevorpic(C,nn,flag,R,-1);
  char t[64]; snprintf(t,sizeof t,"Answer: radial %s%s",r3,fabs(n)>=5?" or farther":"");
  aePT(t,"R=%s",r3);
  return true;
}
// &vorq: question n: odd, where am I from the instrument; even, what does it show from the map
static NOINL bool aevorq(){
  const int n=(int)aenum("n",1);
  const unsigned s=(unsigned)n*2654435761u;
  const double R=(s>>8)%36*10;
  static const short OFF[]={0,4,-6,10,-180,176,-174,180,90,-8,184,30};
  const double C=ae360(R-OFF[(s>>16)%12]);
  double dots,d; const int flag=aevorcalc(R,C,dots,d);
  char r3[8],c3[8]; strcpy(r3,aedg3(R).c_str()); strcpy(c3,aedg3(C).c_str());
  if (n&1){ aePN("Question %d: which radial are you on? Scroll down for the answer.",n); aevorpic(C,dots,flag,-1,-1); }
  else { aePN("Question %d: on radial %s with the OBS on %s: predict the flag and needle. Scroll down.",n,r3,c3); aevorpic(C,0,0,R,-1); }
  aePN("...think first...");
  char t[80]; snprintf(t,sizeof t,"ANSWER: radial %s; %s, needle %s",r3,AEFL[flag+1],aeneedle(dots));
  aePT(t,"R-C=%s",g6(d));
  aePN("R - C = %s: %s. Off course by %s deg at 2 deg per dot.",g6(d),fabs(d)<90?"within 90, FROM":fabs(d)>90?"over 90, TO":"90, OFF",g6(flag<0?d:ae180(R-C-180)));
  aevorpic(C,dots,flag,R,-1);
  return true;
}
// &mt: a moment table. Weight and balance: lists w (weights), x (arms), names _n, lim (forward, aft limits[, max
// weight]), changes dw (added +, removed -) at arms dx. A composite area: A (areas, holes negative), x, y
static NOINL const vecteur * aelist(const char * n){ const int j=phat(txt(n)); if (j<0) return 0; const gen & g=(*phV_)[j]; return g.type==_VECT?g._VECTptr:0; }
static NOINL void aename(char * o,int i,bool area){
  const int j=phat(txt("n"));
  if (j>=0 && (*phV_)[j].type==_STRNG){
    const std::vector<std::string> p=phsplit(*(*phV_)[j]._STRNGptr);
    if (i<(int)p.size() && !p[i].empty()){ snprintf(o,40,"%s",p[i].c_str()); return; }
  }
  snprintf(o,40,"%s %d",area?"Part":"Item",i+1);
}
static NOINL void aesum(char * o,const vecteur & v,const vecteur * b){ // the terms a_i (or a_i*b_i) joined by +
  int k=0; o[0]=0;
  for (size_t i=0;i<v.size() && k<180;++i){ const double t=c3dbl(v[i])*(b?c3dbl((*b)[i]):1); k+=snprintf(o+k,200-k,i==0?"%s":t<0?"+(%s)":"+%s",g6(t)); }
}
static NOINL bool aemt(){
  const bool area=aehas("A");
  const vecteur * w=aelist(area?"A":"w"),* x=aelist("x"),* y=area?aelist("y"):0;
  if (!w || !x || (area && !y)) return false;
  const int n=(int)w->size();
  if ((int)x->size()!=n || (y && (int)y->size()!=n) || n>12) return c3fail("one arm (x and y) for each weight (area); at most 12",-1),false;
  char nm[40],t[64],sb[200];
  gen Wg=0,Mg=0,Myg=0; // (the sums in giac: a double running sum came out wrong on the calculator, v15.0)
  for (int i=0;i<n;++i){
    const double a=c3dbl((*w)[i]),b=c3dbl((*x)[i]);
    Wg=Wg+(*w)[i]; Mg=Mg+(*w)[i]*(*x)[i]; aename(nm,i,area);
    if (area){ const double c=c3dbl((*y)[i]); Myg=Myg+(*w)[i]*(*y)[i]; snprintf(t,sizeof t,"%s%s: A x and A y",nm,a<0?" (hole: A < 0)":""); aePT(t,"A*x=%s*%s=%s,A*y=%s*%s=%s",g6(a),g6(b),g6(a*b),g6(a),g6(c),g6(a*c)); }
    else { snprintf(t,sizeof t,"%s: moment = weight x arm",nm); aePT(t,"M_%d=%s*%s=%s",i+1,g6(a),g6(b),g6(a*b)); }
  }
  const double W=c3dbl(c3s(Wg)),M=c3dbl(c3s(Mg)),My=area?c3dbl(c3s(Myg)):0;
  aesum(sb,*w,0); aePT(area?"Total area (holes subtract)":"Total weight","%s=%s=%s",area?"A":"W",sb,g6(W));
  aesum(sb,*w,x); aePT(area?"Sum of A x":"Total moment","%s=%s=%s",area?"M_y":"M",sb,g6(M));
  if (fabs(W)<1e-12) return c3fail("the weights (areas) add up to 0",-1),false;
  const double cg=c3dbl(Mg/Wg); // (giac: the calculator build's double division gave 6.8e-16)
  aePT(area?"x-bar = sum(A x)/sum(A)":"CG = total moment / total weight","%s=%s/%s=%s",area?"xbar":"CG",g6(M),g6(W),g6(cg));
  phset(txt(area?"A":"W"),aeg(W)); phset(txt(area?"M_y":"M"),aeg(M)); phset(txt(area?"xbar":"CG"),aeg(cg));
  if (area){
    aesum(sb,*w,y); aePT("Sum of A y","M_x=%s=%s",sb,g6(My));
    const double yb=c3dbl(Myg/Wg);
    aePT("y-bar = sum(A y)/sum(A)","ybar=%s/%s=%s",g6(My),g6(W),g6(yb));
    phset(txt("ybar"),aeg(yb));
    return true;
  }
  double c=cg,wt=W;
  const vecteur * dw=aelist("dw"),* dx=aelist("dx");
  if (dw && dx){
    if (dw->size()!=dx->size()) return c3fail("one arm for each change",-1),false;
    gen W2g=Wg,M2g=Mg;
    for (size_t i=0;i<dw->size();++i){
      const double a=c3dbl((*dw)[i]),b=c3dbl((*dx)[i]);
      aePT(a>=0?"Change: weight added (+)":"Change: weight removed (-)","dM=%s*%s=%s",g6(a),g6(b),g6(a*b));
      W2g=W2g+(*dw)[i]; M2g=M2g+(*dw)[i]*(*dx)[i];
    }
    const double W2=c3dbl(c3s(W2g)),M2=c3dbl(c3s(M2g));
    if (W2<=0) return c3fail("more weight removed than there is",-1),false;
    aePT("Revised totals","W_new=%s,M_new=%s",g6(W2),g6(M2));
    c=c3dbl(M2g/W2g); wt=W2;
    aePT("New CG = new moment / new weight","CG_new=%s/%s=%s",g6(M2),g6(W2),g6(c));
    aePN("The CG moved %s by %s: weight added aft of the CG (or removed ahead of it) moves it aft, and the reverse.",c>cg+1e-9?"AFT":c<cg-1e-9?"FORWARD":"nowhere",g6(fabs(c-cg)));
    phset(txt("W_new"),aeg(W2)); phset(txt("CG_new"),aeg(c));
  }
  const vecteur * lim=aelist("lim");
  if (lim && lim->size()>=2){
    const double f=c3dbl((*lim)[0]),a=c3dbl((*lim)[1]);
    if (c<f) aePN("OUT OF LIMITS: CG %s is FORWARD of the forward limit %s: nose-heavy (hard to flare, higher stall speed). Move weight aft.",g6(c),g6(f));
    else if (c>a) aePN("OUT OF LIMITS: CG %s is AFT of the aft limit %s: tail-heavy, unstable in pitch. Move weight forward.",g6(c),g6(a));
    else aePN("Within limits: %s <= CG %s <= %s.",g6(f),g6(c),g6(a));
    if (lim->size()>=3 && wt>c3dbl((*lim)[2])) aePN("OVERWEIGHT: %s is more than the maximum %s.",g6(wt),g6(c3dbl((*lim)[2])));
  }
  return true;
}
