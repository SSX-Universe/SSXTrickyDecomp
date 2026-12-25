#ifndef VISUALFX_SNOWFALL_H
#define VISUALFX_SNOWFALL_H

#include "bx/bxobjnode.h"
#include "math/vector.h"

// Descriptive name: how many boxes a cSnowFallMan has.
enum { kNumSnowBoxes = 2 * 2 * 2 };

// A box of snow, sent to VU1 as it is (SSX 3's name, for another layout). Size 0x90.
struct tSnowBoxData {
    /* 0x00 */ int Count; // of the flakes
    // Descriptive names: cSnowFallMan's range as RangeBase + r * RangeScale, which goes from its first end to its
    // second as r goes from 1 to 2, like the seeds.
    /* 0x04 */ float RangeBase;
    /* 0x08 */ float RangeScale;
    /* 0x10 */ t4Vector Seed; // each from 1 to 2
    /* 0x20 */ t4Vector Origin;
    /* 0x30 */ t4Vector AxisX;
    /* 0x40 */ t4Vector AxisY;
    /* 0x50 */ t4Vector AxisZ;
    /* 0x60 */ t4Vector Color;
    /* 0x70 */ t4Vector Unknown70; // always (0, 0, 0, 0)
    /* 0x80 */ t4Vector Unknown80; // always (1, 1, 0, 0)
};

// The falling snow: eight boxes of flakes, repeated in all directions around the view (RTTI name). Size 0x4D0.
class cSnowFallMan : public cBxObjNode {
public:
    cSnowFallMan(int bucket);
    virtual void update();
    virtual void render();
    // Descriptive name: sets up the boxes.
    void initCells();
    // Descriptive name: sets how opaque the snow is, from 0 to 1.
    void setAlpha(float alpha);
    // Descriptive name: sets the flakes per million cubic units.
    void setDensity(float density);
    // Descriptive name: sets the length of a box's edge.
    void setCellSize(float size);
    // Descriptive name: sets the two ends of a range whose meaning is in the VU1 program.
    void setRange(float first, float second);
    // Descriptive name: sets how far the snow moves in a second.
    void setVelocity(const t4Vector& velocity);
    // Descriptive name: keeps the snow's offset within two boxes.
    void wrapOffset();
    // Descriptive name: draws one box of snow.
    void drawBox(const t4Vector& corner, tSnowBoxData* cell);
    // Descriptive name: draws the boxes of snow that are in view, an eighth of the cube at a time.
    void drawBoxes(const t4Vector& centre, int x, int y, int z, int depth, int inside);

    /* 0x010 */ tSnowBoxData Cells[2][2][2]; // kNumSnowBoxes
    /* 0x490 */ t4Vector Offset;
    /* 0x4A0 */ t4Vector Velocity;
    /* 0x4B0 */ float Alpha;
    /* 0x4B4 */ float Density;
    /* 0x4B8 */ float CellSize;
    /* 0x4BC */ float RangeFirst; // descriptive names, see setRange
    /* 0x4C0 */ float RangeSecond;
};

#endif /* VISUALFX_SNOWFALL_H */
