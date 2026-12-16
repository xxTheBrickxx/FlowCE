// steps_ae_ids.h - the Aerospace rows' ids (0-based, steps_ae_rows.inc's order): focus_menu.cc's lists use them.
#define AE(id,ax,fl,pl,an,cd) id,
enum ae_row_id {
#include "steps_ae_rows.inc"
AE_N_ };
#undef AE
