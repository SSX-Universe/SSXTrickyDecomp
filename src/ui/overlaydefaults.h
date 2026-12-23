// Descriptive file name (the real one isn't known).
#ifndef UI_OVERLAYDEFAULTS_H
#define UI_OVERLAYDEFAULTS_H

#include "ui/overlayrecord.h"

// A default overlay record that every file including this header gets its own copy of. The retail executable shows it
// in the files' static initialisers (_GLOBAL_$I$...; the table of them is at 0x003486BC): over 100 of them build
// this record and the three colours of ui/overlaycolours.h from the same constants. The two are separate headers
// because some files build the record first (0x0017C1D8) and others the colours (0x00181908), and
// main/loadscreens (0x001843A8) builds the record alone. The copies' order in .bss is the reverse of their
// declaration.
//
// Include this only under #ifdef SKIP_ASM, in files whose static initialiser has these constants: it adds an
// initialiser to every file that includes it.
static tOverlayRecord DefaultOverlayRecord; // descriptive name

#endif /* UI_OVERLAYDEFAULTS_H */
