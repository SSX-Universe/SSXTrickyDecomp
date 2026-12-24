// Descriptive file name (the real one isn't known).
#ifndef UI_OVERLAYDEFAULTS_H
#define UI_OVERLAYDEFAULTS_H

#include "ui/overlayrecord.h"

// Descriptive name: a default overlay record that every file including this header gets its own copy of.
// Include it only under #ifdef SKIP_ASM, and only where doc/decomp_workflow.md says.
static tOverlayPicture DefaultOverlayPicture;

#endif /* UI_OVERLAYDEFAULTS_H */
