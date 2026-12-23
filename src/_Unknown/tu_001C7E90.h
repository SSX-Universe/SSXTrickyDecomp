#ifndef UNKNOWN_TU_001C7E90_H
#define UNKNOWN_TU_001C7E90_H

#include "math/matrix.h"
#include "math/vector.h"

// The rider's shadow (unnamed; cBoarderRender allocates it as "BoaderShadow"), with a frame texture of its own. Size 0x180.
class cUnknown1C8C38 {
public:
    cUnknown1C8C38();
    void func_001C7E90(const t3vect& position, const t4vect& up, const t3vect& light, const t4Matrix* bones,
                       const t4Matrix* board);
    void func_001C8BC8(); // queues it with the graphics manager's patch manager
    void func_001C8C70(); // makes its texture if it has none

    /* 0x000 */ char Unknown000[0xC];
    /* 0x00C */ t3Vector Position;
    /* 0x018 */ char Unknown018[0x78];
    /* 0x090 */ t4Matrix Unknown090;
    /* 0x0D0 */ t4Matrix Unknown0D0;
    /* 0x110 */ char Unknown110[0x60];
    /* 0x170 */ int Texture; // -1 until it is made
    /* 0x174 */ int TextureWidth;
    /* 0x178 */ int TextureHeight;
    /* 0x17C */ char Unknown17C[4];
};

#endif /* UNKNOWN_TU_001C7E90_H */
