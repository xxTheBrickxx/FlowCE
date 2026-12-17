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
//      default: the value of an empty field ("": needed; "?": optional, worked out by a ? line when empty).
//      More types (circular motion): * a rate (2s a period, 2.5Hz, 33rpm, 4rad/s; kept as rev/s); % a sense
//      (ccw 1, cw -1; speeding 1, constant 0, slowing -1); [ a list (0.3,0.3,0.4). @ also takes top, bottom,
//      left, right (90 270 180 0) and radians (pi/6rad); a symbol stays a symbol. word: before the label.
//  pl  steps, '\n' between them: Title~target=expression (computed), Title~lhs=rhs@name (solved for name),
//      Title~=lhs=rhs (shown with the values, nothing computed), Title~&builtin, !text (a note). An empty title
//      goes on with the step above. A third part (Title~shown~computed) is the line shown in place of the plan's.
//      ?Title~x=e: computed only if x was not typed (else the value typed is used); %spec: a diagram (focus_steps
//      draw_diag); <e|text|text|text: a note by the sign of e (positive, negative, zero); &fit &trials &dir.
//  an  answers, ';' between them: name~unit~kind. kind: s signed (its direction from ax), m a size, n no
//      direction, v a vector in the plane (its size and its compass direction), d an angle (radians, in degrees)
//  cd  the formula card: '$' lines math, the others text (what the symbols mean, when the formula holds)
// The units: FLOWCE_PH_MOM (momentum, collisions: rows 1-56) and FLOWCE_PH_UCM (circular motion, steps_ph_ucm.inc,
// after them); a build has either or both (makefile PHMOM, PHUCM; focus_menu.cc numbers its menus to match).
#include "steps_c3core.inc"
#if defined HOSTGIAC && !defined FLOWCE_AERO && !defined FLOWCE_C3X // (the host build tests both units; tools/hostgiac's aero variant the Aerospace edition)
#define FLOWCE_PH_MOM
#define FLOWCE_PH_UCM
#endif
#if defined FLOWCE_PH_UCM || defined FLOWCE_AERO || defined FLOWCE_C3X // (the plan's and fields' extensions: circular motion's, used by Aerospace and Calc 3 extrema too)
#define PH_EXT
#endif
#if defined FLOWCE_AERO || defined FLOWCE_C3X // (an edition or unit with its own rows: _ text fields, # titles)
#define PH_OWN
#endif

struct phprob { const char * ax, * fl, * pl, * an, * cd; };
#ifdef FLOWCE_AERO // (the Aerospace edition: its own rows, steps_ae_rows.inc, compressed with their own grammar)
#ifdef HOSTGIAC
#include "steps_ae_src.inc"
#endif
#include "steps_ae_z.inc"
enum { PH_N = PHZ_N_AE };
#elif defined FLOWCE_C3X // (Calc 3: Extrema & Optimization: its own rows, steps_cx_rows.inc)
#define FLOWCE_PH_CX // (steps_cx_z.inc's guard)
#ifdef HOSTGIAC
#include "steps_cx_src.inc"
#endif
#include "steps_cx_z.inc"
enum { PH_N = PHZ_N_CX };
#else
#ifdef HOSTGIAC
#include "steps_ph_rows.inc" // (the rows as text: the host build checks the compressed table against them)
#endif
#include "steps_ph_z.inc" // (the rows compressed: tools/personal/phzip.sh)
enum { PH_N = PHZ_N_MOM + PHZ_N_UCM };
#endif
// a row decoded (phzip.py: Huffman codes, MSB first, of bytes and grammar rules; each string ends with a 0), the last
// one asked for kept: phrow(k) for row k (1-based), its 5 strings in phbuf_
static char phbuf_[PHZ_ROWMAX];
static phprob phrow_;
static int phrowk_;
static unsigned phz12(const unsigned char * p,unsigned i){
  const unsigned char * q=p+3*(i>>1);
  return i&1?(q[1]>>4)|(q[2]<<4):q[0]|((q[1]&15)<<8);
}
static NOINL char * phzstr(const unsigned char * b,char * o){
  unsigned bit=0;
  for (;;){
    unsigned code=0,first=0,index=0,s=0;
    for (int len=1;len<=PHZ_MAXLEN;++len){
      code|=(b[bit>>3]>>(7-(bit&7)))&1; ++bit;
      const unsigned n=PHZ_CNT[len];
      if (code-first<n){ s=phz12(PHZ_SYM,index+code-first); break; }
      index+=n; first=(first+n)<<1; code<<=1;
    }
    unsigned short st[PHZ_DEPTH+2]; int sp=0; st[sp++]=(unsigned short)s;
    while (sp){
      const unsigned x=st[--sp];
      if (x<256){ *o++=(char)x; if (!x) return o; }
      else { st[sp++]=(unsigned short)phz12(PHZ_RULE,2*(x-256)+1); st[sp++]=(unsigned short)phz12(PHZ_RULE,2*(x-256)); }
    }
  }
}
static NOINL const phprob & phrow(int k){
  if (k==phrowk_) return phrow_;
#ifdef FLOWCE_AERO
  const unsigned short * r=PHZ_ROW_AE+5*(k-1); const unsigned char * b=PHZ_BITS_AE; const unsigned short * off=PHZ_OFF_AE;
#elif defined FLOWCE_C3X
  const unsigned short * r=PHZ_ROW_CX+5*(k-1); const unsigned char * b=PHZ_BITS_CX; const unsigned short * off=PHZ_OFF_CX;
#else
  const bool m=k<=PHZ_N_MOM;
  const unsigned short * r=(m?PHZ_ROW_MOM:PHZ_ROW_UCM)+5*(k-1-(m?0:PHZ_N_MOM));
  const unsigned char * b=m?PHZ_BITS_MOM:PHZ_BITS_UCM;
  const unsigned short * off=m?PHZ_OFF_MOM:PHZ_OFF_UCM;
#endif
  const char * f[5]; char * o=phbuf_;
  for (int i=0;i<5;++i){ f[i]=o; o=phzstr(b+off[r[i]],o); }
  phrow_.ax=f[0]; phrow_.fl=f[1]; phrow_.pl=f[2]; phrow_.an=f[3]; phrow_.cd=f[4]; phrowk_=k;
#ifdef HOSTGIAC
  static bool checked;
  if (!checked){ // (once: every row against its text; a stale steps_ph_z.inc stops here)
    checked=true;
    if ((int)(sizeof(PH_SRC)/sizeof(PH_SRC[0]))!=PH_N){ fprintf(stderr,"steps_ph_z.inc is stale (row count): run bash tools/personal/phzip.sh\n"); exit(3); }
    for (int j=1;j<=PH_N;++j){
      phrowk_=0; const phprob & d=phrow(j); const phprob & t=PH_SRC[j-1];
      if (strcmp(d.ax,t.ax)||strcmp(d.fl,t.fl)||strcmp(d.pl,t.pl)||strcmp(d.an,t.an)||strcmp(d.cd,t.cd)){ fprintf(stderr,"steps_ph_z.inc is stale (row %d): run bash tools/personal/phzip.sh\n",j); exit(3); }
    }
    phrowk_=0; return phrow(k);
  }
#endif
  return phrow_;
}
const char * steps_ph_part(int k,int part){ // (focus_menu.cc) row k's string: 0 axis, 1 fields, 4 its card
  if (k<1 || k>PH_N) return 0;
  const phprob & p=phrow(k);
  return part==0?p.ax:part==1?p.fl:part==2?p.pl:part==3?p.an:p.cd;
}
int steps_ph_count(){ return PH_N; }

// ---- the steps' lines: a titled step (its title as text), a line going on with it, a note
static NOINL void PT(const std::string & title,const gen & m){ S(R_PHT,m,string2gen(title,false)); }
static NOINL void PC(const gen & m){ S(R_PHC,m); }
static NOINL void PN(const std::string & t){ S(R_PHN,0,string2gen(t,false)); }
static NOINL void PL(const std::string & title,const gen & m){ if (title.empty()) PC(m); else PT(title,m); }
static NOINL void PD(const std::string & spec){ S(R_PHD,0,string2gen(spec,false)); } // (a diagram: focus_steps.cc)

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
#ifdef PH_EXT
static NOINL std::string phlow(const std::string & s0){ std::string s; for (size_t i=0;i<s0.size();++i) if (s0[i]!=' ') s+=(char)tolower((unsigned char)s0[i]); return s; }
static NOINL bool phends(const std::string & s,const char * e){ const size_t n=strlen(e); return s.size()>n && !s.compare(s.size()-n,n,e); }
// a rate: its unit says what it is (2s a period, 2.5Hz, 33rpm, 4rad/s); in rev/s (Hz), with the line converting it.
// u: what was typed (0 period, 1 Hz, 2 rpm, 3 rad/s), -1 if unread (no unit)
static NOINL gen phrate(const std::string & s1,int & u){
  static const char * const U[]={"rad/s","rpm","rev/min","hz","rev/s","/s","s"};
  static const signed char K[]={3,2,2,1,1,1,0};
  std::string s0=s1,s;
  u=-1;
  for (int pass=0;pass<2 && u<0;++pass){
    if (pass){ // (the form's 2D editor: 4*pi*rad/s, (4*pi*rad)/(s): read without * and parentheses)
      s0.clear();
      for (size_t i=0;i<s1.size();++i) if (!strchr(" ()*",s1[i])) s0+=s1[i];
    }
    s=phlow(s0);
    for (int i=0;i<7;++i) if (phends(s,U[i])){ u=K[i]; s=phcut(s,s.size()-strlen(U[i])); break; }
  }
  if (u<0) return undef;
  std::string o; for (size_t i=0;i<s0.size() && o.size()<s.size();++i) if (s0[i]!=' ') o+=s0[i]; // (the number as typed: P stays P)
  while (!o.empty() && (o[o.size()-1]=='*' || o[o.size()-1]=='(')) o=phcut(o,o.size()-1); // (4*pi*rad/s: 4*pi)
  const gen n=phmath(o);
  if (is_undef(n)) return undef;
  return c3s(u==0?1/n:u==1?n:u==2?n/60:n/(2*cst_pi));
}
// a sense: ccw/counterclockwise/speeding/+ 1, cw/clockwise/slowing/- -1, constant/0 0; 2 if unread
static NOINL int phsense(const std::string & s0){
  const std::string s=phlow(s0);
  if (s=="ccw" || s=="counterclockwise" || s=="speeding" || s=="faster" || s=="+" || s=="1" || s=="+1" || s=="up" || s=="out" || s=="outward") return 1;
  if (s=="cw" || s=="clockwise" || s=="slowing" || s=="slower" || s=="-" || s=="-1" || s=="down" || s=="in" || s=="inward") return -1;
  if (s=="constant" || s=="const" || s=="uniform" || s=="0" || s=="same") return 0;
  return 2;
}
static NOINL gen phlist(const std::string & s0){ // 0.3,0.3,0.4 (or in parentheses): a list of values
  std::string s=phtrim(s0);
  if (s.size()>1 && (s[0]=='(' || s[0]=='[') && (s[s.size()-1]==')' || s[s.size()-1]==']')) s=s.substr(1,s.size()-2);
  const std::vector<std::string> p=phsplit(s);
  vecteur r;
  for (size_t i=0;i<p.size();++i){ const gen x=phmath(p[i]); if (is_undef(x)) return undef; r.push_back(x); }
  return r.empty()?gen(undef):gen(r);
}
#endif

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
static NOINL std::string phshow(const gen & v){
#ifdef FLOWCE_C3X
  if (v.type==_VECT) return c3p(v); // (a point, a list: exact)
  if (v.type==_IDNT){ // (a text answer, "(0,0) local min": a string; as a name it prints in backquotes, no glyph on the CE)
    std::string t=v._IDNTptr->id_name; bool w=false;
    for (size_t i=0;i<t.size();++i) if (!isalnum((unsigned char)t[i]) && t[i]!='_') w=true;
    if (!w) return c3d(v);
    std::string r("\""); for (size_t i=0;i<t.size();++i) if (t[i]!='`') r+=t[i]=='_'?' ':t[i];
    return r+'"';
  }
#endif
  if (!phvec2(v)) return c3d(v); const gen x=phc(v,0),y=phc(v,1); return c3fs("[%d,%d]",&x,&y); }
// target = e: computed, shown with the values, then its value (a vector: each direction on its own)
// raw: the plan's text of e; custom: a line shown in its place (then no line with the values)
static NOINL bool phcompute(const std::string & title,const std::string & tn,const gen & e,const std::string & raw,bool custom){
  const gen T=txt(tn);
#ifdef FLOWCE_C3X
  const bool vec=false,same=raw==tn; // (lists are lists here: points, gradients, data)
#else
  const bool vec=phhasvec(e),same=raw==tn;
#endif // (same: v=v, the vector field itself; p_f-p_i=p_f-p_i: the title on the values' line)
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
#ifdef FLOWCE_C3X
  if (0){
#else
  if (is(e,at_integrate) && arg(e).type==_VECT && arg(e)._VECTptr->size()==4){ // the antiderivative, then F(b)-F(a)
#endif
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
#ifdef PH_EXT
    if (phsign(v)<=0) EACH(it,ok) if (c3p(*it)[0]!='-'){ v=*it; break; } // (symbolic: the root not written with a minus)
#endif
    PN("Two roots: the positive one is the physical one.");
  }
  PC(txt(c3p(n)+"="+phshow(v)));
  phset(n,v);
  return true;
}
#ifndef FLOWCE_C3X // (Physics' own builtins: not reachable from the extrema unit's rows)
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
#endif
#ifdef PH_EXT
// <e|if positive|if negative|if zero: the note for e's sign (none for a symbolic e: no sign to tell)
static NOINL bool phsignnote(const std::string & s){
  std::vector<std::string> t; size_t a=0;
  for (size_t i=0;i<=s.size();++i) if (i==s.size() || s[i]=='|'){ t.push_back(s.substr(a,i-a)); a=i+1; }
  const gen e=phval(gen(t[0],CTX));
  if (!c3real(e)) return true;
  const double d=c3dbl(e);
  const size_t k=d>1e-12?1:d<-1e-12?2:3;
  if (k<t.size() && !t[k].empty()) PN(t[k]);
  return true;
}
static NOINL double phd(const char * n){ const int j=phat(txt(n)); return j<0?0:c3dbl((*phV_)[j]); }
static NOINL gen phnum(double d,int sig=4){ return gen(c3g6(d,sig),CTX); }
#ifndef FLOWCE_C3X
// &fit: the lists x and y (at least 3 points): the least-squares line y = s x + b, the line through the origin
// y = s_0 x, and a small graph of the points and the line. title: what the axes are
static NOINL bool phfit(const std::string & title){
  const int jx=phat(txt("x")),jy=phat(txt("y"));
  if (jx<0 || jy<0) return false;
  const gen GX=ev((*phV_)[jx]),GY=ev((*phV_)[jy]);
  if (GX.type!=_VECT || GY.type!=_VECT || GX._VECTptr->size()!=GY._VECTptr->size()) return c3fail("as many x values as y values",-1),false;
  const int n=(int)GX._VECTptr->size();
  if (n<3) return c3fail("at least 3 data points for a line",-1),false;
  double sx=0,sy=0,sxx=0,sxy=0,xm=0,ym=0;
  for (int i=0;i<n;++i){
    const double x=c3dbl((*GX._VECTptr)[i]),y=c3dbl((*GY._VECTptr)[i]);
    sx+=x; sy+=y; sxx+=x*x; sxy+=x*y; if (x>xm) xm=x; if (fabs(y)>ym) ym=fabs(y);
  }
  const double D=n*sxx-sx*sx;
  if (D==0 || sxx==0) return c3fail("the x values must not all be the same",-1),false;
  const double s=(n*sxy-sx*sy)/D,b=(sy-s*sx)/n,s0=sxy/sxx;
  PT(title,txt("y=s*x+b"));
  PC(txt("s="+c3g6(s,4)+",b="+c3g6(b,4)));
  PT("Through the origin (the model has no intercept)",txt("s_0=sum(x*y)/sum(x^2)="+c3g6(s0,4)));
  char d[600]; int k=snprintf(d,sizeof d,"h56;l12,50,144,50;l12,50,12,2;t140,55,x;t2,6,y");
  const double X1=xm>0?xm*1.1:1,Y1=ym>0?ym*1.15:1;
  for (int i=0;i<n && k<540;++i){
    const double x=c3dbl((*GX._VECTptr)[i]),y=c3dbl((*GY._VECTptr)[i]);
    k+=snprintf(d+k,sizeof d-k,";d%d,%d",12+(int)(130*x/X1),50-(int)(46*y/Y1));
  }
  const double ye=s*X1+b;
  snprintf(d+k,sizeof d-k,";k12,%d,142,%d",50-(int)(46*b/Y1),50-(int)(46*ye/Y1));
  PD(d);
  phset(txt("s"),phnum(s)); phset(txt("b"),phnum(b)); phset(txt("s_0"),phnum(s0));
  return true;
}
// &trials: the lists r, M (hanging mass), F (tension), v and g: which trials hold r fixed, which tension is off
// from M g (the hanging mass at rest: F_T = M g), m_1 = F_T r / v^2 for each; the trials to graph
static NOINL bool phtrials(){
  const int jr=phat(txt("r")),jm=phat(txt("M")),jf=phat(txt("F")),jv=phat(txt("v"));
  if (jr<0 || jm<0 || jf<0 || jv<0) return false;
  const vecteur & r=*ev((*phV_)[jr])._VECTptr,& M=*ev((*phV_)[jm])._VECTptr,& F=*ev((*phV_)[jf])._VECTptr,& v=*ev((*phV_)[jv])._VECTptr;
  const size_t n=r.size();
  if (M.size()!=n || F.size()!=n || v.size()!=n || n>12) return c3fail("each list: one value per trial (at most 12)",-1),false;
  const double g=phd("g");
  // the radius most trials share: r held fixed (the control)
  double rb=0; int cb=0;
  for (size_t i=0;i<n;++i){ int c=0; for (size_t j=0;j<n;++j) c+=fabs(c3dbl(r[j])-c3dbl(r[i]))<1e-9; if (c>cb){ cb=c; rb=c3dbl(r[i]); } }
  PT("Control: hold r fixed. Most trials use",txt("r="+c3g6(rb,4)));
  PT("At rest, the hanging mass: F_T = M g (check each trial)",txt("F_T=M*g"));
  std::string pick,bad;
  int np=0;
  for (size_t i=0;i<n;++i){
    const double ri=c3dbl(r[i]),W=c3dbl(M[i])*g,Fi=c3dbl(F[i]),vi=c3dbl(v[i]),off=W?(Fi-W)/W*100:0;
    const bool same=fabs(ri-rb)<1e-9,ok=fabs(off)<=10;
    char b[160];
    snprintf(b,sizeof b,"Trial %d: r = %s, M g = %s N, F_T = %s N (%s%s%%), m_1 = F_T r/v^2 = %s kg%s",(int)i+1,c3g6(ri,3).c_str(),c3g6(W,3).c_str(),c3g6(Fi,3).c_str(),off>=0?"+":"",c3g6(off,2).c_str(),c3g6(vi?Fi*ri/(vi*vi):0,3).c_str(),
      !same?": other r, leave out":!ok?": OUTLIER, leave out":"");
    PN(b);
    if (same && ok && np<5){ if (np) pick+=","; pick+=c3g6(i+1); ++np; }
    if (same && !ok){ if (!bad.empty()) bad+=","; bad+=c3g6(i+1); }
  }
  PN("Graph the trials kept (same r): F_T against v^2 is a line through the origin, slope m_1/r. An outlier: its F_T is far from M g while the others match within a few percent, and its m_1 = F_T r/v^2 disagrees too. Repeat that trial rather than use it.");
  if (!bad.empty()) PN("Outlier(s) at the fixed r: trial "+bad+".");
  phset(txt("trials"),txt(pick));
  return true;
}
// a direction in words: angle in degrees from +x, counterclockwise
static NOINL std::string phwords(double a){
  while (a<0) a+=360; while (a>=360) a-=360;
  static const char * const W[]={"right","up and right","up","up and left","left","down and left","down","down and right"};
  const int k=int((a+22.5)/45)%8;
  std::string s=W[k];
  if (fabs(a-45*int((a+22.5)/45))>0.5) s+=" (at "+phdeg(a)+" deg from +x)";
  return s;
}
// &dir: phi (where it is, radians from +x, counterclockwise), d (1 ccw, -1 cw), s (1 speeding, 0, -1 slowing):
// the circle, v along the tangent, a_r to the center, a_t along or against v; in words too
static NOINL bool phdirpic(){
  const int jp=phat(txt("phi")),jd=phat(txt("d"));
  if (jp<0 || jd<0) return false;
  const double p=c3dbl((*phV_)[jp]),d=phd("d"),sp=phd("s"),c=cos(p),sn=sin(p),pd=p*57.29577951308232;
  const int ox=73+(int)(20*c),oy=27-(int)(20*sn);
  const double tx=-sn*d,ty=c*d; // (v's direction, y up)
  char b[360];
  const int a0=(int)pd+(d>0?150:210),a1=(int)pd+(d>0?210:150);
  int k=snprintf(b,sizeof b,"h56;o73,27,20;p73,27;r73,27,25,%d,%d;d%d,%d;v%d,%d,%d,%d,v;a%d,%d,%d,%d,a_r",a0,a1,ox,oy,ox,oy,ox+(int)(15*tx),oy-(int)(15*ty),ox,oy,ox-(int)(11*c),oy+(int)(11*sn));
  if (sp) snprintf(b+k,sizeof b-k,";a%d,%d,%d,%d,a_t",ox,oy,ox+(int)(10*sp*tx),oy-(int)(10*sp*ty));
  PD(b);
  const double va=atan2(ty,tx)*57.29577951308232;
  PN(std::string("Moving ")+(d>0?"counterclockwise":"clockwise")+": v is along the tangent, pointing "+phwords(va)+".");
  PN("a_r (centripetal) points to the center: "+phwords(pd+180)+". It is there whenever the path curves, even at constant speed.");
  if (sp) PN(std::string("Speed ")+(sp>0?"increasing: a_t points along v ("+phwords(va)+")":"decreasing: a_t points against v ("+phwords(va+180)+")")+". The total acceleration a = a_r + a_t points inside the circle but not at the center.");
  else PN("Constant speed: no tangential acceleration (a_t = 0): the net force points exactly at the center.");
  PN("Released here (string cut, contact lost): it leaves along v, "+phwords(va)+", then moves as a projectile under gravity alone.");
  return true;
}
#endif
#endif

#ifdef FLOWCE_AERO
#include "steps_ae.inc" // (the Aerospace edition's field types and builtins)
#endif
#ifdef FLOWCE_C3X
#include "steps_cx.inc" // (Calc 3 extrema: Lagrange, least squares, regions, the second partial test...)
#endif

// ---- a problem: its fields read, its plan run, its answers
// (circular motion's rows: a numeric angle in decimals, as exact sines and tangents of 30 deg nest past the stack)
#if defined FLOWCE_AERO || defined FLOWCE_C3X
#define PHUCM_(k) true
#elif defined FLOWCE_PH_UCM && defined FLOWCE_PH_MOM
#define PHUCM_(k) ((k)>56)
#elif defined FLOWCE_PH_UCM
#define PHUCM_(k) true
#else
#define PHUCM_(k) false
#endif
static gen * phcin_,* phcout_; // (the call the form last checked, its answer: the console's run of it takes them)
static const char * phcmsg_;
static bool phchecking_;
static NOINL gen phrun(int k,const vecteur & a){
  c3m_=0; c3bad_=-1; c3dec_=false; phdecimal_=false;
  const phprob & P=phrow(k);
  vecteur N,V; phN_=&N; phV_=&V;
#ifdef FLOWCE_AERO
  aedim_=0;
#endif
  // the axis, the fields
  if (!strcmp(P.ax,"up|down")) PN("Axis: up is +, down is -.");
  else if (!strcmp(P.ax,"right|left")) PN("Axis: right (or the first object's direction) is +.");
  else if (!strcmp(P.ax,"2d")) PN("Axes: x east (+), y north (+).");
  std::vector<std::string> fl;
  if (*P.fl){ const char * f=P.fl; for (;;){ const char * e=strchr(f,';'); fl.push_back(e?std::string(f,e):std::string(f)); if (!e) break; f=e+1; } } // (none: a page to read)
  for (size_t i=0;i<fl.size();++i){
    const std::string & d=fl[i];
    const size_t t1=d.find('~'),t2=d.find('~',t1+1),t3=d.find('~',t2+1),t4=d.find('~',t3+1);
    std::string name=d.substr(0,t1),def=d.substr(t3+1,t4-t3-1);
#ifdef FLOWCE_C3X
    const char ty=name[0]=='_'?'_':0; // (text fields only)
#elif defined PH_OWN
    const char ty=name[0] && strchr("^#@$*%[|_",name[0])?name[0]:0;
#elif defined PH_EXT
    const char ty=name[0] && strchr("^#@$*%[",name[0])?name[0]:0;
#else
    const char ty=strchr("^#@$",name[0])?name[0]:0;
#endif
    if (ty) name=phfrom(name,1);
#ifdef FLOWCE_AERO
    char dim=0; if (ty=='|'){ dim=name[0]; name=phfrom(name,1); }
#endif
    std::string s=i+1<a.size() && a[i+1].type==_STRNG?phtrim(*a[i+1]._STRNGptr):std::string();
    if (s.empty()) s=def;
#ifdef PH_EXT
    if (s=="?") continue; // (optional, left empty: a ? line works it out)
#endif
    if (s.empty()) return c3fail("fill this in first",i);
    gen v;
    int u=0; (void)u;
#ifdef PH_EXT
#ifdef PH_OWN
#ifdef FLOWCE_AERO
    if (ty=='|'){ v=aeunit(s,dim,name); if (is_undef(v)) return c3fail(dim=='v'?"a speed: 50m/s, 97kt, 112mph, 164ft/s":dim=='h'?"a length: 3000ft, 900m, 2km":dim=='A'?"an area: 16.2m^2, 174ft^2":dim=='F'?"a force: 2400lb, 10680N, 10kN":dim=='p'?"a pressure: 101325Pa, 29.92inHg, 2116psf":dim=='t'?"a temperature: 15C, 59F, 288.15K, 518.67R":"a density: 1.225kg/m^3, 0.002377slug/ft^3",i); }
    else
#endif
    if (ty=='_') v=string2gen(s,false);
    else
#endif
#ifndef FLOWCE_C3X
    if (ty=='*'){
      v=phrate(s,u);
      if (is_undef(v)) return c3fail(u<0?"add its unit: 2s (period), 2.5Hz, 33rpm or 4rad/s":"can't read this rate",i);
      static const char * const RU[]={"Period given: f = 1/P (rev/s, Hz)","Frequency given (rev/s, Hz)","rpm given: f = rpm/60 (rev/s, Hz)","Angular speed given: f = omega/(2 pi)"};
      const gen n=u==0?c3s(1/v):u==1?v:u==2?c3s(v*60):c3s(v*2*cst_pi);
      PT(RU[u],txt(u==0?c3fs("%s=1/%w=%d",name.c_str(),&n,&v):u==1?c3fs("%s=%d",name.c_str(),&v):u==2?c3fs("%s=%w/60=%d",name.c_str(),&n,&v):c3fs("%s=%w/(2*pi)=%d",name.c_str(),&n,&v)));
    }
    else if (ty=='%'){ const int k=phsense(s); if (k==2) return c3fail("type ccw or cw (speeding, constant, slowing)",i); v=k; }
    else if (ty=='['){ v=phlist(s); if (is_undef(v)) return c3fail("a list: 0.3,0.3,0.4",i); }
    else if (ty=='@'){ // (degrees; top bottom left right; radians with rad; a symbol stays one)
      const std::string w=phlow(s);
      const int at=w=="top"?90:w=="bottom"?270:w=="left"?180:w=="right"?0:-1;
      const bool rad=phends(w,"rad");
      v=at>=0?gen(at):phmath(rad?phcut(s,s.size()-3):s);
      if (is_undef(v)) return c3fail("an angle in degrees: 30 (or top, bottom, pi/6rad)",i);
      if (rad) u=1; else if (!c3real(v)) u=2;
    }
    else
#endif
#endif
#ifdef FLOWCE_C3X
    v=phmath(s);
#else
    v=ty=='^'?phvec(s):ty=='#'?phpoints(s):phmath(s);
#endif
    if (is_undef(v)) return c3fail(ty=='^'?"a vector: (3,-4), 10,E, 20,S or 15,N30E":ty=='#'?"points: (0,0),(2,4),(4,0)":"can't read this value",i);
#ifdef PH_EXT
    if (ty=='@' && u) PT(u==1?"An angle in radians":"An angle, kept as a symbol",txt(c3fs("%s=%p",name.c_str(),&v))); else
#endif
    if (ty=='@'){ const gen r=PHUCM_(k) && (is_integer(v)||v.type==_FRAC||v.type==_DOUBLE_)?gen(c3dbl(c3s(v*cst_pi/180))):c3s(v*cst_pi/180); PT("Degrees to radians",txt(c3fs("%s=%p*pi/180=%p",name.c_str(),&v,&r))); v=r; }
    if (ty=='#'){ // (the times in order)
      const vecteur & q=*v._VECTptr;
      for (size_t j=0;j+1<q.size();++j) if (phsign(c3s(q[j+1][0]-q[j][0]))<=0) return c3fail("the times must increase from point to point",i);
    }
    N.push_back(txt(name)); V.push_back(v);
  }
#ifdef PH_EXT
  for (size_t j=0;j<V.size();++j) if (V[j].type!=_VECT){ // (a field written with the others' letters: 2m*g, their values put in)
    const gen w=c3s(subst(V[j],gen(N),gen(V),false,CTX));
    if (c3p(w)!=c3p(V[j]) && !is_undef(w)){ PT("With the other values",txt(c3p(N[j])+"="+c3p(V[j])+"="+c3p(w))); V[j]=w; }
  }
#endif
  c3dec_=phdecimal_;
  // the plan
  for (const char * l=P.pl;*l;){
    const char * e=strchr(l,'\n');
    const std::string line=e?std::string(l,e):std::string(l);
    l=e?e+1:l+strlen(l);
    if (line[0]=='!'){ PN(phfrom(line,1)); continue; }
#ifdef PH_EXT
#ifndef FLOWCE_C3X
    if (line[0]=='%'){ PD(phfrom(line,1)); continue; }
#endif
    if (line[0]=='<'){ if (!phsignnote(phfrom(line,1))) return c3m_?undef:c3fail("no answer for these values",-1); continue; }
    if (line[0]=='?'){ // (computed only if not typed: else the value typed, said so)
      const size_t t=line.find('~'),eq=line.find('=',t);
      const std::string tn=line.substr(t+1,eq-t-1);
      const int j=phat(txt(tn));
      if (j>=0){ PT(line.substr(1,t-1)+": the value you entered",txt(tn+"="+phshow((*phV_)[j]))); continue; }
    }
#endif
    const size_t t=line.find('~');
    const std::string title=line.substr(line[0]=='?',t-(line[0]=='?'));
    std::string ex=phfrom(line,t+1),shown;
    const size_t t2=ex.find('~');
    if (t2!=std::string::npos){ shown=ex.substr(0,t2); ex=phfrom(ex,t2+1); }
    bool ok=true;
#ifdef FLOWCE_C3X
    if (ex[0]=='&' && ex[1]=='x') ok=cxbuiltin(ex.c_str()+2,title);
#else
    if (ex=="&graph") ok=phgraph();
    else if (ex=="&possible") ok=phpossible();
    else if (ex=="&extaxis") ok=phext();
#endif
#if defined PH_EXT && !defined FLOWCE_C3X
    else if (ex=="&fit") ok=phfit(title);
    else if (ex=="&trials") ok=phtrials();
    else if (ex=="&dir") ok=phdirpic();
#endif
#ifdef FLOWCE_AERO
    else if (ex=="&mt") ok=aemt();
    else if (ex=="&vor") ok=aevor();
    else if (ex=="&vorb") ok=aevorb();
    else if (ex=="&vorq") ok=aevorq();
    else if (ex=="&conv") ok=aeconv();
#endif
    else if (ex[0]=='='){ // shown with the values, nothing computed
      const gen q(phfrom(ex,1),CTX);
      PL(title,txt(phfrom(ex,1)));
#ifdef PH_EXT
      if (is(q,at_equal) && c3p(phput(q))!=c3p(q))
#else
      if (is(q,at_equal))
#endif
        PC(txt(c3p(phput(arg(q,0)))+"="+c3p(phput(arg(q,1)))));
    }
    else {
#ifdef FLOWCE_C3X
      const size_t at=std::string::npos; // (no solve-for lines in the extrema unit's rows)
#else
      const size_t at=ex.rfind('@');
#endif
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
#ifdef FLOWCE_C3X
    if (0){
#else
    if (kind=='v' && phvec2(v)){
#endif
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
#ifdef PH_EXT
    else if (kind=='d'){ // (an angle: radians in the plan, degrees in the answer)
      const gen dg=c3s(v*180/cst_pi);
      PT("In degrees: times 180/pi",txt(c3fs("%s=%w*180/pi=%d",n.c_str(),&v,&dg)));
      std::string ds=num?c3g6(c3dbl(dg),4):c3p(dg);
      head+=n+" = "+ds+" deg"; // (the fonts have no degree sign)
      a=n+"="+ds+"^o";
    }
#endif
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
#ifdef PH_OWN
  { const char * c=phrow(k).cd; if (*c=='#'){ const char * e=strchr(c,'\n'); return string2gen(e?std::string(c+1,e):std::string(c+1),false); } }
#endif
  { const char * c=phrow(k).cd; if (*c=='$'){ const char * e=strchr(c,'\n'); return txt(e?std::string(c+1,e):std::string(c+1)); } }
  for (const char * l=phrow(k).pl;*l;){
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
  const char * c=phrow(k).cd;
  if (*c=='$'){ const char * e=strchr(c,'\n'); return txt(e?std::string(c+1,e):std::string(c+1)); }
  return 0;
}
#ifdef FLOWCE_PH_MOM
#include "steps_ph_concepts.inc" // (the concept cards)
#else
const char * steps_ph_concept(int){ return 0; }
#endif
