// steps_ae_src.inc - the Aerospace rows as text (PH_SRC[]): phzip.sh compresses them; the host build checks them.
#define AE(id,ax,fl,pl,an,cd) {ax,fl,pl,an,cd},
static const phprob PH_SRC[] = {
#include "steps_ae_rows.inc"
};
#undef AE
