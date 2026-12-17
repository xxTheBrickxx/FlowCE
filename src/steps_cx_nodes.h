// steps_cx_nodes.h - the Calc 3 extrema unit's lists (focus_menu.cc's C3N nodes), shared with the question search
// (focus_catalog.cc, focus_cxidx.h). A search result is a row id (steps_cx_ids.h, >= 0) or a list: -1 - its node.
#ifndef STEPS_CX_NODES_H
#define STEPS_CX_NODES_H
enum { XN_HOME, XN_LAG, XN_LSQ, XN_ABS, XN_LOC, XN_OPT, XN_CRIT, XN_GEO, XN_PRAC,
       XN_Q1, XN_Q2, XN_Q3, XN_Q4, XN_Q5, XN_Q6, XN_Q7, XN_Q8, XN_Q9, XN_TOOLS };
enum { CX_QCODE = -90,   // the home list's "Search a question" row (C3T)
       CX_QKEY = 1000,   // run_keys: open the search (0 in a quiz list, or that row)
       CX_NONE = -32768 }; // focus_qsearch: nothing chosen
int focus_qsearch(char * q, int qsize); // the search screen: the target chosen, CX_NONE if none; q kept (in, out)
#endif
