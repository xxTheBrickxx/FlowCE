// steps_cx.inc - included by steps_ph.inc (FLOWCE_C3X): the builtins of the Math unit Calc 3: Extrema & Optimization
// (its rows: steps_cx_rows.inc). A plan line Title~&x<name> runs one; it reads the row's fields by name (f, g, h, P,
// _V, _d...) and writes its steps and the answers' values. Every value is worked out exactly by giac (the calculator
// build's double arithmetic is not trusted: aerospace-2's weight and balance), doubles only compare.
//
// The systems (critical points, Lagrange) go through xrec: this giac solves one or two unknowns only ("Not implemented"
// past that), so the equations are worked down as by hand: a factored equation splits into cases (each factor = 0), an
// unknown that appears linearly with a constant coefficient is solved for and substituted, one with a variable
// coefficient (x times ...) is solved for only after its zero case (the coefficient = 0) is taken on its own; two
// unknowns left go to giac's solve. Each case is a note; the solutions are checked in the original equations.

static NOINL gen xg(const char * n){ const int j=phat(txt(n)); return j<0?gen(undef):(*phV_)[j]; }
static NOINL bool xhas(const char * n){ const int j=phat(txt(n)); return j>=0 && !is_undef((*phV_)[j]) && !((*phV_)[j].type==_STRNG && phtrim(*(*phV_)[j]._STRNGptr).empty()); }
static NOINL std::string xstr(const char * n){ const gen g=xg(n); return g.type==_STRNG?phtrim(*g._STRNGptr):g.type==_VECT?c3p(g):is_undef(g)?std::string():c3p(g); }
static NOINL void xN(const char * f,...){ va_list ap; va_start(ap,f); const std::string s=c3vfs(f,ap); va_end(ap); PN(s); }
static NOINL void xT(const char * t,const char * f,...){ va_list ap; va_start(ap,f); const std::string s=c3vfs(f,ap); va_end(ap); PT(t,txt(s)); }
static NOINL void xC(const char * f,...){ va_list ap; va_start(ap,f); const std::string s=c3vfs(f,ap); va_end(ap); PC(txt(s)); }
static NOINL double xd(const gen & g){ return c3dbl(g); }
static NOINL bool xok(const gen & g){ const gen e=ev(g); return !is_undef(e) && !is_inf(e) && c3real(e); } // a real number
static NOINL gen xnum(const gen & e){ return _numer(c3s(e),CTX); }
static NOINL gen xsqf(const gen & n){ // the product of n's distinct factors (3 x^2: x; constants dropped)
  const gen F=_factors(n,CTX);
  if (F.type!=_VECT) return n;
  gen r=1; bool any=false;
  for (size_t k=0;k+1<F._VECTptr->size();k+=2) if (!c3isnum((*F._VECTptr)[k])){ r=r*(*F._VECTptr)[k]; any=true; }
  return any?c3s(r):n;
}
static NOINL gen xsub(const gen & e,const vecteur & v,const vecteur & a){ return c3s(subst(e,gen(v),gen(a),false,CTX)); }
static NOINL bool xsame(const vecteur & a,const vecteur & b){ if (a.size()!=b.size()) return false; for (size_t i=0;i<a.size();++i) if (!is_zero(c3s(a[i]-b[i]))) return false; return true; }
static const gen & xlam(){ static gen * l=0; if (!l) l=new gen(identificateur("lambda")); return *l; }
static const gen & xmu(){ static gen * m=0; if (!m) m=new gen(identificateur("mu")); return *m; }
// the variables of the problem: x, y, z in order (others after), at most 3
static NOINL vecteur xvars(const gen & e){ vecteur v=c3vars(e); if (v.size()>3) v.resize(3); return v; }
// a point typed (1,2) or [1,2,3] or 1,2: its coordinates
static NOINL vecteur xpt(const gen & g){ vecteur r=c3l(g); for (size_t i=0;i<r.size();++i) r[i]=c3x(r[i]); return r; }
// points typed as text: (0,1),(1,2),(2,2)
static NOINL std::vector<vecteur> xpts(const std::string & s0){
  std::vector<vecteur> r; std::string s=phtrim(s0);
  if (s.size()>1 && s[0]=='[' && s[s.size()-1]==']' && s[1]=='[') s=s.substr(1,s.size()-2);
  const std::vector<std::string> p=phsplit(s);
  for (size_t i=0;i<p.size();++i){
    const std::string & q=p[i];
    if (q.size()<3 || (q[0]!='(' && q[0]!='[')) return std::vector<vecteur>();
    const std::vector<std::string> c=phsplit(q.substr(1,q.size()-2));
    vecteur v;
    for (size_t j=0;j<c.size();++j){ const gen x=phmath(c[j]); if (is_undef(x)) return std::vector<vecteur>(); v.push_back(x); }
    r.push_back(v);
  }
  return r;
}
static NOINL std::string xpp(const vecteur & p){ return c3fs("%t",&p); } // (1, 2) with decimals
static NOINL std::string xpe(const vecteur & p){ std::string s="("; for (size_t i=0;i<p.size();++i){ if (i) s+=","; s+=c3p(p[i]); } return s+")"; }

// ---- the elimination solver
static std::vector<vecteur> * xsol_; // the solutions found (values of xall_)
static vecteur * xall_;              // every unknown, in order
static bool xinc_,xnum_,xfam_;       // a case not finished, decimals (a numerical root), a family (a free unknown)
static int xlog_,xquiet_;
static NOINL void xlog(const std::string & s){ if (!xquiet_ && xlog_++<48) PN(s); }
static NOINL void xlogf(const char * f,...){ if (xquiet_ || xlog_>=48) return; ++xlog_; va_list ap; va_start(ap,f); const std::string s=c3vfs(f,ap); va_end(ap); PN(s); }
static NOINL const char * xsep(const std::string & c,const char * s){ return c.empty()?"":s; } // (after a case's name)
static NOINL std::string xeqs(const vecteur & E){ std::string s; for (size_t i=0;i<E.size() && s.size()<160;++i) s+=c3fs(i?", %p = 0":"%p = 0",&E[i]); return s; }
// one solution: the unknowns left (vars) have values val; the ones solved before (sv, se: unknown, its expression) are
// worked back from them, last first
static std::string xcase_;
static NOINL void xfinish(const vecteur & vars,const vecteur & val,const vecteur & sv,const vecteur & se){
  vecteur N=vars,V=val;
  for (int i=(int)sv.size()-1;i>=0;--i){
    const gen x=xsub(se[i],N,V);
    if (is_undef(x) || is_inf(ev(x))) return;
    N.push_back(sv[i]); V.push_back(x);
  }
  vecteur r;
  EACH(it,*xall_){ const int j=c3find(N,*it); r.push_back(j<0?*it:V[j]); }
  EACH(it,r) if (has_i(ev(*it))) return; // (complex: not a point of the plane or space)
  EACH(it,r) if (it->type==_DOUBLE_) xnum_=true;
  for (size_t i=0;i<xsol_->size();++i) if (xsame((*xsol_)[i],r)) return;
  { std::string w; for (size_t i=0;i<r.size();++i) w+=c3fs(i?", %p = %p":"%p = %p",&(*xall_)[i],&r[i]); xlogf("%s: %s.",xcase_.empty()?"Solution":xcase_.c_str(),w.c_str()); }
  xsol_->push_back(r);
}
static NOINL void xrec(const vecteur & E0,const vecteur & vars,const vecteur & sv,const vecteur & se,int depth,const std::string & cas){
  xcase_=cas;
  vecteur E;
  EACH(it,E0){
    const gen n0=xnum(*it);
    if (is_zero(n0)) continue;
    const gen n=c3isnum(n0)?n0:xsqf(n0);
    if (c3isnum(n)){ xlogf("%s: impossible (%p = 0): no solution here.",cas.c_str(),&n); return; }
    bool dup=false; EACH(jt,E) if (is_zero(c3s(*jt-n)) || is_zero(c3s(*jt+n))) dup=true;
    if (!dup) E.push_back(n);
  }
  if (E.empty()){
    if (!vars.empty()){ xfam_=true; xlogf("%s: %v free: infinitely many solutions (a family).",cas.c_str(),&vars); }
    xfinish(vars,vars,sv,se);
    return;
  }
  if (depth>9){ xinc_=true; xlogf("%s: too many cases; solve by hand: %s",cas.c_str(),xeqs(E).c_str()); return; }
  // a factored equation: each factor = 0
  for (size_t i=0;i<E.size();++i){
    const gen F=_factors(E[i],CTX);
    if (F.type!=_VECT) continue;
    vecteur fs; for (size_t k=0;k+1<F._VECTptr->size();k+=2) if (!c3isnum((*F._VECTptr)[k])) fs.push_back((*F._VECTptr)[k]);
    if (fs.size()<2) continue;
    std::string w; for (size_t k=0;k<fs.size();++k) w+=c3fs(k?" or %p = 0":"%p = 0",&fs[k]);
    xlogf("%s%s%p = 0 factors: %s.",cas.c_str(),xsep(cas,": "),&E[i],w.c_str());
    for (size_t k=0;k<fs.size();++k){ vecteur E2=E; E2[i]=fs[k]; xrec(E2,vars,sv,se,depth+1,c3fs("%s%s%p = 0",cas.c_str(),xsep(cas,", "),&fs[k])); }
    return;
  }
  // an unknown appearing linearly: a constant coefficient first
  for (int pass=0;pass<2;++pass)
    for (size_t i=0;i<E.size();++i)
      EACH(vt,vars){
        const gen a=c3s(derive(E[i],*vt,CTX));
        if (is_zero(a) || !is_zero(c3s(derive(a,*vt,CTX))) || c3find(lidnt(a),*vt)>=0) continue;
        if (pass==0 && !c3isnum(a)) continue;
        const gen b=c3s(subst(E[i],*vt,0,false,CTX)),x=c3s(-b/a),v=*vt;
        vecteur V2; EACH(wt,vars) if (*wt!=v) V2.push_back(*wt);
        vecteur E2; for (size_t k=0;k<E.size();++k) if (k!=i) E2.push_back(xsub(E[k],vecteur(1,v),vecteur(1,x)));
        vecteur sv2=sv,se2=se; sv2.push_back(v); se2.push_back(x);
        if (pass==1){ // (dividing by a: its zero case first)
          xlogf("%s%sfrom %p = 0, %p = %p needs %p != 0: first the case %p = 0.",cas.c_str(),xsep(cas,": "),&E[i],&v,&x,&a,&a);
          vecteur E3=E; E3[i]=b; E3.push_back(xsqf(xnum(a)));
          xrec(E3,vars,sv,se,depth+1,c3fs("%s%s%p = 0",cas.c_str(),xsep(cas,", "),&a));
          xrec(E2,V2,sv2,se2,depth+1,c3fs("%s%s%p != 0",cas.c_str(),xsep(cas,", "),&a));
        }
        else {
          if (cas.empty() && depth<3) xlogf("From %p = 0: %p = %p.",&E[i],&v,&x);
          xrec(E2,V2,sv2,se2,depth+1,cas);
        }
        return;
      }
  // one or two unknowns: giac
  if (vars.size()==1){
    const vecteur s=c3l(_solve(makesequence(E[0],vars[0]),CTX));
    int n=0;
    EACH(it,s){
      if (is_undef(*it) || has_i(ev(*it))) continue;
      bool ok=true; for (size_t k=1;k<E.size();++k) if (!is_zero(c3s(subst(E[k],vars[0],*it,false,CTX)))) ok=false;
      if (!ok) continue;
      if (it->type==_DOUBLE_) xnum_=true;
      xfinish(vars,vecteur(1,*it),sv,se); ++n;
    }
    if (!n) xlogf("%s: no real solution.",cas.empty()?"Then":cas.c_str());
    return;
  }
  if (vars.size()==2 && E.size()>=2){
    const gen u=vars[1],w=vars[0],R=xsqf(xnum(_resultant(makesequence(E[0],E[1],u),CTX)));
    if (!is_zero(R) && !c3isnum(R)){
      xlogf("%s%seliminate %p (combine the two equations): %p = 0.",cas.c_str(),xsep(cas,": "),&u,&R);
      const vecteur rs=c3l(_solve(makesequence(R,w),CTX));
      int n=0;
      EACH(it,rs){
        if (is_undef(*it) || has_i(ev(*it))) continue;
        if (it->type==_DOUBLE_) xnum_=true;
        vecteur E1; EACH(jt,E) E1.push_back(c3s(subst(*jt,w,*it,false,CTX)));
        gen e0=0; EACH(jt,E1) if (!is_zero(*jt)){ e0=*jt; break; }
        const vecteur us=is_zero(e0)?vecteur():c3l(_solve(makesequence(xnum(e0),u),CTX));
        EACH(kt,us){
          if (is_undef(*kt) || has_i(ev(*kt))) continue;
          bool ok=true; EACH(jt,E1) if (fabs(xd(subst(*jt,u,*kt,false,CTX)))>1e-9) ok=false;
          if (!ok) continue;
          xfinish(vars,makevecteur(*it,*kt),sv,se); ++n;
        }
      }
      if (!n) xlogf("%s: no real solution.",cas.empty()?"Then":cas.c_str());
      return;
    }
    vecteur E2(E.begin(),E.begin()+2);
    const gen r=_solve(makesequence(gen(E2),gen(vars)),CTX);
    if (r.type==_VECT && (r._VECTptr->empty() || r._VECTptr->front().type==_VECT)){
      int n=0;
      EACH(it,*r._VECTptr){
        if (it->type!=_VECT || it->_VECTptr->size()!=2) continue;
        bool ok=true; for (size_t k=2;k<E.size();++k) if (!is_zero(c3s(subst(E[k],gen(vars),*it,false,CTX)))) ok=false;
        if (!ok) continue;
        xfinish(vars,*it->_VECTptr,sv,se); ++n;
      }
      if (!n) xlogf("%s: no real solution.",cas.empty()?"Then":cas.c_str());
      return;
    }
  }
  xinc_=true;
  xlogf("%s%snot solved automatically. Solve by hand: %s; then check your points with Check candidates.",cas.c_str(),xsep(cas,": "),xeqs(E).c_str());
}
// E = 0 in the unknowns U: the real solutions, checked in E (the equations as given, denominators kept)
static NOINL std::vector<vecteur> xsolve(const vecteur & E,const vecteur & U,bool quiet=false){
  std::vector<vecteur> s; vecteur all=U;
  xsol_=&s; xall_=&all; xlog_=0; xquiet_=quiet;
  xrec(E,U,vecteur(),vecteur(),0,std::string());
  std::vector<vecteur> r;
  for (size_t i=0;i<s.size();++i){
    bool ok=true;
    bool und=false;
    EACH(it,E){ const gen v=xsub(*it,U,s[i]); if (is_undef(v) || is_inf(ev(v)) || !xok(v)) und=true; else if (fabs(xd(v))>1e-9) ok=false; }
    if (und){ ok=false; if (!quiet) xN("%s: an equation is undefined there (a partial does not exist): not a solution of the system.",xpe(s[i]).c_str()); }
    if (ok || xfam_) r.push_back(s[i]);
  }
  xquiet_=0;
  return r;
}

// ---- reading f: its domain, its partials
static NOINL void xwalk(const gen & e,vecteur & dom,vecteur & kink){ // ln, roots, fractional powers: the domain; abs: a kink
  if (e.type!=_SYMB) return;
  const unary_function_ptr & s=e._SYMBptr->sommet; const gen & a=e._SYMBptr->feuille;
  const bool pw=s==at_pow && a.type==_VECT && a._VECTptr->size()==2 && (*a._VECTptr)[1].type==_FRAC;
  if (s==at_abs || s==at_ln || s==at_sqrt || pw){
    const gen u=pw?(*a._VECTptr)[0]:a;
    vecteur & o=s==at_abs?kink:dom;
    bool dup=false; EACH(it,o) if (*it==u) dup=true;
    if (!dup && !c3isnum(u)) o.push_back(u);
  }
  if (a.type==_VECT){ EACH(it,*a._VECTptr) xwalk(*it,dom,kink); } else xwalk(a,dom,kink);
}
static NOINL void xdomain(const gen & f){
  vecteur dom,kink; xwalk(f,dom,kink);
  const gen d=_denom(c3s(f),CTX);
  if (dom.empty() && kink.empty() && c3isnum(d)){ xN("Domain: every point (f is defined everywhere)."); return; }
  std::string s="Domain:";
  if (!c3isnum(d)) s+=" "+c3p(d)+" != 0;";
  for (size_t i=0;i<dom.size() && i<3;++i) s+=" "+c3p(dom[i])+" >= 0 (> 0 under ln or a denominator);";
  if (dom.empty() && c3isnum(d)) s+=" every point;";
  for (size_t i=0;i<kink.size() && i<3;++i) s+=" |"+c3p(kink[i])+"| is defined everywhere but has a corner where "+c3p(kink[i])+" = 0;";
  PN(s+" a point where f is undefined is never critical.");
}
static NOINL vecteur xgrad(const gen & f,const vecteur & v,bool show){
  vecteur g;
  EACH(it,v){
    const gen d=c3s(derive(f,*it,CTX)); g.push_back(d);
    if (show) xT(it==v.begin()?"The first partials":"",c3fs("f_%n=%p",&*it,&d).c_str());
  }
  return g;
}
static NOINL bool xdef(const gen & e,const vecteur & v,const vecteur & p){ return xok(xsub(e,v,p)); }

// ---- critical points
// &xcrit: f's stationary points (f_x = f_y = 0), by cases; mode 1 adds f's values, 2 classifies them
static NOINL int xd2at(const gen & f,const vecteur & v,const vecteur & p,bool head);
static NOINL bool xcrit(int mode){
  const gen f=xg("f");
  if (is_undef(f)) return false;
  const vecteur v=xvars(f);
  if (v.size()<2) return c3fail("f of x and y (or x, y, z)",-1),false;
  xdomain(f);
  const vecteur G=xgrad(f,v,true);
  PT(v.size()==2?"Stationary points: solve f_x = 0 and f_y = 0":"Stationary points: every first partial = 0",txt(xeqs(G)));
  xinc_=xnum_=xfam_=false;
  const std::vector<vecteur> s=xsolve(G,v);
  std::vector<vecteur> ok;
  for (size_t i=0;i<s.size();++i){
    if (!xdef(f,v,s[i])){ xN("Rejected %s: f is undefined there (outside the domain).",xpp(s[i]).c_str()); continue; }
    bool dd=true; EACH(it,G) if (!xdef(*it,v,s[i])) dd=false;
    if (!dd){ xN("%s: a partial is undefined there: not stationary (see Where derivatives fail).",xpp(s[i]).c_str()); continue; }
    ok.push_back(s[i]);
  }
  if (xfam_) xN("A whole curve of stationary points (a family): every point of it is critical.");
  if (xnum_) xN("Some roots are decimals (a numerical root): exact values were not found; this is not a complete symbolic solution.");
  if (xinc_) xN("Not every case was solved: finish the equations above by hand.");
  std::string list;
  for (size_t i=0;i<ok.size();++i){ if (i) list+=", "; list+=xpe(ok[i]); }
  xT(ok.empty()?"No stationary points (f_x = f_y = 0 has no real solution in the domain)":"Stationary points (coordinates)",ok.empty()?"none":list.c_str());
  for (size_t i=0;i<ok.size() && mode;++i){
    if (mode==1){ const gen z=xsub(f,v,ok[i]); xT("","f%s=%s",xpe(ok[i]).c_str(),c3d(z).c_str()); }
    else xd2at(f,v,ok[i],true);
  }
  xN("Also check where a partial does not exist (Where derivatives fail): those points are critical too.");
  phset(txt("n"),gen((int)ok.size())); phset(txt("points"),txt(list.empty()?"none":list));
  return true;
}
// &xfail: where a first partial does not exist while f is defined (critical points that are not stationary)
static NOINL bool xfail(){
  const gen f=xg("f");
  if (is_undef(f)) return false;
  const vecteur v=xvars(f);
  if (v.size()<2) return c3fail("f of x and y",-1),false;
  xdomain(f);
  const vecteur G=xgrad(f,v,true);
  vecteur C; std::vector<int> src; // the conditions: a partial's denominator = 0 (src: which partial)
  for (size_t i=0;i<G.size();++i){
    gen d=_denom(c3s(G[i]),CTX);
    if (c3isnum(d)) continue;
    const gen F=_factors(d,CTX);
    if (F.type==_VECT) for (size_t k=0;k+1<F._VECTptr->size();k+=2){
      gen u=(*F._VECTptr)[k];
      if (c3isnum(u)) continue;
      if (is(u,at_abs) || is(u,at_sqrt)) u=arg(u); // (|x| = 0, sqrt(u) = 0: u = 0)
      if (is(u,at_pow)) u=arg(u,0);
      bool dup=false; EACH(it,C) if (is_zero(c3s(*it-u))) dup=true;
      if (!dup){ C.push_back(u); src.push_back((int)i); xN("f_%s is undefined where %s = 0 (its denominator).",c3p(v[i]).c_str(),c3p(u).c_str()); }
    }
  }
  if (C.empty()){
    xN("Both partials exist wherever f is defined: no nonsmooth critical points. The critical points are the stationary ones.");
    phset(txt("nonsmooth"),txt("none"));
    return true;
  }
  std::string all;
  for (size_t i=0;i<C.size();++i){
    const gen u=C[i];
    // the curve u = 0: is f defined on it? (solved for a variable that appears linearly)
    gen x=undef,var=undef;
    EACH(vt,v){ const gen a=c3s(derive(u,*vt,CTX)); if (!is_zero(a) && c3isnum(a)){ var=*vt; x=c3s(-subst(u,*vt,0,false,CTX)/a); break; } }
    if (!is_undef(var)){
      const gen fv=c3s(subst(f,var,x,false,CTX));
      if (!xok(subst(fv,gen(v),gen(vecteur(v.size(),gen(1)/3)),false,CTX)) && !xok(subst(fv,gen(v),gen(vecteur(v.size(),gen(2))),false,CTX))){ xN("On %s = 0, f itself is undefined: excluded (not in the domain).",c3p(u).c_str()); continue; }
      xT("f is defined on this line, the partial is not","%n=%p",&var,&x);
      xN("So EVERY point with %s = %s (in the domain) is a critical point: the gradient does not exist there. These are not stationary points.",c3p(var).c_str(),c3p(x).c_str());
    }
    else xN("On %s = 0 the partial is undefined; check f is defined there (in the domain).",c3p(u).c_str());
    // where the other partials vanish on it: the candidates for an extremum
    vecteur E(1,u);
    for (size_t k=0;k<G.size();++k){ bool fails=false; for (size_t j=0;j<C.size();++j) if (src[j]==(int)k && is_zero(c3s(C[j]-u))) fails=true; if (!fails) E.push_back(xnum(G[k])); }
    std::vector<vecteur> s=xsolve(E,v,true);
    if (s.empty()){ vecteur E2(1,u); EACH(vt,v) E2.push_back(c3s(derive(u,*vt,CTX))); s=xsolve(E2,v,true); } // (u = 0 only at its minimum: x^2+y^2)
    std::string pts;
    for (size_t k=0;k<s.size();++k) if (xdef(f,v,s[k])){ if (!pts.empty()) pts+=", "; pts+=xpe(s[k]); }
    if (!pts.empty()){
      xT("Where the other partial is also 0 (or fails)",pts.c_str());
      xN("Only there can f have a local extremum on this set: elsewhere on it the other partial is not 0, so f still changes along it.");
      if (!all.empty()) all+=", "; all+=pts;
    }
  }
  phset(txt("nonsmooth"),txt(all.empty()?"the line(s) above":all));
  return true;
}

// ---- the second partial test
static NOINL int xlowest(const gen & q,const gen & t,gen & c){ // the lowest power of t in q(t) near 0, its coefficient; 0 if none found
  gen d=q; gen fact=1;
  for (int k=1;k<=8;++k){
    d=c3s(derive(d,t,CTX)); fact=fact*k;
    const gen a=c3s(subst(d,t,0,false,CTX));
    if (!xok(a)) return -1;
    if (!is_zero(a)){ c=c3s(a/fact); return k; }
  }
  return 0;
}
// near p: f(p + (h,k)) - f(p) along paths, then an inequality (every term an even power, one sign)
static NOINL int xnear(const gen & f,const vecteur & v,const vecteur & p){
  const gen h(identificateur("h")),k(identificateur("k")),t(identificateur("t"));
  vecteur q; q.push_back(c3s(p[0]+h)); q.push_back(c3s(p[1]+k));
  const gen f0=xsub(f,v,p),D=c3s(expand(xsub(f,v,q)-f0,CTX));
  xT("Compare f with its value there","f(%s+h,%s+k)-f%s=%p",c3p(p[0]).c_str(),c3p(p[1]).c_str(),xpe(p).c_str(),&D);
  static const signed char PATH[5][2]={{1,0},{0,1},{1,1},{1,-1},{1,2}};
  static const char * const PN_[5]={"along x (k = 0)","along y (h = 0)","along y - b = x - a","along y - b = -(x - a)","along k = h^2"};
  int pos=-1,neg=-1,any=0;
  for (int i=0;i<5;++i){
    const gen hh=PATH[i][0]?t:gen(0),kk=i==4?t*t:PATH[i][1]==1?t:PATH[i][1]==-1?-t:gen(0);
    const gen Q=c3s(subst(D,makevecteur(h,k),makevecteur(hh,kk),false,CTX));
    gen c; const int n=xlowest(Q,t,c);
    if (n<0){ xN("Path %s: not smooth at t = 0; compare values by hand.",PN_[i]); continue; }
    if (n==0){ xT(PN_[i],"%p (0 along this path)",&Q); continue; }
    ++any;
    const bool odd=n&1,cp=xd(c)>0;
    xT(PN_[i],"%p",&Q);
    if (odd){ { const gen N(n); xN("Lowest term %s t^%p: odd power, so its sign changes with t: values above AND below f at the point.",c3p(c).c_str(),&N); } pos=neg=i; }
    else { { const gen N(n); xN("Lowest term %s t^%p: even power, sign %s near t = 0.",c3p(c).c_str(),&N,cp?"positive (f above)":"negative (f below)"); } if (cp) pos=i; else neg=i; }
  }
  if (pos>=0 && neg>=0){ xN("Two paths (or one) give values above and below f at the point, as close as we like: a SADDLE point (no local extremum)."); return 3; }
  // an inequality: every term of the difference an even power of h and k, all of one sign
  vecteur terms=is(D,at_plus)?*arg(D)._VECTptr:vecteur(1,D);
  int sg=0; bool even=true;
  EACH(it,terms){
    const gen a=_degree(makesequence(*it,h),CTX),b=_degree(makesequence(*it,k),CTX);
    if (!is_integer(a) || !is_integer(b) || (a.val&1) || (b.val&1)){ even=false; break; }
    const gen c=c3s(*it/(pow(h,a,CTX)*pow(k,b,CTX)));
    if (!c3isnum(c)){ even=false; break; }
    const int s=xd(c)>0?1:-1;
    if (sg && s!=sg){ even=false; break; }
    sg=s;
  }
  if (even && sg){
    xN("Every term is an even power of h and of k with a %s coefficient, so the difference is %s for every (h, k) != (0, 0) near 0: a strict local %s (here an inequality proves it; paths alone cannot).",sg>0?"positive":"negative",sg>0?"> 0":"< 0",sg>0?"MINIMUM":"MAXIMUM");
    return sg>0?1:2;
  }
  if (any) xN("The paths tried all agree, but agreeing paths do NOT prove an extremum (another path could disagree). Show the sign of the difference for all small (h, k) with an identity or inequality.");
  return 0;
}
static NOINL int xd2at(const gen & f,const vecteur & v,const vecteur & p,bool head){ // 1 min, 2 max, 3 saddle, 0 not settled
  const std::string P=xpe(p);
  if (head) xT("At the point","%s",P.c_str());
  const gen fxx=c3s(derive(derive(f,v[0],CTX),v[0],CTX)),fyy=c3s(derive(derive(f,v[1],CTX),v[1],CTX)),fxy=c3s(derive(derive(f,v[0],CTX),v[1],CTX));
  const gen a=xsub(fxx,v,p),b=xsub(fyy,v,p),c=xsub(fxy,v,p);
  if (!xok(a) || !xok(b) || !xok(c)){ xN("A second partial is undefined at %s: f is not smooth there, the test does not apply. Reasoning near the point:",P.c_str()); return xnear(f,v,p); }
  xT("Second partials","f_xx=%p, f_yy=%p, f_xy=%p",&fxx,&fyy,&fxy);
  xC("f_xx=%d, f_yy=%d, f_xy=%d",&a,&b,&c);
  const gen D=c3s(a*b-c*c);
  xT("D = f_xx f_yy - (f_xy)^2","D=(%a)(%a)-(%a)^2=%d",&a,&b,&c,&D);
  const double d=xd(D),ax=xd(a);
  const char * r=d>1e-12?(ax>0?"D > 0 and f_xx > 0: LOCAL MINIMUM":"D > 0 and f_xx < 0: LOCAL MAXIMUM"):d< -1e-12?"D < 0: SADDLE POINT":"D = 0: the test is INCONCLUSIVE";
  const gen z=xsub(f,v,p);
  xT(r,"f%s=%d",P.c_str(),&z);
  if (fabs(d)<=1e-12){ xN("Reasoning without the test, near %s:",P.c_str()); return xnear(f,v,p); }
  return d>0?(ax>0?1:2):3;
}
static const char * const XKIND[4]={"not settled","local min","local max","saddle"};
static std::string xkinds_;
static NOINL void xkind(const vecteur & p,int k){ xkinds_+=c3fs(xkinds_.empty()?"%s %s":", %s %s",xpe(p).c_str(),XKIND[k]); }
// &xd2: the test at a point typed (P), or at every stationary point
static NOINL bool xd2(){
  const gen f=xg("f");
  if (is_undef(f)) return false;
  const vecteur v=xvars(f);
  if (v.size()!=2) return c3fail("f of x and y",-1),false;
  if (xhas("P")){
    const vecteur p=xpt(xg("P"));
    if (p.size()!=2) return c3fail("a point: (a,b)",1),false;
    if (!xdef(f,v,p)) return c3fail("f is undefined at this point",1),false;
    const vecteur G=xgrad(f,v,true);
    const vecteur g=c3gat(G,v,p);
    bool und=false,zero=true; EACH(it,g){ if (!xok(*it)) und=true; else if (!is_zero(*it)) zero=false; }
    xkinds_.clear();
    if (und){ xN("A first partial is undefined at %s: a critical point, but not smooth: the second partial test does not apply. Reasoning near it:",xpe(p).c_str()); xkind(p,xnear(f,v,p)); phset(txt("type"),txt(xkinds_)); return true; }
    xT("At the point: the gradient","grad f=%v",&g);
    if (!zero){ xN("The gradient is not 0: not a critical point, so it is no local max, min or saddle (the test is only for critical points)."); phset(txt("type"),txt("not critical")); return true; }
    xkind(p,xd2at(f,v,p,false));
    phset(txt("type"),txt(xkinds_));
    return true;
  }
  xdomain(f);
  const vecteur G=xgrad(f,v,true);
  PT("Critical points: f_x = 0 and f_y = 0",txt(xeqs(G)));
  xinc_=xnum_=xfam_=false;
  const std::vector<vecteur> s=xsolve(G,v);
  int n=0;
  xkinds_.clear();
  for (size_t i=0;i<s.size();++i) if (xdef(f,v,s[i])){ xkind(s[i],xd2at(f,v,s[i],true)); ++n; }
  phset(txt("type"),txt(n?xkinds_:std::string("none")));
  if (!n) xN("No stationary points: nothing to classify (check Where derivatives fail).");
  if (xinc_) xN("Not every case was solved automatically: finish those equations by hand, then test each point here (type it in P).");
  return true;
}
// &xd0: reasoning at a point (D = 0, or not smooth)
static NOINL bool xd0(){
  const gen f=xg("f");
  if (is_undef(f) || !xhas("P")) return false;
  const vecteur v=xvars(f),p=xpt(xg("P"));
  if (v.size()!=2 || p.size()!=2) return c3fail("f of x, y and a point (a,b)",-1),false;
  const int r=xnear(f,v,p);
  phset(txt("result"),txt(r==1?"local_min":r==2?"local_max":r==3?"saddle":"not_settled"));
  return true;
}

// ---- Lagrange multipliers
// is {g = 0} bounded? its highest-degree part keeps one sign in every direction tried (an ellipse, a sphere)
static NOINL bool xbounded(const gen & g,const vecteur & v){
  const gen d=_total_degree(makesequence(g,gen(v)),CTX);
  if (!is_integer(d) || d.val<2) return false;
  const gen t(identificateur("t"));
  vecteur sc; EACH(it,v) sc.push_back(t*(*it));
  const gen top=c3s(_coeff(makesequence(expand(subst(g,gen(v),gen(sc),false,CTX),CTX),t,d),CTX)); // (the degree-d part)
  int sg=0;
  for (int a=-1;a<=1;++a) for (int b=-1;b<=1;++b) for (int c=-1;c<=(v.size()>2?1:-1);++c){
    if (!a && !b && (v.size()<3 || !c)) continue;
    vecteur pt; pt.push_back(a); pt.push_back(b); if (v.size()>2) pt.push_back(c);
    const double x=xd(xsub(top,v,pt));
    const int s=x>1e-12?1:x< -1e-12?-1:0;
    if (!s || (sg && s!=sg)) return false;
    sg=s;
  }
  return true;
}
static bool xpos_,xexists_; // (positive dimensions: the domain note is the Lagrange core's; an absolute max and min exist)
static NOINL void xren(const char * a,const char * b){ const int j=phat(txt(a)); if (j>=0) (*phN_)[j]=txt(b); } // (an answer renamed)
// the candidates' values: max and min (all of their locations); exists: an absolute max and min exist (bounded)
static NOINL void xcompare(const gen & f,const vecteur & v,const std::vector<vecteur> & c,bool exists,const char * what){
  xexists_=exists;
  if (c.empty()){ xN("No candidates: check the equations by hand (or Check candidates)."); return; }
  double mx=-1e300,mn=1e300; vecteur val;
  for (size_t i=0;i<c.size();++i){ const gen z=xsub(f,v,c[i]); val.push_back(z); const double d=xd(z); if (d>mx) mx=d; if (d<mn) mn=d; }
  std::string M,m;
  for (size_t i=0;i<c.size();++i){
    const double d=xd(val[i]);
    const bool isM=fabs(d-mx)<=1e-9*(1+fabs(mx)),ism=fabs(d-mn)<=1e-9*(1+fabs(mn));
    const std::string ti=std::string(i==0?what:"Candidate")+(isM && ism?"":isM?": largest":ism?": smallest":"");
    xT(ti.c_str(),"f%s=%s",xpe(c[i]).c_str(),c3d(val[i]).c_str());
    if (isM){ if (!M.empty()) M+=", "; M+=xpe(c[i]); }
    if (ism){ if (!m.empty()) m+=", "; m+=xpe(c[i]); }
  }
  size_t iM=0,im=0; for (size_t i=0;i<c.size();++i){ if (fabs(xd(val[i])-mx)<=1e-9*(1+fabs(mx))) iM=i; if (fabs(xd(val[i])-mn)<=1e-9*(1+fabs(mn))) im=i; }
  if (exists){
    xT("Absolute maximum","f=%s at %s",c3d(val[iM]).c_str(),M.c_str());
    xT("Absolute minimum","f=%s at %s",c3d(val[im]).c_str(),m.c_str());
    if (M.find("),")!=std::string::npos || m.find("),")!=std::string::npos) xN("A tie: the extreme value is reached at every point listed.");
  }
  else {
    xT("Largest candidate value","f=%s at %s",c3d(val[iM]).c_str(),M.c_str());
    xT("Smallest candidate value","f=%s at %s",c3d(val[im]).c_str(),m.c_str());
    if (!xpos_) xN("The constraint set is not bounded: these are only candidates. A max or min exists only if the problem guarantees it (a distance to a plane has a minimum, no maximum): argue from the domain, not from the multiplier alone.");
  }
  phset(txt("max"),val[iM]); phset(txt("min"),val[im]); phset(txt("at_max"),txt(M)); phset(txt("at_min"),txt(m));
}
// &xlag: f subject to g = 0 (and h = 0); pos: the unknowns must be positive (a physical box)
static NOINL bool xlagcore(const gen & f,const gen & g0,const gen & h0,bool pos,const char * what){
  const bool two=!is_undef(h0);
  const gen g=c3s(c3F(g0)),h=two?c3s(c3F(h0)):gen(0);
  vecteur v=xvars(two?makevecteur(f,g,h):makevecteur(f,g));
  if (v.size()<2) return c3fail("f and the constraint in x, y (or x, y, z)",-1),false;
  if (is(g0,at_equal)) xT("The constraint as g = 0 (everything on one side)","g=%p=0",&g);
  if (two && is(h0,at_equal)) xT("The second constraint as h = 0","h=%p=0",&h);
  const vecteur F=xgrad(f,v,false),Gg=xgrad(g,v,false),Gh=two?xgrad(h,v,false):vecteur();
  xT("Gradients","grad f=%v, grad g=%v",&F,&Gg);
  if (two) xC("grad h=%v",&Gh);
  vecteur E,U=v;
  const gen L=xlam(),Mu=xmu();
  for (size_t i=0;i<v.size();++i){
    const gen r=two?c3s(L*Gg[i]+Mu*Gh[i]):c3s(L*Gg[i]);
    xT(i?"":two?"grad f = lambda grad g + mu grad h, component by component":"grad f = lambda grad g, component by component","%p=%p",&F[i],&r);
    E.push_back(c3s(F[i]-r));
  }
  xT("and the constraint","%p=0",&g); E.push_back(g);
  if (two){ xC("%p=0",&h); E.push_back(h); }
  U.push_back(L); if (two) U.push_back(Mu);
  xinc_=xnum_=xfam_=false;
  std::vector<vecteur> s=xsolve(E,U);
  std::vector<vecteur> c;
  for (size_t i=0;i<s.size();++i){
    vecteur p(s[i].begin(),s[i].begin()+v.size());
    if (pos){ bool ok=true; EACH(it,p) if (xd(*it)<=0) ok=false; if (!ok){ xN("Rejected %s: the dimensions must be positive.",xpe(p).c_str()); continue; } }
    xT(c.empty()?"Candidates (point, multiplier)":"","%s, lambda=%p%s",xpe(p).c_str(),&s[i][v.size()],two?c3fs(", mu=%p",&s[i][v.size()+1]).c_str():"");
    bool dup=false; for (size_t j=0;j<c.size();++j) if (xsame(c[j],p)) dup=true;
    if (!dup) c.push_back(p);
  }
  // where the multiplier equations say nothing: grad g = 0 on g = 0 (two constraints: the gradients parallel)
  vecteur Es=Gg; Es.push_back(g); if (two) Es.push_back(h);
  bool inc=xinc_,num=xnum_;
  xinc_=false;
  const std::vector<vecteur> sg=xsolve(Es,v,true);
  if (!sg.empty()){
    for (size_t i=0;i<sg.size();++i){
      xN("SINGULAR point %s: grad g = 0 there, so grad f = lambda grad g can fail even at an extremum. Lagrange cannot find or rule it out: it is checked as a candidate.",xpe(sg[i]).c_str());
      bool dup=false; for (size_t j=0;j<c.size();++j) if (xsame(c[j],sg[i])) dup=true;
      if (!dup && (!pos || xd(sg[i][0])>0)) c.push_back(sg[i]);
    }
  }
  else xN(two?"Check: grad g and grad h are independent at the candidates (else check those points on their own).":"Check: grad g != 0 on the constraint, so every extremum is among the multiplier candidates.");
  if (inc) xN("Not every case was solved automatically: solve those equations by hand and add your points with Check candidates.");
  if (num) xN("Some roots are decimals (numerical): not a complete symbolic solution.");
  for (size_t i=0;i<c.size();++i){ // (in the original constraints)
    const gen r1=xsub(g,v,c[i]),r2=two?xsub(h,v,c[i]):gen(0);
    if (fabs(xd(r1))>1e-9 || fabs(xd(r2))>1e-9) xN("Warning: %s does not satisfy the constraint.",xpe(c[i]).c_str());
  }
  const bool b=xbounded(g,v) || (two && xbounded(h,v));
  if (b) xN("The constraint set is closed and bounded and f is continuous: f HAS an absolute max and min on it, and they are among these candidates.");
  xpos_=pos;
  xcompare(f,v,c,b && !pos,what);
  xpos_=false;
  if (pos) xN("Physical dimensions are positive: the domain is open, so the candidate is the optimum only if f gets worse toward the edges (a dimension -> 0 or very large): check that in the problem.");
  return true;
}
static NOINL bool xlag(){
  const gen f=xg("f"),g=xg("g");
  if (is_undef(f) || is_undef(g)) return false;
  const bool pos=(xhas("pos") && !is_zero(xg("pos"))) || (xhas("o") && xstr("o")[0]=='p');
  if (!xlagcore(f,g,xhas("h")?xg("h"):gen(undef),pos,"f at each candidate")) return false;
  if (!xexists_){ // (no absolute max and min guaranteed: the answers say what they are)
    if (c3p(xg("max"))==c3p(xg("min"))){ xren("max","value"); xren("at_max","at"); xren("min","_m"); xren("at_min","_a"); }
    else { xren("max","largest"); xren("at_max","at_largest"); xren("min","smallest"); xren("at_min","at_smallest"); }
  }
  return true;
}
// &xdist: the points of g = 0 closest to (and farthest from) the point P: minimize the squared distance
static NOINL bool xdist(){
  const gen g=xg("g");
  const vecteur P=xpt(xg("P"));
  if (is_undef(g) || P.size()<2 || P.size()>3) return c3fail("a point (a,b) or (a,b,c)",0),false;
  const vecteur v=c3names(P.size()==2?"xy":"xyz");
  gen d2=0; for (size_t i=0;i<P.size();++i) d2=d2+pow(v[i]-P[i],2);
  xT("Minimize the SQUARED distance (no root: same closest point, easier derivatives)","f=%p",&d2);
  if (!xlagcore(d2,g,undef,false,"Squared distance at each candidate")) return false;
  const gen mn=xg("min"),mx=xg("max");
  const gen dn=c3s(sqrt(mn,CTX)),dm=c3s(sqrt(mx,CTX));
  xT("Back to distance: the square root","d_min=sqrt(%p)=%d",&mn,&dn);
  phset(txt("d"),dn); phset(txt("closest"),xg("at_min"));
  if (xbounded(c3F(g),v)){ xC("d_max=sqrt(%p)=%d",&mx,&dm); phset(txt("d_far"),dm); phset(txt("farthest"),xg("at_max")); }
  return true;
}
// &xchk: candidates typed (_c): each checked in the constraint(s) (g, h: optional), f compared
static NOINL bool xchk(){
  const gen f=xg("f");
  const std::vector<vecteur> c0=xpts(xstr("c"));
  if (is_undef(f)) return false;
  if (c0.empty()) return c3fail("points: (1,2),(0,-1)",-1),false;
  const vecteur v=c3names(c0[0].size()==3?"xyz":"xy");
  std::vector<vecteur> c;
  for (size_t i=0;i<c0.size();++i){
    bool ok=xdef(f,v,c0[i]);
    if (xhas("g")){ const gen r=xsub(c3F(xg("g")),v,c0[i]); xT(i?"":"In the constraint g = 0","g%s=%p",xpe(c0[i]).c_str(),&r); if (!is_zero(r)) ok=false; }
    if (xhas("h")){ const gen r=xsub(c3F(xg("h")),v,c0[i]); xC("h%s=%p",xpe(c0[i]).c_str(),&r); if (!is_zero(r)) ok=false; }
    if (ok) c.push_back(c0[i]); else xN("Rejected %s: not on the constraint (or f undefined there).",xpe(c0[i]).c_str());
  }
  xcompare(f,v,c,true,"f at each candidate");
  xN("These are only the points you entered: the answer is complete only if every candidate (interior, boundary, corners, singular points) is in the list.");
  return true;
}

// ---- least squares: &xdata reads the points _d into lists X, Y (Z), O (ones) and n; the rows' plan lines do the rest
static NOINL bool xdata(){
  const std::vector<vecteur> d=xpts(xstr("d"));
  const size_t k=d.empty()?0:d[0].size();
  if (d.size()<2 || k<2 || k>3) return c3fail("points: (0,1),(1,2),(2,2)",0),false;
  vecteur L[3],O;
  for (size_t i=0;i<d.size();++i){
    if (d[i].size()!=k) return c3fail("every point the same size",0),false;
    for (size_t j=0;j<k;++j) L[j].push_back(d[i][j]);
    O.push_back(1);
  }
  static const char * const NM[3]={"X","Y","Z"};
  for (size_t j=0;j<k;++j){ const gen g(L[j]); xT(j?"":"The data as lists","%s=%p",NM[j],&g); phset(txt(NM[j]),g); }
  phset(txt("O"),gen(O)); phset(txt("n"),gen((int)d.size()));
  return true;
}

// ---- absolute extrema on a closed region
// inside a convex polygon V (counterclockwise or not): 1 inside, 0 on the boundary, -1 outside
static NOINL int xinpoly(const std::vector<vecteur> & V,const vecteur & p){
  int sg=0; bool edge=false;
  for (size_t i=0;i<V.size();++i){
    const vecteur & a=V[i],& b=V[(i+1)%V.size()];
    const double c=xd(c3s((b[0]-a[0])*(p[1]-a[1])-(b[1]-a[1])*(p[0]-a[0])));
    if (fabs(c)<1e-12){ edge=true; continue; }
    const int s=c>0?1:-1;
    if (sg && s!=sg) return -1;
    sg=s;
  }
  return edge?0:1;
}
static NOINL void xadd(std::vector<vecteur> & C,std::vector<std::string> & K,const vecteur & p,const char * kind){
  for (size_t i=0;i<C.size();++i) if (xsame(C[i],p)) return;
  C.push_back(p); K.push_back(kind);
}
static NOINL void xinterior(const gen & f,const vecteur & v,int (*in)(const vecteur &),std::vector<vecteur> & C,std::vector<std::string> & K){
  const vecteur G=xgrad(f,v,false);
  xT("1. Interior: critical points, f_x = f_y = 0",xeqs(G).c_str());
  xinc_=xnum_=xfam_=false;
  const std::vector<vecteur> s=xsolve(G,v,true);
  if (s.empty()) xN("No stationary point.");
  for (size_t i=0;i<s.size();++i){
    const int r=in(s[i]);
    xN("%s: %s",xpp(s[i]).c_str(),r>0?"inside the region: a candidate.":r==0?"on the boundary (the boundary steps take it).":"outside the region: rejected.");
    if (r>0) xadd(C,K,s[i],"interior");
  }
  if (xinc_ || xfam_) xN("Interior equations not fully solved: add points by hand with Check candidates.");
}
// one boundary piece x = X(t), y = Y(t), t in [t0, t1]: f(t), f'(t) = 0 inside, the endpoints
static NOINL void xpiece(const gen & f,const vecteur & v,const gen & PX,const gen & PY,const gen & t0,const gen & t1,const char * name,std::vector<vecteur> & C,std::vector<std::string> & K){
  const gen t(identificateur("t"));
  const gen F=c3s(subst(f,gen(v),makevecteur(PX,PY),false,CTX)),d=c3s(derive(F,t,CTX));
  xT(name,"x=%p, y=%p, %p<=t<=%p",&PX,&PY,&t0,&t1);
  xC("f=%p",&F);
  if (is_zero(d)){ xN("f is constant on this piece: every point ties; its endpoints represent it."); }
  else {
    xC("f'(t)=%p=0",&d);
    const vecteur s=c3l(_solve(makesequence(xnum(d),t),CTX));
    bool any=false;
    EACH(it,s){
      if (is_undef(*it) || has_i(ev(*it))) continue;
      const double tv=xd(*it),a=xd(t0),b=xd(t1);
      if (tv>a+1e-12 && tv<b-1e-12){
        const vecteur p=makevecteur(c3s(subst(PX,t,*it,false,CTX)),c3s(subst(PY,t,*it,false,CTX)));
        xN("t = %s is inside the interval: point %s.",c3p(*it).c_str(),xpp(p).c_str());
        xadd(C,K,p,"edge"); any=true;
      }
      else xN("t = %s is outside (%s, %s): not on this piece.",c3p(*it).c_str(),c3p(t0).c_str(),c3p(t1).c_str());
    }
    if (!any) xN("No critical point inside this piece.");
  }
  xadd(C,K,makevecteur(c3s(subst(PX,t,t0,false,CTX)),c3s(subst(PY,t,t0,false,CTX))),"endpoint");
  xadd(C,K,makevecteur(c3s(subst(PX,t,t1,false,CTX)),c3s(subst(PY,t,t1,false,CTX))),"endpoint");
}
static NOINL void xtable(const gen & f,const vecteur & v,const std::vector<vecteur> & C,const std::vector<std::string> & K){
  if (C.empty()) return;
  double mx=-1e300,mn=1e300; vecteur val;
  for (size_t i=0;i<C.size();++i){ const gen z=xsub(f,v,C[i]); val.push_back(z); const double d=xd(z); if (d>mx) mx=d; if (d<mn) mn=d; }
  std::string M,m;
  for (size_t i=0;i<C.size();++i){
    const double d=xd(val[i]);
    const bool isM=fabs(d-mx)<=1e-9*(1+fabs(mx)),ism=fabs(d-mn)<=1e-9*(1+fabs(mn));
    const std::string ti=(i?std::string():std::string("Compare f at every candidate. "))+K[i]+(isM?": MAX":ism?": MIN":"");
    xT(ti.c_str(),"f%s=%s",xpe(C[i]).c_str(),c3d(val[i]).c_str());
    if (isM){ if (!M.empty()) M+=", "; M+=xpe(C[i]); }
    if (ism){ if (!m.empty()) m+=", "; m+=xpe(C[i]); }
  }
  size_t iM=0,im=0; for (size_t i=0;i<C.size();++i){ const double d=xd(val[i]); if (fabs(d-mx)<=1e-9*(1+fabs(mx))) iM=i; if (fabs(d-mn)<=1e-9*(1+fabs(mn))) im=i; }
  xT("Absolute maximum","f=%s at %s",c3d(val[iM]).c_str(),M.c_str());
  xT("Absolute minimum","f=%s at %s",c3d(val[im]).c_str(),m.c_str());
  if (M.find("),")!=std::string::npos || m.find("),")!=std::string::npos) xN("A tie: that value is reached at every point listed; report all of them.");
  phset(txt("max"),val[iM]); phset(txt("min"),val[im]); phset(txt("at_max"),txt(M)); phset(txt("at_min"),txt(m));
}
static const std::vector<vecteur> * xpoly_;
static NOINL int xinpoly_(const vecteur & p){ return xinpoly(*xpoly_,p); }
static NOINL bool xpolycore(const gen & f,const std::vector<vecteur> & V){
  const vecteur v=c3names("xy");
  if (V.size()<3) return c3fail("at least 3 corners: (0,0),(2,0),(0,2)",-1),false;
  xN("f is continuous and the region is closed and bounded: f has an absolute max and min (extreme value theorem), at an interior critical point, on an edge, or at a corner.");
  std::vector<vecteur> C; std::vector<std::string> K;
  xpoly_=&V;
  xinterior(f,v,xinpoly_,C,K);
  const gen t(identificateur("t"));
  for (size_t i=0;i<V.size();++i){
    const vecteur & a=V[i],& b=V[(i+1)%V.size()];
    char nm[64]; snprintf(nm,sizeof nm,"%d. Edge from %s to %s",(int)i+2,xpe(a).c_str(),xpe(b).c_str());
    xpiece(f,v,c3s(a[0]+t*(b[0]-a[0])),c3s(a[1]+t*(b[1]-a[1])),gen(0),gen(1),nm,C,K);
  }
  xN("Corners: each vertex is a candidate (already listed as the edges' endpoints).");
  xtable(f,v,C,K);
  return true;
}
static NOINL bool xpoly(){
  const gen f=xg("f");
  std::vector<vecteur> V=xpts(xstr("V"));
  if (is_undef(f)) return false;
  for (size_t i=0;i<V.size();++i) if (V[i].size()!=2) return c3fail("corners as points (x,y)",1),false;
  return xpolycore(f,V);
}
static NOINL bool xrect(){
  const gen f=xg("f"),a=xg("a"),b=xg("b"),c=xg("c"),d=xg("d");
  if (is_undef(f) || is_undef(a) || is_undef(b) || is_undef(c) || is_undef(d)) return false;
  if (xd(a)>=xd(b) || xd(c)>=xd(d)) return c3fail("a < b and c < d",1),false;
  std::vector<vecteur> V; V.push_back(makevecteur(a,c)); V.push_back(makevecteur(b,c)); V.push_back(makevecteur(b,d)); V.push_back(makevecteur(a,d));
  xT("The rectangle's corners","(%p,%p), (%p,%p), (%p,%p), (%p,%p)",&a,&c,&b,&c,&b,&d,&a,&d);
  return xpolycore(f,V);
}
static vecteur * xdisk_;
static NOINL int xindisk_(const vecteur & p){ const vecteur & d=*xdisk_; const double s=xd(c3s(pow(p[0]-d[0],2)+pow(p[1]-d[1],2)-d[2]*d[2])); return s< -1e-12?1:s<=1e-12?0:-1; }
static NOINL bool xdisk(){
  const gen f=xg("f"),r=xg("r");
  const vecteur c=xpt(xg("C")),v=c3names("xy");
  if (is_undef(f) || c.size()!=2 || !xok(r) || xd(r)<=0) return c3fail("the center (h,k) and a radius r > 0",1),false;
  const gen g=c3s(pow(v[0]-c[0],2)+pow(v[1]-c[1],2)-r*r);
  xN("The disk is closed and bounded, f continuous: f has an absolute max and min. Interior first, then the circle.");
  std::vector<vecteur> C; std::vector<std::string> K;
  vecteur dk=c; dk.push_back(r); xdisk_=&dk;
  xinterior(f,v,xindisk_,C,K);
  xT("2. The boundary circle by Lagrange: grad f = lambda grad g","g=%p=0",&g);
  const vecteur F=xgrad(f,v,false),Gg=xgrad(g,v,false);
  vecteur E; for (int i=0;i<2;++i){ const gen q=c3s(xlam()*Gg[i]); xC("%p=%p",&F[i],&q); E.push_back(c3s(F[i]-q)); }
  E.push_back(g);
  vecteur U=v; U.push_back(xlam());
  xinc_=xnum_=xfam_=false;
  const std::vector<vecteur> s=xsolve(E,U);
  for (size_t i=0;i<s.size();++i) xadd(C,K,vecteur(s[i].begin(),s[i].begin()+2),"circle");
  if (xfam_) xN("f is constant on (part of) the circle: every point there ties.");
  if (xinc_) xN("The circle's equations were not fully solved: parametrize x = h + r cos t, y = k + r sin t and add the points with Check candidates.");
  xtable(f,v,C,K);
  return true;
}
// &xpar: f on one boundary piece x(t), y(t), a <= t <= b (a curve, a segment given by a formula)
static NOINL bool xpar(){
  const gen f=xg("f"),Xt=xg("X"),Yt=xg("Y"),a=xg("a"),b=xg("b");
  if (is_undef(f) || is_undef(Xt) || is_undef(Yt) || is_undef(a) || is_undef(b)) return false;
  std::vector<vecteur> C; std::vector<std::string> K;
  xpiece(f,c3names("xy"),Xt,Yt,a,b,"The boundary piece",C,K);
  xtable(f,c3names("xy"),C,K);
  xN("This is one piece: compare these with the interior and the other pieces (Check candidates) for the region's answer.");
  return true;
}

// ---- optimization in one variable
// &xopt1: the objective V of one variable on (a, b) (open: o = 0) or [a, b] (closed)
static NOINL bool xopt1(){
  const gen V=xg("V"),a=xg("a"),b=xg("b");
  if (is_undef(V) || is_undef(a) || is_undef(b)) return false;
  const vecteur vv=c3vars(V);
  if (vv.size()!=1) return c3fail("the objective must have one variable left",-1),false;
  const gen x=vv[0];
  const bool closed=xhas("closed") && !is_zero(xg("closed"));
  const gen d=c3s(derive(V,x,CTX));
  xT("Differentiate and set to 0","%p'=%p=0",&V,&d);
  const vecteur s=c3l(_solve(makesequence(xnum(d),x),CTX));
  std::vector<vecteur> C; std::vector<std::string> K;
  EACH(it,s){
    if (is_undef(*it) || has_i(ev(*it))) continue;
    const double t=xd(*it);
    if (t>xd(a)+1e-12 && t<xd(b)-1e-12){ xN("%s = %s is in the domain: a candidate.",c3p(x).c_str(),c3d(*it).c_str()); xadd(C,K,vecteur(1,*it),"critical"); }
    else xN("%s = %s is outside the domain: rejected.",c3p(x).c_str(),c3d(*it).c_str());
  }
  double best=-1e300,worst=1e300; gen bx=undef,bv,wx=undef,wv;
  for (size_t i=0;i<C.size();++i){ const gen z=c3s(subst(V,x,C[i][0],false,CTX)); xT(i?"":"The objective there","%n=%s: %s",&x,c3p(C[i][0]).c_str(),c3d(z).c_str()); const double t=xd(z); if (t>best){ best=t; bx=C[i][0]; bv=z; } if (t<worst){ worst=t; wx=C[i][0]; wv=z; } }
  const gen va=c3s(subst(V,x,a,false,CTX)),vb=c3s(subst(V,x,b,false,CTX));
  xT(closed?"Endpoints (included)":"Ends of the domain (not included: limits)","%n=%p: %d; %n=%p: %d",&x,&a,&va,&x,&b,&vb);
  if (closed){ if (xd(va)>best){ best=xd(va); bx=a; bv=va; } if (xd(vb)>best){ best=xd(vb); bx=b; bv=vb; } if (xd(va)<worst){ worst=xd(va); wx=a; wv=va; } if (xd(vb)<worst){ worst=xd(vb); wx=b; wv=vb; } }
  if (is_undef(bx) || is_undef(wx)){ xN("No critical point inside: the optimum is approached at an end, not attained."); return true; }
  if (!closed){
    const bool maxok=best>xd(va)+1e-12 && best>xd(vb)+1e-12,minok=worst<xd(va)-1e-12 && worst<xd(vb)-1e-12;
    if (maxok) xN("The critical value is larger than the values at both ends: it is the absolute MAXIMUM on the open domain.");
    if (minok) xN("The critical value is smaller than the values at both ends: it is the absolute MINIMUM on the open domain.");
    if (!maxok && !minok) xN("Compare with the ends: the ends are not attained (open domain), so the extreme there is a supremum or infimum, not a value of the problem.");
  }
  const bool showM=closed || (best>xd(va)+1e-12 && best>xd(vb)+1e-12),showm=closed || (worst<xd(va)-1e-12 && worst<xd(vb)-1e-12);
  if (showM) xT("Maximum (attained)","%n=%s, value %s",&x,c3d(bx).c_str(),c3d(bv).c_str());
  if (showm) xT("Minimum (attained)","%n=%s, value %s",&x,c3d(wx).c_str(),c3d(wv).c_str());
  if (!showM) bx=bv=txt("none");
  if (!showm) wx=wv=txt("none");
  phset(txt("x_max"),bx); phset(txt("max"),bv); phset(txt("x_min"),wx); phset(txt("min"),wv);
  return true;
}

static NOINL bool cxbuiltin(const char * n0,const std::string &){
  // (a page's data after the name: &xlsq1 (0,1),(1,2) is the field d, &xpoly ... V, &xchk ... c)
  char n[12]; int k=0; while (n0[k] && n0[k]!=' ' && k<11){ n[k]=n0[k]; ++k; } n[k]=0;
  if (n0[k]==' ') phset(txt(n[0]=='l'?"d":n[0]=='p'?"V":"c"),string2gen(std::string(n0+k+1),false));
  if (!strcmp(n,"crit")) return xcrit(0);
  if (!strcmp(n,"critf")) return xcrit(1);
  if (!strcmp(n,"critc")) return xcrit(2);
  if (!strcmp(n,"fail")) return xfail();
  if (!strcmp(n,"d2")) return xd2();
  if (!strcmp(n,"d0")) return xd0();
  if (!strcmp(n,"lag")) return xlag();
  if (!strcmp(n,"dist")) return xdist();
  if (!strcmp(n,"chk")) return xchk();
  if (!strcmp(n,"data")) return xdata();
  if (!strcmp(n,"poly")) return xpoly();
  if (!strcmp(n,"rect")) return xrect();
  if (!strcmp(n,"disk")) return xdisk();
  if (!strcmp(n,"par")) return xpar();
  if (!strcmp(n,"opt1")) return xopt1();
  return false;
}
