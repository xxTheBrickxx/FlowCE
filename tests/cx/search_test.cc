// The question search's ranking on the host (src/focus_cxq.inc, the calculator's code): each query's results, best
// first, as the result list orders them. g++ -I src tests/cx/search_test.cc && ./a.out "query" ... (none: the list)
#include <stdio.h>
#include "../../src/focus_cxq.inc"
static const char * const Q[] = {"find the point on the plane closest to", "find the maximum and minimum values of f subject to",
  "maximize xyz given x+y+z", "find the least squares line through these points", "find the line of best fit",
  "find the absolute max and min on the closed region", "find the extrema on and inside the triangle",
  "use the second derivative test to", "classify each critical point", "find all critical points of",
  "find a critical point where a partial derivative does not exist", "find the dimensions of the box with largest volume",
  "find the distance from a point to a line", "max", "find the max and min", "lagr", "least sq", "crit pts", "2nd deriv test",
  "Subject To", "best fi", "on and ins", "qwzx", "distance", "box", "PRACTICE", 0};
int main(int argc, char ** argv) {
  const int N = sizeof CXI / sizeof CXI[0];
  for (int k = 0; argc > 1 ? k < argc - 1 : Q[k] != 0; ++k) {
    const char * q = argc > 1 ? argv[k + 1] : Q[k];
    char n[CXQ]; int partial;
    cx_norm(q, n, &partial);
    int sc[64], ix[64], m = 0, best = 0;
    for (int i = 0; i < N; ++i) { sc[i] = cx_score(CXI[i], n, partial); if (sc[i] > best) best = sc[i]; }
    for (int i = 0; i < N; ++i) if (sc[i] && sc[i] * 5 >= best * 2) { int j = m++; while (j && sc[ix[j - 1]] < sc[i]) { ix[j] = ix[j - 1]; --j; } ix[j] = i; }
    printf("\"%s\" -> [%s]%s\n", q, n, partial ? " (typing)" : "");
    for (int j = 0; j < m && j < 6; ++j) printf("   %3d  %s  -- %s\n", sc[ix[j]], CXI[ix[j]].name, CXI[ix[j]].clue);
    if (!m) printf("   (no match)\n");
  }
}
