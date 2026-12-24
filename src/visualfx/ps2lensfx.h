#ifndef VISUALFX_PS2LENSFX_H
#define VISUALFX_PS2LENSFX_H

#pragma interface

#include "common.h"
#include "object/lensfx.h"

// The PS2's part. Size 0x33C0.
class cPS2LensFXObjNode : public cLensFXObjNode {
public:
    cPS2LensFXObjNode(const int bucket);
    virtual ~cPS2LensFXObjNode();
    virtual float sampleZBuffer(tLensRect& sampleRect, tLensRect& box, float z);
    // Descriptive name: starts the packet of the lens effects.
    virtual void beginPacket();
    // Descriptive name: sets the view to draw in and clips to its rectangle.
    virtual void setView(tViewInfo* viewInfo);
    // Descriptive name: draws a halo.
    virtual void drawHalo(tLensHalo* halo);
    // Descriptive name: draws the sun.
    virtual void drawSun(tLensSun* sun);
    // Descriptive name: nothing is left to do for a view.
    virtual void endView();
    // Descriptive name: ends the packet of the lens effects.
    virtual void endPacket();

    /* 0x2FE0 */ unsigned long FinishPacket[4]; // makes the GS say when it is done
    /* 0x3000 */ unsigned long ReadPacket[10]; // makes the GS send back a part of the z buffer
    /* 0x3050 */ unsigned char ZSamples[0x300]; // what it sent, 24 bits each
    /* 0x3350 */ unsigned long* Packet;
    /* 0x3354 */ int PacketSize; // in unsigned longs
    /* 0x3360 */ tViewInfo ViewInfo;
};

#endif /* VISUALFX_PS2LENSFX_H */
