// steps_cx_ids.h - the Calc 3 extrema rows' ids (0-based, steps_cx_rows.inc's order): focus_menu.cc's lists use them.
#define CX(id,ax,fl,pl,an,cd) id,
enum cx_row_id {
#include "steps_cx_rows.inc"
CX_N_ };
#undef CX
#undef QH
