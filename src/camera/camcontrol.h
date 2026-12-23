#ifndef CAMERA_CAMCONTROL_H
#define CAMERA_CAMCONTROL_H

#include "ai/ai.h"

// The camera control node (RTTI name). Only what decompiled code uses is declared.
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
};

// The camera data files cCamControl loads (the three globals D_00336688/90/98 each hold a loaded file).
extern void* D_00336688;
extern void* D_00336690;
extern void* D_00336698;
void func_00179068(void** file);
void func_0016E4C0(void** dest, const char* path);

#endif /* CAMERA_CAMCONTROL_H */
