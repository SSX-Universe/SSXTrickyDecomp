// Descriptive file name (the real one isn't known).
#ifndef RENDER_LINEBUILDER_H
#define RENDER_LINEBUILDER_H

#pragma interface

#include "common.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"

// Writes GS line primitives into a packet (SSX 3's class and names; size 0x10 here).
//
// SSX 3 closes a strip in a member of its own, CloseStrip. All inline members of this class are emitted out of line and
// retail has no CloseStrip among them, so the code is written out twice here.
class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet)
    {
        mppPacket = &packet;
        DMATag = 0;
        CurrentPrim = 0;
    }

    // Closes the packet and queues it with the current draw state.
    ~cLineBuilder()
    {
        if (DMATag != 0) {
            if (CurrentPrim != 0) {
                // Pad the packet to a quadword and write the open strip's tags (its vertex count in the GIF tag).
                if (StripLen & 1) {
                    *(*mppPacket)++ = 0;
                }
                *CurrentPrim++ = 0x1400000000000001;
                *CurrentPrim++ = 0;
                *CurrentPrim++ = 0x4A;
                *CurrentPrim++ = 0;
                *CurrentPrim++ = static_cast<unsigned long>(StripLen | 0x8000) | 0x3400000000000000;
                *CurrentPrim++ = 0x521;
            }
            unsigned long* header = DMATag;
            unsigned long* end = *mppPacket;
            *mppPacket += 2;
            int qwc = (end - header) / 2;
            header[0] = (qwc - 1) | 0x10000000;
            header[1] = 0;
            header[2] = 0;
            header[3] = static_cast<unsigned long>(static_cast<unsigned int>(qwc - 2) | 0x50000000) << 32;
            D_00337C58->Unknown724->AddDMAToWorld(DMATag, end, false);
        }
    }

    // RGBAQ, ST and XYZ for one vertex (pos.W is Q).
    void AddVertex(const tBxVertex& vertex, const t4Vector& pos)
    {
        union {
            float f;
            int i;
        } q, us, ut;
        q.f = pos.Vector.W;
        *(*mppPacket)++ = vertex.R | static_cast<unsigned long>(vertex.G) << 8 |
                          static_cast<unsigned long>(vertex.B) << 16 | static_cast<unsigned long>(vertex.A) << 24 |
                          static_cast<unsigned long>(q.i) << 32;
        us.f = vertex.U * pos.Vector.W;
        ut.f = vertex.V * pos.Vector.W;
        *(*mppPacket)++ = static_cast<unsigned long>(us.i) | (static_cast<unsigned long>(ut.i) << 32);
        *(*mppPacket)++ = static_cast<int>(pos.Vector.X) |
                          static_cast<unsigned long>(static_cast<int>(pos.Vector.Y)) << 16 |
                          static_cast<unsigned long>(static_cast<int>(pos.Vector.Z * pos.Vector.W)) << 32;
        StripLen++;
    }

    void BeginStrip(const tBxVertex& vertex, const t4Vector& pos)
    {
        if (DMATag == 0) {
            DMATag = *mppPacket;
            *mppPacket += 4;
        } else if (CurrentPrim != 0) {
            // Pad the packet to a quadword and write the open strip's tags (its vertex count in the GIF tag).
            if (StripLen & 1) {
                *(*mppPacket)++ = 0;
            }
            *CurrentPrim++ = 0x1400000000000001;
            *CurrentPrim++ = 0;
            *CurrentPrim++ = 0x4A;
            *CurrentPrim++ = 0;
            *CurrentPrim++ = static_cast<unsigned long>(StripLen | 0x8000) | 0x3400000000000000;
            *CurrentPrim++ = 0x521;
        }
        CurrentPrim = *mppPacket;
        StripLen = 0;
        *mppPacket += 6;
        AddVertex(vertex, pos);
    }

    /* 0x0 */ unsigned long** mppPacket;
    /* 0x4 */ unsigned long* DMATag;      // the packet's header, reserved by the first strip
    /* 0x8 */ unsigned long* CurrentPrim; // the open strip's tag
    /* 0xC */ int StripLen;               // the open strip's vertex count
};

#endif /* RENDER_LINEBUILDER_H */
