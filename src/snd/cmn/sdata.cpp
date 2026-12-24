// The sound library's state, in a file without code: the PSP build's debug info has sdata.c with this one variable
// (doc/evidence/data_only_units.md).
#include "common.h"
#include "snd_internal.h"

SNDGLOBALSTATE sndgs = { { { 0 } } };
