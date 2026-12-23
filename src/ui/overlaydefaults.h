// Descriptive file name (the real one isn't known).
#ifndef UI_OVERLAYDEFAULTS_H
#define UI_OVERLAYDEFAULTS_H

#include "ui/overlayrecord.h"

// A default overlay record that every file including this header gets its own copy of. The evidence is in the retail
// executable's table of static initialisers (0x0034869C, 137 entries, one per file that has any): 114 of them build
// the three colours of ui/overlaycolours.h from the same constants, and those of 0xA4 bytes build this record as
// well. The two are separate headers because some files build the record first (0x0017C1D8), some the colours
// (0x00181908), some only the colours (0x00221428) and some only the record (0x001843A8). The copies' order in .bss
// is the reverse of their declaration.
//
// Include this only under #ifdef SKIP_ASM, in files whose static initialiser stores these constants: it adds an
// initialiser to every file that includes it.
static tOverlayRecord DefaultOverlayRecord; // descriptive name

#endif /* UI_OVERLAYDEFAULTS_H */
