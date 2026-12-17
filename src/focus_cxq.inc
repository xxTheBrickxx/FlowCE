// focus_cxq.inc - the question search's scoring (focus_catalog.cc's question mode, FLOWCE_C3X; no screen: tests/cx/
// search_test.cc runs it on the host). cx_norm: the query as the index's words (lowercase, letters and digits, plurals
// cut, abbreviations spelled out); cx_score: an entry's score for it (0: no match).
#include <string.h>
#include "focus_cxidx.h"

enum { CXQ = 128 };
static int cx_alnum(char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); }
// a word (w, n chars) as the index writes it: out (its length); abbreviations first, then plurals
static int cx_word(const char * w, int n, char * out) {
  static const char * const AB[] = { // short form, its words
    "min", "minimum", "mins", "minimum", "minima", "minimum", "max", "maximum", "maxs", "maximum", "maxes", "maximum",
    "maxima", "maximum", "pt", "point", "pts", "point", "crit", "critical", "cp", "critical point", "cps", "critical point",
    "2nd", "second", "deriv", "derivative", "derivs", "derivative", "lsq", "least square", "ls", "least square",
    "eq", "equation", "eqn", "equation", "eqns", "equation", "dims", "dimension", "dim", "dimension", "dist", "distance",
    "abs", "absolute", "opt", "optimization", "optimise", "optimize", "maximise", "maximize", "minimise", "minimize",
    "extrema", "extreme", "extremum", "extreme", "extremes", "extreme", "lagranges", "lagrange", "vol", "volume",
    "max/min", "maximum minimum", "rel", "relative", "loc", "local", "pdes", "partial", "partials", "partial",
    "vertices", "vertex", "matrices", "matrix", "radii", "radius", "lambda", "lambda", "sq", "square", "pos", "positive", "does", "does", "has", "has", "was", "was", "gives", "give", 0};
  for (int i = 0; AB[i]; i += 2)
    if ((int)strlen(AB[i]) == n && !strncmp(AB[i], w, n)) { strcpy(out, AB[i + 1]); return (int)strlen(out); }
  memcpy(out, w, n); out[n] = 0;
  if (n > 3 && w[n - 1] == 's' && w[n - 2] != 's' && w[n - 2] != 'u' && w[n - 2] != 'i') {
    if (n > 4 && !strncmp(w + n - 3, "ies", 3)) { out[n - 3] = 'y'; out[n - 2] = 0; return n - 2; }
    if (n > 4 && !strncmp(w + n - 3, "xes", 3)) { out[n - 2] = 0; return n - 2; }
    out[n - 1] = 0; return n - 1;
  }
  return n;
}
// q (as typed) in out (size CXQ): words with one space between, as the index's. partial: the last word is still being
// typed (no space after it)
static __attribute__((noinline)) int cx_norm(const char * q, char * out, int * partial) {
  int o = 0;
  const char * p = q;
  *partial = 0;
  while (*p) {
    char w[24]; int n = 0;
    while (*p && !cx_alnum(*p >= 'A' && *p <= 'Z' ? (char)(*p + 32) : *p)) ++p;
    while (*p && n < 23) {
      char c = *p >= 'A' && *p <= 'Z' ? (char)(*p + 32) : *p;
      if (!cx_alnum(c) && !(c == '/' && n)) break;
      w[n++] = c; ++p;
    }
    while (*p && cx_alnum(*p)) ++p; // (a word past 23 chars: cut)
    if (!n) break;
    char nw[32];
    const int m = cx_word(w, n, nw);
    if (o + m + 2 >= CXQ) break;
    if (o) out[o++] = ' ';
    memcpy(out + o, nw, m); o += m;
    *partial = !*p;
  }
  out[o] = 0;
  return o;
}
static int cx_stop(const char * w, int n) { // a word that says nothing about the question's kind
  static const char * const S = " a an the of to on in and or for is are be by with at from it its this that these those each all"
                                " find use using what where which when how do does f g h x y z let if then as can i we you value of ";
  if (n == 1) return 1;
  for (const char * p = S; (p = strstr(p, " ")); ++p)
    if (!strncmp(p + 1, w, n) && p[1 + n] == ' ') return 1;
  return 0;
}
// word w (n chars) among the entry's words: its best weight (exact: 4 or 8 for a '!' word; the start of one: half)
static __attribute__((noinline)) int cx_wscore(const char * words, const char * w, int n, int last) {
  int best = 0;
  for (const char * p = words; *p; ) {
    while (*p == ' ') ++p;
    if (!*p) break;
    const char * b = p;
    while (*p && *p != ' ') ++p;
    int l = (int)(p - b), bang = l && b[l - 1] == '!';
    if (bang) --l;
    const int wt = bang ? 8 : 4;
    int s = 0;
    if (l == n && !strncmp(b, w, n)) s = wt;
    else if (n < l && !strncmp(b, w, n) && (n >= 3 || last)) s = wt / 2; // (the word being typed: from its first letter)
    else if (l >= 5 && n > l && !strncmp(b, w, l)) s = wt / 2; // (the query's word longer: optimization, optim)
    if (s > best) best = s;
  }
  return best;
}
// the entry's score for the normalized query q (partial: its last word not finished)
static __attribute__((noinline)) int cx_score(const cx_entry & e, const char * q, int partial) {
  int sc = 0, words = 0, hit = 0;
  // the words: each one that means something, at its best
  for (const char * p = q; *p; ) {
    const char * b = p;
    while (*p && *p != ' ') ++p;
    const int n = (int)(p - b), last = !*p && partial;
    if (*p) ++p;
    if (cx_stop(b, n) && !last) continue;
    ++words;
    const int s = cx_wscore(e.words, b, n, last) + (cx_wscore(e.name, b, n, last) ? 1 : 0);
    if (s) ++hit;
    sc += s;
  }
  // the phrases: in the query (as whole words), or the query's end the beginning of one (still typing)
  char ph[96];
  for (const char * p = e.phrases; p && *p; ) {
    const char * b = p;
    while (*p && *p != '|') ++p;
    int l = (int)(p - b);
    if (*p) ++p;
    if (l <= 0 || l > 94) continue;
    ph[0] = ' '; memcpy(ph + 1, b, l); ph[l + 1] = ' '; ph[l + 2] = 0;
    const int ql = (int)strlen(q);
    char qs[CXQ + 2];
    qs[0] = ' '; memcpy(qs + 1, q, ql); qs[ql + 1] = ' '; qs[ql + 2] = 0;
    if (strstr(qs, ph)) { sc += 6 + 2 * l / 3; continue; } // (a longer phrase: more specific)
    for (int j = 0; j < ql; ++j) // the query's end, from a word's start, begins the phrase
      if ((j == 0 || q[j - 1] == ' ') && ql - j >= 5 && ql - j < l && !strncmp(b, q + j, ql - j) && (partial || b[ql - j] == ' ')) {
        sc += 3 + (ql - j) / 3;
        break;
      }
  }
  if (words && !hit && sc) sc /= 2; // (only a phrase's beginning)
  return sc > 250 ? 250 : sc;
}
