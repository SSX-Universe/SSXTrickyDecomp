#ifndef UNKNOWN_TU_001EA408_H
#define UNKNOWN_TU_001EA408_H

#pragma interface

#include "common.h"
#include "object/lensfx.h"

// The PS2's part (RTTI name). Size 0x33C0.
class cPS2LensFXObjNode : public cLensFXObjNode {
public:
    cPS2LensFXObjNode(const int bucket);
    virtual ~cPS2LensFXObjNode();
    virtual float sampleZBuffer(tLensRect& sampleRect, tLensRect& box, float z);
    virtual void func_001EA990(); // starts the packet
    virtual void func_001EAA68(tViewInfo* viewInfo); // sets the view and its scissor rectangle
    virtual void func_001EAB90(tLensHalo* halo);
    virtual void func_001EB0A8(tLensSun* sun);
    virtual void func_001EAB88();
    virtual void func_001EAA40(); // ends the packet

    /* 0x2FE0 */ unsigned long Unknown2FE0[4]; // GIF packet: FINISH
    /* 0x3000 */ unsigned long Unknown3000[10]; // GIF packet: the local-to-host transfer of the z rectangle
    /* 0x3050 */ unsigned char Unknown3050[0x300]; // the z samples read back (24 bits each)
    /* 0x3350 */ unsigned long* Packet;
    /* 0x3354 */ int PacketSize; // in unsigned longs
    /* 0x3360 */ tViewInfo ViewInfo;
};

#endif /* UNKNOWN_TU_001EA408_H */
