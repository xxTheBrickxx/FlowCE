// steps_c3core.inc - the helpers the Calc 3 unit (steps_c3.inc) and the Physics edition (steps_ph.inc) share:
// values printed as the worksheets write them, one line formatter (CL, c3T), points and fields. Included once.
#ifndef FLOWCE_C3CORE
#define FLOWCE_C3CORE
#include <stdarg.h>

static const char * c3m_; // why a problem has no answer (shown in its place)
static signed char c3bad_; // the form's field it is about (its argument's index; -1: none)
static gen * c3cin_,* c3cout_; // (the call the form last checked, its answer: the console's run of it takes them)
static const char * c3cmsg_;
static bool c3checking_;
static NOINL gen c3fail(const char * m,int field){ c3m_=m; c3bad_=(signed char)field; return undef; }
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
static NOINL std::string c3g6(double d,int sig=6){
  if (d!=d) return "undef";
  std::string s; if (d<0){ s+='-'; d=-d; }
  if (d==0) return "0";
  int e=0; while (d>=1e6){ d/=10; ++e; } while (d<1e5){ d*=10; --e; } // (d: 6 digits before the point)
  long m=(long)(d+0.5); if (m>=1000000){ m/=10; ++e; }
  { long q=1; for (int k=sig;k<6;++k) q*=10; m=(m+q/2)/q*q; if (m>=1000000){ m/=10; ++e; } } // (sig digits: rounded once; zeros dropped below)
  char dg[8]; for (int i=5;i>=0;--i){ dg[i]=char('0'+m%10); m/=10; } dg[6]=0;
  int n=6; while (n>1 && dg[n-1]=='0') --n; // (significant digits kept)
  const int ip=6+e; // (digits before the point)
  if (ip>12 || ip<-4){ char b[24]; snprintf(b,sizeof b,"%c.%sE%d",dg[0],dg+1,ip-1); return s+b; }
  if (ip<=0){ s+="0."; for (int i=ip;i<0;++i) s+='0'; s.append(dg,dg+n); return s; }
  for (int i=0;i<ip;++i) s+=i<n?dg[i]:'0';
  if (n>ip){ s+='.'; s.append(dg+ip,dg+n); }
  return s;
}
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
    s+="\xe2\x89\x88"; s+=c3g6(c3dbl(g));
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
    std::string t=c=='p'?c3p(g):c=='n'?(strcmp(g._IDNTptr->id_name,"\xce\xb8")?std::string(g._IDNTptr->id_name):std::string("theta")):c=='a'?(c3dec_?c3d(g,false):c3p(g)):c3d(g,c=='d');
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

#endif
