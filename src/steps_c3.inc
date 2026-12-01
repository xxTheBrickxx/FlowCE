// steps_c3.inc - included by steps.cc (FLOWCE_CALC3, HOSTGIAC): the personal edition's Calc 3 unit
// (Multivariable Calculus Honors, chapter 12, sets 32-38). Each tool is a call the Calc 3 menu's
// forms write (focus_menu.cc): its answer (steps_c3_answer, answer.cc) and its steps (c3_steps,
// steps_of) come from the same code here, which the host build's tests run (tests/calc3).
//   impl3(eq,dep,pt)            implicit differentiation: y', z_x z_y, w_x w_y w_z
//   chain3(w,[x=..,y=..],params,at)   the multivariable chain rule, one or two parameters
//   dirv(f,P,u) dirq(f,P,Q) dirr(f,P,theta) dirdg(f,P,degrees)    directional derivatives
//   grad3(f,P)                  gradient, steepest ascent/descent, no-change directions
//   lin3(f,P,Q) quad3(f,P,Q)    differential and linear estimate; second partials, quadratic Taylor
//   tplane(f,P) tplanei(eq,P)   tangent planes, explicit z = f(x,y) and implicit F(x,y,z) = c
//   err3(f,P,E)                 worst-case absolute, relative and percent error
//   rates3(rel,values,rates,find)   related rates: differentiate, then put the values in
// giac computes every value; the lines are text the steps page draws as math, written through one
// formatter (c3fs: a std::string + chain costs a lot of flash on the eZ80).
#include <stdarg.h>

static const char * c3m_; // why a problem has no answer (shown in its place)
static bool c3dec_;       // the problem was typed with decimals (3.01): its values as decimals
static NOINL std::string c3p(const gen & g){ // giac's print without blanks
  const std::string s=pr(g); std::string t;
  for (size_t i=0;i<s.size();++i) if (s[i]!=' ') t+=s[i];
  return t;
}
// exp(a)^n as exp(n a) (giac's normal form keeps exp(t)^2), the terms grouped by their exponential:
// (t^4+4t^3)exp(t)+6exp(2t), as the worksheet writes it
static NOINL gen c3ex(const gen & g){
  if (g.type==_VECT){ vecteur v; EACH(it,*g._VECTptr) v.push_back(c3ex(*it)); return gen(v,g.subtype); }
  if (g.type!=_SYMB) return g;
  const gen a=c3ex(arg(g));
  if (g.is_symb_of_sommet(at_pow) && a.type==_VECT && a._VECTptr->size()==2 && (*a._VECTptr)[0].is_symb_of_sommet(at_exp) && is_integer((*a._VECTptr)[1]))
    return symbolic(at_exp,ratnormal(arg((*a._VECTptr)[0])*(*a._VECTptr)[1],CTX));
  return symbolic(g._SYMBptr->sommet,a);
}
static NOINL gen c3grp(const gen & g){
  vecteur t,E,C;
  flat(at_plus,g,t);
  EACH(it,t){
    gen e=1,c=*it;
    if (is(*it,at_exp)){ e=*it; c=1; }
    else if (is(*it,at_prod) && arg(*it).type==_VECT){
      c=1;
      EACH(jt,*arg(*it)._VECTptr){ if (is_one(e) && is(*jt,at_exp)) e=*jt; else c=c*(*jt); }
    }
    size_t j=0; while (j<E.size() && E[j]!=e) ++j;
    if (j==E.size()){ E.push_back(e); C.push_back(c); } else C[j]=C[j]+c;
  }
  if (E.size()==t.size() && E.size()<2) return g;
  vecteur s;
  for (size_t j=0;j<E.size();++j){ const gen c=ratnormal(C[j],CTX); if (!is_zero(c)) s.push_back(is_one(E[j])?c:is_one(c)?E[j]:symbolic(at_prod,gen(makevecteur(c,E[j]),_SEQ__VECT))); }
  return s.empty()?gen(0):s.size()==1?s[0]:symbolic(at_plus,gen(s,_SEQ__VECT));
}
static NOINL gen c3s(const gen & g){ // simplified: the shorter of ratnormal and simplify
  const gen a=ev(g),b=ratnormal(a,CTX);
  if (!has_op(a,*at_exp) && !has_op(a,*at_ln) && !has_op(a,*at_sin) && !has_op(a,*at_cos) && !has_op(a,*at_pow) && !has_op(a,*at_sqrt)) return b;
  const gen c=simplify(a,CTX),r=taille(c,400)<taille(b,400)?c:b;
  return has_op(r,*at_exp)?c3grp(c3ex(r)):r;
}
// the names of g, x y z w first (a point's order), then the others in alphabetical order
static NOINL int c3rank(const gen & v){ const char * s=v._IDNTptr->id_name; const char * o=strchr("xyzw",s[0]); return o && !s[1]?int(o-"xyzw"):9; }
static NOINL vecteur c3vars(const gen & g){
  const vecteur l=lidnt(g); vecteur v;
  EACH(it,l){
    if (it->type!=_IDNT || *it==cst_pi || !strcmp(it->_IDNTptr->id_name,"e") || !strcmp(it->_IDNTptr->id_name,"i")) continue;
    size_t j=0;
    while (j<v.size() && (c3rank(v[j])<c3rank(*it) || (c3rank(v[j])==c3rank(*it) && strcmp(v[j]._IDNTptr->id_name,it->_IDNTptr->id_name)<0))) ++j;
    v.insert(v.begin()+j,*it);
  }
  return v;
}
static NOINL bool c3isnum(const gen & g){ return c3vars(g).empty(); }
static NOINL bool c3real(const gen & g){ return !is_undef(g) && c3isnum(g) && !has_i(g); }
static NOINL double c3dbl(const gen & g){ const gen d=evalf_double(g,1,CTX); return d.type==_DOUBLE_?(double)d._DOUBLE_val:0; }
// a value as the worksheet writes it: typed with decimals, a terminating decimal as a decimal (-1/500:
// -0.002); else exact, with its decimal value after it (approx) when it is not a whole number
static NOINL std::string c3d(const gen & g0,bool approx=true){
  const gen g=ev(g0);
  if (g.type==_FRAC && c3dec_){
    gen p=1;
    for (int k=1;k<=9;++k){
      p=p*10;
      const gen q=ev(g*p);
      if (is_integer(q)){
        std::string s=c3p(q),r;
        const bool ng=s[0]=='-';
        if (ng) s.erase(s.begin());
        while ((int)s.size()<=k) s.insert(s.begin(),'0');
        if (ng) r+='-';
        r.append(s.begin(),s.end()-k); r+='.'; r.append(s.end()-k,s.end());
        return r;
      }
    }
  }
  std::string s=c3p(g);
  if (approx && c3isnum(g) && !is_integer(g) && g.type!=_DOUBLE_ && !is_undef(g)){
    if (isalpha((unsigned char)s[s.size()-1])){ s.insert(s.begin(),'('); s+=')'; } // ((15*pi): a name before the sign would take it in)
    char b[24]; snprintf(b,sizeof b,"\xe2\x89\x88%.6g",c3dbl(g)); s+=b;
  }
  return s;
}
static NOINL bool c3wrap(const std::string & s){ return !s.empty() && (s[0]=='-' || strpbrk(s.c_str(),"+/*.")); }
// a line: %p a gen printed, %d a gen's value (c3d), %e without its decimal value, %a an answer (decimals if
// typed so), %q a value in parentheses if negative, %w a gen in parentheses if a sum, a fraction or negative,
// %n a name, %v a vecteur [..], %t a point (..), %l sqrt(a^2+b^2+...) of a vecteur, %s a C string
static NOINL std::string c3vfs(const char * f,va_list ap){
  std::string s;
  for (;*f;++f){
    if (*f!='%'){ s+=*f; continue; }
    const char c=*++f;
    if (c=='%'){ s+='%'; continue; }
    if (c=='s'){ s+=va_arg(ap,const char *); continue; }
    if (c=='v' || c=='t' || c=='l'){
      const vecteur & a=*va_arg(ap,const vecteur *);
      s+=c=='v'?"[":c=='t'?"(":"sqrt(";
      for (size_t i=0;i<a.size();++i){
        if (i) s+=c=='l'?'+':',';
        const std::string t=c=='t'?c3d(a[i]):c3p(a[i]);
        if (c=='l' && c3wrap(t)){ s+='('; s+=t; s+=')'; } else s+=t;
        if (c=='l') s+="^2";
      }
      s+=c=='v'?']':')';
      continue;
    }
    const gen & g=*va_arg(ap,const gen *);
    std::string t=c=='p'?c3p(g):c=='n'?std::string(g._IDNTptr->id_name):c=='a'?(c3dec_?c3d(g,false):c3p(g)):c3d(g,c=='d');
    if ((c=='q' && t[0]=='-') || (c=='w' && c3wrap(t))){ s+='('; s+=t; s+=')'; } else s+=t;
  }
  return s;
}
static NOINL std::string c3fs(const char * f,...){ va_list ap; va_start(ap,f); std::string s=c3vfs(f,ap); va_end(ap); return s; }
static NOINL void CL(int r,const char * f,...){ va_list ap; va_start(ap,f); const std::string s=c3vfs(f,ap); va_end(ap); S(r,txt(s),0); }
static NOINL gen c3T(const char * f,...){ va_list ap; va_start(ap,f); const std::string s=c3vfs(f,ap); va_end(ap); return txt(s); }

// e with the values in, as typed: a negative, a fraction or a decimal in parentheses
static NOINL gen c3put(const gen & e,const vecteur & v,const vecteur & a){
  vecteur t;
  EACH(it,a) t.push_back(c3T("%w",&*it));
  return txt(c3p(subst(e,gen(v),gen(t),true,CTX)));
}
static NOINL gen c3at(const gen & e,const vecteur & v,const vecteur & a){ return c3s(subst(e,gen(v),gen(a),false,CTX)); }
static NOINL gen c3F(const gen & eq){ return is(eq,at_equal)?arg(eq,0)-arg(eq,1):eq; } // F = 0
static NOINL gen c3x(const gen & g){ return exact(g,CTX); } // (3.01 typed: 301/100, exact)
static NOINL vecteur c3l(const gen & g){ // a field: its list ([..], a sequence, one value; 0 empty)
  if (g.type==_VECT) return *g._VECTptr;
  if (is_zero(g)) return vecteur(0);
  return vecteur(1,g);
}
static NOINL bool c3given(const vecteur & a,int i){ return (int)a.size()>i && !is_zero(a[i]); }
static NOINL int c3find(const vecteur & v,const gen & n){ int j=0; while (j<(int)v.size() && v[j]!=n) ++j; return j==(int)v.size()?-1:j; }
// a point in v's order: (1,2), or x=1,y=2 in any order; empty if it does not fit
static NOINL vecteur c3pt(const gen & p,const vecteur & v){
  const vecteur l=c3l(p); vecteur r(v.size(),undef);
  if (l.size()!=v.size()) return vecteur(0);
  for (size_t i=0;i<l.size();++i){
    int j=i;
    gen x=l[i];
    if (is(x,at_equal)){ j=c3find(v,arg(x,0)); if (j<0) return vecteur(0); x=arg(x,1); }
    r[j]=c3x(x);
  }
  EACH(it,r) if (!c3real(ev(*it))) return vecteur(0);
  return r;
}
static NOINL gen c3f(const gen & g){ const gen r=c3s(g); if (has_op(r,*at_exp)) return r; const gen f=factor(r,false,CTX); return taille(f,400)<taille(r,400)?f:r; }
static NOINL vecteur c3grad(const gen & f,const vecteur & v){ vecteur g; EACH(it,v) g.push_back(c3f(derive(f,*it,CTX))); return g; }
static NOINL vecteur c3gat(const vecteur & g,const vecteur & v,const vecteur & P){ vecteur r; EACH(it,g) r.push_back(c3at(*it,v,P)); return r; }
static NOINL bool c3zero(const vecteur & a){ EACH(it,a) if (!is_zero(ev(*it))) return false; return true; }
static NOINL gen c3dot(const vecteur & a,const vecteur & b){ gen s=0; for (size_t i=0;i<a.size();++i) s=s+a[i]*b[i]; return c3s(s); }
// a sum of terms, each from a format with element i of a and b: "(6)(-3/5)+(8)(-4/5)"
static NOINL std::string c3sum(const char * f,const vecteur & a,const vecteur & b,const char * sep="+"){
  std::string s; for (size_t i=0;i<a.size();++i){ if (i) s+=sep; s+=c3fs(f,&a[i],&b[i]); } return s;
}
static NOINL gen c3len(const vecteur & a){ gen s=0; EACH(it,a) s=s+(*it)*(*it); return c3s(sqrt(s,CTX)); }
static NOINL vecteur c3div(const vecteur & a,const gen & d){ vecteur r; EACH(it,a) r.push_back(c3s(*it/d)); return r; }
static NOINL vecteur c3sub(const vecteur & a,const vecteur & b){ vecteur r; for (size_t i=0;i<a.size();++i) r.push_back(c3s(a[i]-b[i])); return r; }
static NOINL vecteur c3names(const char * s){ vecteur v; for (;*s;++s) v.push_back(txt(std::string(1,*s))); return v; }
// the variables of a function of a point: x,y or x,y,z by the point's size (its own names if they are others)
static NOINL vecteur c3fv(const gen & f,const gen & P){
  const vecteur v=c3vars(f); const size_t n=c3l(P).size();
  if ((n==2 || n==3) && v.size()<=n && (v.empty() || c3rank(v.back())<(int)n)) return c3names(n==2?"xy":"xyz");
  return v;
}
static NOINL vecteur c3pre(const char * p,const vecteur & v){ vecteur r; EACH(it,v) r.push_back(c3T("%s_%n",p,&*it)); return r; } // F_x, F_y...

// ---- the tools; each returns its answer (undef: c3m_ says why)
static NOINL gen c3impl(const vecteur & a){
  const gen F=c3F(a[0]);
  const vecteur v=c3vars(F);
  gen d=c3given(a,1)?a[1]:gen(0);
  if (d.type!=_IDNT){ // (left empty: w, z or y, whichever names the last of 4, 3, 2 variables)
    const char * pref="wzy";
    for (int k=0;k<3 && d.type!=_IDNT;++k) EACH(it,v) if (it->_IDNTptr->id_name[0]==pref[k] && !it->_IDNTptr->id_name[1] && v.size()==size_t(4-k)) d=*it;
    if (d.type!=_IDNT && v.size()==2) d=v[1];
  }
  const int jd=c3find(v,d);
  vecteur ind; EACH(it,v) if (*it!=d) ind.push_back(*it);
  if (jd<0 || ind.empty() || ind.size()>3){ c3m_="name the dependent variable: it must be in the equation"; return undef; }
  if (is(a[0],at_equal)) CL(R_C3ONE,"F=%p",&F);
  const vecteur g=c3grad(F,v),Fn=c3pre("F",v);
  vecteur lab=ind.size()==1?vecteur(1,c3T("%n'",&d)):c3pre(c3p(d).c_str(),ind);
  for (size_t i=0;i<ind.size();++i) CL(i?R_C3L:R_C3IFORM,"%p=-(%p)/(%p)",&lab[i],&Fn[c3find(v,ind[i])],&Fn[jd]);
  for (size_t i=0;i<v.size();++i) CL(i?R_C3L:R_C3PART,"%p=%p",&Fn[i],&g[i]);
  vecteur sym;
  for (size_t i=0;i<ind.size();++i){
    const gen & gj=g[c3find(v,ind[i])];
    sym.push_back(c3s(-gj/g[jd]));
    const gen dn=ratnormal(_denom(sym.back(),CTX),CTX);
    const bool same=is_zero(ratnormal(dn-g[jd],CTX)) || is_zero(ratnormal(dn+g[jd],CTX)); // (only re-signed: not shown again)
    CL(i?R_C3L:R_C3PUT,same?"%p=-(%p)/(%p)":"%p=-(%p)/(%p)=%p",&lab[i],&gj,&g[jd],&sym.back());
  }
  std::string ans;
  if (c3given(a,2)){
    const vecteur P=c3pt(a[2],v);
    if (P.empty()){ c3m_="the point: one value per variable, in the order x,y,z,w (or x=..,y=..)"; return undef; }
    const gen f0=c3at(F,v,P),pF=c3put(F,v,P),pd=c3put(g[jd],v,P);
    CL(is_zero(f0)?R_C3ON:R_C3OFF,"%p=%d",&pF,&f0);
    if (!is_zero(f0)){ c3m_="the point is not on it: the equation fails there"; return undef; }
    if (is_zero(c3at(g[jd],v,P))){ CL(R_C3DEN0,"%p%t=%p=0",&Fn[jd],&P,&pd); c3m_="the denominator is 0 at the point: no derivative there"; return undef; }
    for (size_t i=0;i<ind.size();++i){
      const gen & gj=g[c3find(v,ind[i])];
      const gen r=c3at(-gj/g[jd],v,P),pj=c3put(gj,v,P);
      CL(i?R_C3L:R_C3AT,"%p=-(%p)/(%p)=%d",&lab[i],&pj,&pd,&r);
      sym[i]=r;
    }
  }
  return txt(c3sum("%p=%a",lab,sym,","));
}

static NOINL gen c3chain(const vecteur & a){
  if (a.size()<2) return undef;
  const gen w=a[0];
  const vecteur sb=c3l(a[1]);
  vecteur iv,ix;
  EACH(it,sb){ if (!is(*it,at_equal) || arg(*it,0).type!=_IDNT){ c3m_="the intermediate variables as x=..., y=..."; return undef; } iv.push_back(arg(*it,0)); ix.push_back(arg(*it,1)); }
  vecteur pv=c3given(a,2)?c3l(a[2]):vecteur(0);
  if (pv.empty()){ const vecteur r=c3vars(gen(ix)); EACH(it,r) if (c3find(iv,*it)<0) pv.push_back(*it); }
  EACH(it,pv) if (it->type!=_IDNT){ c3m_="the parameters: t, or s,t"; return undef; }
  if (pv.empty() || pv.size()>2 || iv.size()<2 || iv.size()>3){ c3m_="two or three intermediate variables, one or two parameters"; return undef; }
  const bool one=pv.size()==1;
  CL(R_C3GIVEN,"w=%p,%s",&w,c3sum("%p=%p",iv,ix,",").c_str());
  const vecteur wg=c3grad(w,iv),wn=c3pre("w",iv);
  vecteur at;
  if (c3given(a,3)){ at=c3pt(a[3],pv); if (at.empty()){ c3m_="the parameter values: t=2, or s=1,t=0"; return undef; } }
  std::string ans;
  for (size_t k=0;k<pv.size();++k){
    const gen & p=pv[k];
    const gen W=one?c3T("dw/d%n",&p):c3T("w_%n",&p);
    vecteur dn,dv,ws;
    EACH(it,iv){
      dn.push_back(one?c3T("d%n/d%n",&*it,&p):c3T("%n_%n",&*it,&p));
      dv.push_back(c3s(derive(ix[it-iv.begin()],p,CTX)));
    }
    EACH(it,wg) ws.push_back(subst(*it,gen(iv),gen(ix),false,CTX));
    CL(R_C3CHF,"%p=%s",&W,c3sum("%p*%p",wn,dn).c_str());
    if (!k) for (size_t i=0;i<iv.size();++i) CL(i?R_C3L:R_C3PART,"%p=%p",&wn[i],&wg[i]);
    for (size_t i=0;i<iv.size();++i) CL(i?R_C3L:R_C3DX,"%p=%p",&dn[i],&dv[i]);
    CL(R_C3TERMS,"%p=%s",&W,c3sum("(%p)(%p)",wg,dv).c_str());
    CL(R_C3SUBX,"%p=%s",&W,c3sum("(%p)(%p)",ws,dv).c_str());
    const gen r=c3s(c3dot(ws,dv));
    CL(R_C3SIMP,"%p=%p",&W,&r);
    if (k) ans+=",";
    if (at.empty()){ ans+=c3fs("%p=%a",&W,&r); continue; }
    const gen rv=c3at(r,pv,at),pr=c3put(r,pv,at);
    CL(R_C3AT,"%p=%p=%d",&W,&pr,&rv);
    ans+=c3fs("%p=%a",&W,&rv);
  }
  if (!at.empty()){ ans+=','; ans+=c3sum("%p=%e",pv,at,","); }
  return txt(ans);
}

// the gradient of f at P, with its steps; empty if P does not fit
static NOINL vecteur c3gradP(const gen & f,const gen & Pg,vecteur & v,vecteur & P){
  v=c3fv(f,Pg); P=c3pt(Pg,v);
  if (P.empty() || v.size()<2 || v.size()>3){ c3m_="the point: (a,b) or (a,b,c), one value per variable"; return vecteur(0); }
  const vecteur gs=c3grad(f,v),g=c3gat(gs,v,P);
  vecteur put; EACH(it,gs) put.push_back(c3put(*it,v,P));
  CL(R_C3GRAD,"grad(f)=%v",&gs);
  CL(R_C3GAT,"grad(f)%t=%v=%v",&P,&put,&g);
  return g;
}
static NOINL gen c3dir(int kind,const vecteur & a){ // 0 a vector, 1 toward Q, 2 an angle in radians, 3 in degrees
  if (a.size()<3) return undef;
  vecteur v,P;
  const vecteur g=c3gradP(a[0],a[1],v,P);
  if (g.empty()) return undef;
  vecteur d;
  if (kind==0){ d=c3l(c3x(a[2])); if (d.size()!=v.size()){ c3m_="the direction: a vector with one component per variable"; return undef; } CL(R_C3VEC,"v=%v",&d); }
  else if (kind==1){
    const vecteur Q=c3pt(a[2],v);
    if (Q.empty()){ c3m_="Q: a point with one value per variable"; return undef; }
    d=c3sub(Q,P);
    CL(R_C3PQ,"v=Q-P=[%s]=%v",c3sum("%e-%q",Q,P,",").c_str(),&d);
    if (c3zero(d)){ CL(R_C3SAME,"Q=P"); c3m_="Q is P: no direction"; return undef; }
  }
  else {
    if (v.size()!=2){ c3m_="an angle gives a direction in the plane: f(x,y)"; return undef; }
    gen t=c3x(a[2]);
    if (kind==3){ const gen r=c3s(t*cst_pi/180); CL(R_C3DEG,"\xce\xb8=%pdeg=%p*pi/180=%p",&t,&t,&r); t=r; }
    d.push_back(c3s(cos(t,CTX))); d.push_back(c3s(sin(t,CTX)));
    CL(R_C3ANG,"u=[cos(\xce\xb8),sin(\xce\xb8)]=[cos(%p),sin(%p)]=%v",&t,&t,&d);
  }
  if (c3zero(d)){ c3m_="the zero vector has no direction"; CL(R_C3VZ,"v=%v",&d); return undef; }
  vecteur u=d;
  if (kind<2){
    const gen L=c3len(d);
    CL(R_C3UNIT,"abs(v)=%l=%p",&d,&L);
    u=c3div(d,L);
    CL(R_C3L,"u=v/abs(v)=%v",&u);
  }
  const gen r=c3dot(g,u);
  CL(R_C3DOT,"D_u(f)=%s=%d",c3sum("(%p)(%p)",g,u).c_str(),&r);
  return c3T("D_u(f)=%a",&r);
}

static NOINL gen c3gradient(const vecteur & a){
  if (a.size()<2) return undef;
  vecteur v,P;
  const vecteur g=c3gradP(a[0],a[1],v,P);
  if (g.empty()) return undef;
  const gen L=c3len(g),mL=-L;
  CL(R_C3MAG,"abs(grad(f))=%l=%d",&g,&L);
  if (is_zero(L)){
    CL(R_C3CRIT,"D_u(f)=grad(f)\xc2\xb7u=0");
    c3m_="grad f = 0: the maximum rate is 0, no unique steepest direction"; return undef;
  }
  const vecteur u=c3div(g,L),mu=c3div(g,mL);
  CL(R_C3UP,"u=%v,D_u(f)=%p",&u,&L);
  CL(R_C3DOWN,"-u=%v,D_u(f)=%p",&mu,&mL);
  if (v.size()==2){ vecteur n; n.push_back(c3s(-u[1])); n.push_back(u[0]); CL(R_C3NOCH,"\xc2\xb1%v",&n); }
  else { // two unit vectors across grad f: grad f x e (e the axis farthest from it), then grad f x that
    int k=0; for (int i=1;i<3;++i) if (is_strictly_greater(abs(g[k],CTX),abs(g[i],CTX),CTX)) k=i;
    vecteur c[3]; c[0]=vecteur(3,0); c[0][k]=1;
    for (int j=1;j<3;++j) for (int i=0;i<3;++i) c[j].push_back(c3s(g[(i+1)%3]*c[j-1][(i+2)%3]-g[(i+2)%3]*c[j-1][(i+1)%3]));
    c[1]=c3div(c[1],c3len(c[1])); c[2]=c3div(c[2],c3len(c[2]));
    CL(R_C3NOCH3,"u\xc2\xb7%v=0,%v,%v",&g,&c[1],&c[2]);
  }
  return c3T("abs(grad(f))=%a,u=%v",&L,&u);
}

// f's value at P, and its partials there (with their steps)
static NOINL gen c3base(const gen & f,const vecteur & v,const vecteur & P,vecteur & gP){
  const gen f0=c3at(f,v,P),pf=c3put(f,v,P);
  CL(R_C3F0,"f%t=%p=%d",&P,&pf,&f0);
  const vecteur gs=c3grad(f,v),fn=c3pre("f",v);
  gP=c3gat(gs,v,P);
  for (size_t i=0;i<v.size();++i) CL(i?R_C3L:R_C3PART,"%p=%p,%p%t=%d",&fn[i],&gs[i],&fn[i],&P,&gP[i]);
  return f0;
}
static NOINL bool c3PQ(const vecteur & a,vecteur & v,vecteur & P,vecteur & Q,bool needQ){
  if (a.size()<2) return false;
  v=c3fv(a[0],a[1]); P=c3pt(a[1],v);
  if (P.empty()){ c3m_="the base point: one value per variable"; return false; }
  if (c3given(a,2)) Q=c3pt(a[2],v);
  if (needQ && Q.empty()){ c3m_="the nearby point: one value per variable"; return false; }
  return true;
}
static NOINL gen c3lin(const vecteur & a){
  vecteur v,P,Q,gP;
  if (!c3PQ(a,v,P,Q,true)) return undef;
  const vecteur dx=c3sub(Q,P),dn=c3pre("d",v);
  for (size_t i=0;i<v.size();++i) CL(i?R_C3L:R_C3INC,"d%n=%e-%q=%e",&v[i],&Q[i],&P[i],&dx[i]);
  const gen f0=c3base(a[0],v,P,gP);
  const gen df=c3dot(gP,dx),L=c3s(f0+df);
  CL(R_C3DF,"df=%s",c3sum("%p*%p",c3pre("f",v),dn).c_str());
  CL(R_C3L,"df=%s=%d",c3sum("(%d)(%d)",gP,dx).c_str(),&df);
  CL(R_C3LIN,"f%t\xe2\x89\x88%d+(%d)=%d",&Q,&f0,&df,&L);
  const gen fQ=c3at(a[0],v,Q);
  if (!c3real(fQ)) CL(R_C3NOACT,"f%t",&Q);
  else { char b[24]; snprintf(b,sizeof b,"%.6g",c3dbl(fQ-f0)); CL(R_C3ACT,"f%t-f%t=%s",&Q,&P,b); }
  return c3T("df=%a,f%t\xe2\x89\x88%a",&df,&Q,&L);
}

static NOINL gen c3quad(const vecteur & a){
  vecteur v,P,Q,gP;
  if (!c3PQ(a,v,P,Q,false)) return undef;
  if (v.size()!=2){ c3m_="the quadratic approximation here is for f(x,y)"; return undef; }
  const gen f=a[0];
  const gen f0=c3base(f,v,P,gP);
  vecteur h2(3),hv(3),hn(3); // f_xx, f_xy, f_yy: symbolic, at P, their names
  for (int i=0;i<3;++i){
    h2[i]=c3s(derive(derive(f,v[i>1],CTX),v[i>0],CTX)); hv[i]=c3at(h2[i],v,P);
    hn[i]=c3T("f_%n%n",&v[i>1],&v[i>0]);
  }
  const gen fyx=c3s(derive(derive(f,v[1],CTX),v[0],CTX)),nyx=c3T("f_%n%n",&v[1],&v[0]);
  CL(R_C3SEC,"%p=%p,%p%t=%d",&hn[0],&h2[0],&hn[0],&P,&hv[0]);
  CL(R_C3L,"%p=%p,%p=%p,%p%t=%d",&hn[1],&h2[1],&nyx,&fyx,&hn[1],&P,&hv[1]);
  CL(R_C3L,"%p=%p,%p%t=%d",&hn[2],&h2[2],&hn[2],&P,&hv[2]);
  const gen hx=v[0]-P[0],hy=v[1]-P[1];
  const gen q=f0+gP[0]*hx+gP[1]*hy+(hv[0]*hx*hx+2*hv[1]*hx*hy+hv[2]*hy*hy)/2;
  CL(R_C3Q2,"Q(%n,%n)=%e+(%e)(%p)+(%e)(%p)+1/2*((%e)(%p)^2+2(%e)(%p)(%p)+(%e)(%p)^2)",&v[0],&v[1],&f0,&gP[0],&hx,&gP[1],&hy,&hv[0],&hx,&hv[1],&hx,&hy,&hv[2],&hy);
  if (Q.empty()){ const gen qs=c3s(q); return c3T("Q(%n,%n)=%a",&v[0],&v[1],&qs); }
  const gen qv=c3at(q,v,Q),lv=c3s(f0+c3dot(gP,c3sub(Q,P)));
  CL(R_C3QAT,"Q%t=%d,L%t=%d",&Q,&qv,&Q,&lv);
  const gen fQ=c3at(f,v,Q);
  if (c3real(fQ)) CL(R_C3ACT2,"f%t=%d",&Q,&fQ);
  return c3T("Q%t=%a",&Q,&qv);
}

static NOINL gen c3tplane(const vecteur & a,bool impl){
  if (a.size()<2) return undef;
  if (!impl){
    const gen f=a[0];
    const vecteur v=c3names("xy");
    vecteur pl=c3l(a[1]); if (pl.size()==3) pl.pop_back(); // (a, b, c: c is f(a,b))
    const vecteur P=c3pt(gen(pl),v);
    if (P.empty() || !c3isnum(subst(f,gen(v),gen(P),false,CTX))){ c3m_="z = f(x,y) at (a,b)"; return undef; }
    vecteur gP;
    const gen f0=c3base(f,v,P,gP);
    const gen hx=v[0]-P[0],hy=v[1]-P[1],z=c3s(f0+gP[0]*hx+gP[1]*hy);
    CL(R_C3TPE,"z=%e+(%e)(%p)+(%e)(%p)",&f0,&gP[0],&hx,&gP[1],&hy);
    CL(R_C3L,"z=%p",&z);
    return c3T("z=%a",&z);
  }
  const gen F=c3F(a[0]);
  const vecteur v=c3vars(F);
  const vecteur P=c3pt(a[1],v);
  if (v.size()!=3 || P.empty()){ c3m_="F(x,y,z) = c at (a,b,c)"; return undef; }
  CL(R_C3ONE,"F=%p",&F);
  const gen f0=c3at(F,v,P),pF=c3put(F,v,P);
  CL(is_zero(f0)?R_C3ON:R_C3OFF,"%p=%d",&pF,&f0);
  if (!is_zero(f0)){ c3m_="the point is not on the surface"; return undef; }
  const vecteur gs=c3grad(F,v),g=c3gat(gs,v,P);
  CL(R_C3NORM,"grad(F)=%v,grad(F)%t=%v",&gs,&P,&g);
  if (c3zero(g)){ c3m_="grad F = 0 there: no tangent plane from it"; return undef; }
  vecteur h; EACH(it,v) h.push_back(*it-P[it-v.begin()]);
  CL(R_C3TPI,"%s=0",c3sum("(%e)(%p)",g,h).c_str());
  const gen pl=c3dot(g,v),k=c3dot(g,P);
  CL(R_C3L,"%p=%p",&pl,&k);
  return c3T("%a=%a",&pl,&k);
}

static NOINL gen c3err(const vecteur & a){
  vecteur v,P,Q,gP;
  if (a.size()<3 || !c3PQ(a,v,P,Q,false)) return undef;
  vecteur E=c3l(c3x(a[2]));
  if (E.size()!=v.size()){ c3m_="the largest errors: one per variable, (0.1,0.2)"; return undef; }
  EACHW(it,E){ if (!c3isnum(*it)){ c3m_="the errors: numbers"; return undef; } *it=abs(*it,CTX); }
  const gen f0=c3base(a[0],v,P,gP);
  vecteur ga; EACH(it,gP) ga.push_back(abs(*it,CTX));
  const vecteur dn=c3pre("d",v),fn=c3pre("f",v);
  const gen m=c3dot(ga,E);
  CL(R_C3SIGN,"df=%s",c3sum("(%e)*%p",gP,dn).c_str());
  CL(R_C3WORST,"abs(df)<=%s",c3sum("abs(%p)*abs(%p)",fn,dn).c_str());
  CL(R_C3L,"abs(df)<=%s=%d",c3sum("abs(%e)(%e)",gP,E).c_str(),&m);
  if (is_zero(f0)){ CL(R_C3REL0,"f%t=0",&P); return c3T("abs(df)<=%a",&m); }
  const gen af=abs(f0,CTX),r=c3s(m/af),pc=c3s(r*100);
  CL(R_C3REL,"abs(df)/abs(f)<=%e/%e=%d",&m,&af,&r);
  CL(R_C3PCT,"%e*100%%=%d%%",&r,&pc);
  return c3T("abs(df)<=%a,relative<=%a,%a%%",&m,&r,&pc);
}

// related rates: the names' values and rates (equations name=value, a rate as r'=.. or r=..)
static NOINL gen c3rname(const gen & g){ if (g.type==_IDNT) return g; const vecteur l=lidnt(g); return l.size()==1?l[0]:undef; }
static NOINL gen c3rates(const vecteur & a){
  if (a.size()<4){ c3m_="the relation, the values, the rates, the rate to find"; return undef; }
  const gen rel=a[0];
  const gen L=is(rel,at_equal)?arg(rel,0):rel,R=is(rel,at_equal)?arg(rel,1):gen(0);
  const vecteur v=c3vars(rel);
  vecteur val(v.size(),undef),rt(v.size(),undef);
  for (int pass=1;pass<3;++pass){
    const vecteur l=c3l(a[pass]);
    EACH(it,l){
      const int j=is(*it,at_equal)?c3find(v,c3rname(arg(*it,0))):-1;
      if (j<0){ c3m_=pass==2?"the rates as r'=1/2,h'=-1, names of the relation":"the values as r=3,h=8, names of the relation"; return undef; }
      (pass==2?rt:val)[j]=c3x(arg(*it,1));
    }
  }
  const int ju=c3find(v,c3rname(a[3]));
  if (ju<0){ c3m_="the rate to find: a name in the relation (V, or V')"; return undef; }
  // d/dt of each side, every name a function of t: before any value goes in
  vecteur pp; EACH(it,v) pp.push_back(c3T("%n'",&*it));
  gen dL=0,dR=0;
  for (size_t j=0;j<v.size();++j){ dL=dL+derive(L,v[j],CTX)*pp[j]; dR=dR+derive(R,v[j],CTX)*pp[j]; }
  dL=c3s(dL); dR=c3s(dR);
  CL(R_C3DT,"%p=%p",&dL,&dR);
  // a name with no rate (not the one to find): a constant
  for (size_t j=0;j<v.size();++j) if ((int)j!=ju && is_undef(rt[j])){ rt[j]=0; CL(R_C3CONST,"%p=0",&pp[j]); }
  // a value missing: from the relation (one at most, needed only if the derivative has it), the positive solution
  int miss=-1;
  for (size_t j=0;j<v.size();++j) if (is_undef(val[j])){
    if (!dep(dL-dR,v[j])){ val[j]=v[j]; continue; } // (not needed: V in V' = 2 pi r h r' + ...)
    if (miss>=0){ c3m_="give the values of all the names but one"; return undef; }
    miss=(int)j;
  }
  if (miss>=0){
    vecteur kn,kv; for (size_t j=0;j<v.size();++j) if ((int)j!=miss){ kn.push_back(v[j]); kv.push_back(val[j]); }
    const vecteur sv=c3l(_solve(makesequence(symbolic(at_equal,makesequence(subst(L,gen(kn),gen(kv),false,CTX),subst(R,gen(kn),gen(kv),false,CTX))),v[miss]),CTX));
    vecteur pos;
    EACH(it,sv) if (c3real(*it) && c3dbl(*it)>0) pos.push_back(c3s(*it));
    if (pos.empty()){ c3m_="no positive value of the missing name fits the relation"; return undef; }
    val[miss]=pos[0];
    CL(pos.size()>1?R_C3MISS2:R_C3MISS,"%n=%d",&v[miss],&pos[0]);
  }
  // the values and the known rates in, then solve for the unknown rate (the equation is linear in it)
  vecteur nm=v,vl=val;
  for (size_t j=0;j<v.size();++j) if ((int)j!=ju){ nm.push_back(pp[j]); vl.push_back(rt[j]); }
  const gen pL=c3put(dL,nm,vl),pR=c3put(dR,nm,vl);
  CL(R_C3PUTV,"%p=%p",&pL,&pR);
  const gen D=c3s(subst(dL-dR,gen(nm),gen(vl),false,CTX));
  const gen c=c3s(derive(D,pp[ju],CTX)),r=c3s(-subst(D,pp[ju],0,false,CTX)/c);
  if (is_zero(c)){ c3m_="the unknown rate drops out at these values"; return undef; }
  CL(R_C3SOLR,"%p=%d",&pp[ju],&r);
  return c3T("%p=%a",&pp[ju],&r);
}

// a Calc 3 call: its kind (1..13), its arguments in a; 0 if g is none
static NOINL int c3call(const gen & g,vecteur & a){
  if (!is(g,at_of) || arg(g).type!=_VECT || arg(g)._VECTptr->size()!=2) return 0;
  static const char * const N[]={"impl3","chain3","dirv","dirq","dirr","dirdg","grad3","lin3","quad3","tplane","tplanei","err3","rates3"};
  int k=0;
  for (int i=0;i<13 && !k;++i) if (named(arg(g,0),N[i])) k=i+1;
  if (!k) return 0;
  const gen & x=arg(g,1);
  a=x.type==_VECT && x.subtype==_SEQ__VECT?*x._VECTptr:vecteur(1,x);
  return a.empty()?0:k;
}
static NOINL bool c3hasdec(const gen & g){
  if (g.type==_DOUBLE_) return true;
  if (g.type==_VECT){ EACH(it,*g._VECTptr) if (c3hasdec(*it)) return true; return false; }
  return g.type==_SYMB && c3hasdec(g._SYMBptr->feuille);
}
static NOINL gen c3run(int k,const vecteur & a){
  c3m_=0; c3dec_=c3hasdec(gen(a));
  switch (k){
  case 1: return c3impl(a);
  case 2: return c3chain(a);
  case 3: case 4: case 5: case 6: return c3dir(k-3,a);
  case 7: return c3gradient(a);
  case 8: return c3lin(a);
  case 9: return c3quad(a);
  case 10: case 11: return c3tplane(a,k==11);
  case 12: return c3err(a);
  default: return c3rates(a);
  }
}
static NOINL bool c3_steps(const gen & input){
  vecteur a;
  const int k=c3call(input,a);
  if (!k) return false;
  if (is_undef(c3run(k,a))) CL(R_C3NO,"%s",c3m_?c3m_:"no answer");
  return true;
}
// the answer of a Calc 3 call (its steps worked out and dropped); false: g is none
bool steps_c3_answer(gen & g,const char ** msg,GIAC_CONTEXT){
  *msg=0;
  vecteur a;
  ctx_=contextptr;
  const int k=c3call(g,a);
  if (!k) return false;
  std::vector<step_t> tmp;
  std::vector<step_t> * o=out_;
  gen x(identificateur("x")),* ov=var_;
  out_=&tmp; var_=&x; depth_=0;
  const gen r=c3run(k,a);
  out_=o; var_=ov;
  if (is_undef(r)){ *msg=c3m_?c3m_:"no answer"; return true; }
  g=r;
  return true;
}
// the problem's header on the steps page: the function, equation or relation as typed
static NOINL gen c3_problem(const gen & input){
  vecteur a;
  return c3call(input,a)?txt(c3p(a[0])):gen(0);
}
