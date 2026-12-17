// steps_cx_src.inc - the Calc 3 extrema rows as text (PH_SRC[]): phzip.sh compresses them; the host build checks them.
#define CX(id,ax,fl,pl,an,cd) {ax,fl,pl,an,cd},
static const phprob PH_SRC[] = {
#include "steps_cx_rows.inc"
};
#undef CX
#undef QH
