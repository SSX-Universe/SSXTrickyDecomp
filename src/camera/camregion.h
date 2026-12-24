#ifndef CAMERA_CAMREGION_H
#define CAMERA_CAMREGION_H

#include "camera/camera.h"

// The regions of the course that have cameras of their own. Descriptive file name.
// A region of the camera file (unnamed): the cameras for its ways in, and which riders it takes.
struct tCamRegionData : tCamData {
    /* 0x120 */ char Unknown120[15];
    /* 0x12F */ char Unknown12F[15];
    /* 0x13E */ char Unknown13E[15];
    /* 0x150 */ float Unknown150; // the radius of the region
    /* 0x154 */ int Unknown154;   // an index into cBxCamera's targets
    /* 0x158 */ int Unknown158;
    /* 0x15C */ int Unknown15C;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ int Unknown164;
    /* 0x168 */ int Unknown168;
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ short Unknown170;
    /* 0x172 */ short Unknown172;
    /* 0x174 */ int Unknown174;   // whether the region is a cylinder; a sphere if not
    /* 0x178 */ float Unknown178; // its length
    /* 0x17C */ float Unknown17C; // its turn about z
    /* 0x180 */ float Unknown180; // and about y
    /* 0x184 */ int Unknown184;   // whether the target has to be in the state isInState looks at first
    /* 0x188 */ float Unknown188; // how far the target has to be from its rider's Unknown57B0.Unknown10 then
    /* 0x18C */ int Unknown18C;   // whether the target's rider has to be in state 5 or 6
    /* 0x190 */ int Unknown190;   // the stage area the position is relative to (stageAreaToWorld's which), 0 for none
};

// The class whose vtable is at 0x00381B20 (RTTI name).
class CamRegion : public cOfflineObject {
public:
    CamRegion(const char* name);
    CamRegion(tCamRegionData* data) { Data = data; }
    // Descriptive names. Retail's cBxCamera::update turns these three into a bool and compares it with 1, which
    // is an inline that returns bool compared with true.
    bool isUnknown164() { return Data->Unknown164; }
    bool isUnknown168() { return Data->Unknown168; }
    bool isUnknown16C() { return Data->Unknown16C; }
    // Descriptive name: whether the region's target is in the state the region is for.
    int isInState(tCamTarget* targets);
    // Descriptive name: whether the region's target is inside it, and in the state it is for.
    int isInside(tCamTarget* targets);
    // Descriptive name: whether the target has come into the region, has left it or is inside, by the kind asked for.
    int check(tCamTarget* targets, tCamTarget* others, int kind);
    void func_00171ED8();

    /* 0x4 */ tCamRegionData* Data;
};

#endif /* CAMERA_CAMREGION_H */
