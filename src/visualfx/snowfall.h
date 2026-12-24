#ifndef VISUALFX_SNOWFALL_H
#define VISUALFX_SNOWFALL_H

#include "bx/bxobjnode.h"
#include "math/vector.h"

// A box of snow, sent to VU1 as it is (SSX 3 has another layout under this name). Size 0x90.
struct tSnowBoxData {
    /* 0x00 */ int Count;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ t4Vector Seed;
    /* 0x20 */ t4Vector Origin;
    /* 0x30 */ t4Vector AxisX;
    /* 0x40 */ t4Vector AxisY;
    /* 0x50 */ t4Vector AxisZ;
    /* 0x60 */ t4Vector Color;
    /* 0x70 */ t4Vector Unknown70;
    /* 0x80 */ t4Vector Unknown80;
};

// The snow (RTTI name). Size 0x4D0.
class cSnowFallMan : public cBxObjNode {
public:
    cSnowFallMan(int bucket);
    virtual void update();
    virtual void render();
    // Descriptive name: Sets up the eight cells of the snowfall.
    void initCells();
    // Descriptive name: Sets the alpha of the snowfall.
    void setAlpha(float alpha);
    // Descriptive name: Sets the density of the snowfall.
    void setDensity(float density);
    // Descriptive name: Sets the size of a snowfall cell.
    void setCellSize(float size);
    // Descriptive name: Sets the near and far range of the snowfall.
    void setRange(float first, float second);
    // Descriptive name: Sets the velocity of the snowfall.
    void setVelocity(const t4Vector& velocity);
    // Descriptive name: keeps the snow's offset within two boxes.
    void wrapOffset();
    // Descriptive name: draws one box of snow.
    void drawBox(const t4Vector& corner, tSnowBoxData* cell);
    // Descriptive name: draws the boxes of snow that are in view, an eighth of the cube at a time.
    void drawBoxes(const t4Vector& centre, int x, int y, int z, int depth, int inside);

    /* 0x010 */ tSnowBoxData Cells[2][2][2];
    /* 0x490 */ t4Vector Offset;
    /* 0x4A0 */ t4Vector Velocity;
    /* 0x4B0 */ float Alpha;
    /* 0x4B4 */ float Density;
    /* 0x4B8 */ float CellSize;
    /* 0x4BC */ float Unknown4BC;
    /* 0x4C0 */ float Unknown4C0;
};

#endif /* VISUALFX_SNOWFALL_H */
