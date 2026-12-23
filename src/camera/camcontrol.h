#ifndef CAMERA_CAMCONTROL_H
#define CAMERA_CAMCONTROL_H

#include "ai/ai.h"
#include "bx/appman.h"

// The camera control node (RTTI name). Only what decompiled code uses is declared.
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
    virtual void update();
    virtual void func_0017DF00();
};

// The camera data files cCamControl loads (the three globals D_00336688/90/98 each hold a loaded file).
extern void* D_00336688;
extern void* D_00336690;
extern void* D_00336698;
// The four values and the rider of the replay camera (unnamed): read them, set them, and step one of them.
void func_00178680(int); // the argument is not read; both calls (in func_001EB6D0) pass 1
void func_001785C0(int a, int b);
void func_00174C30();
int func_001786C0(); // the kind of view the camera shows
void func_00178968(float* a, float* b, float* c, float* d, int* rider);
void func_00178A28(float a, float b, float c, float d, int rider, int update);
void func_00178BE8(int command, float scale);

void func_00179068(void** file);
void func_0016E4C0(void** dest, const char* path);

#endif /* CAMERA_CAMCONTROL_H */
