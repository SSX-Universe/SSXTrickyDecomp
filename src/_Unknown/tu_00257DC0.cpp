#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00257DC0.h"
#include "_Unknown/tu_00198810.h"
#include "ai/ai.h"
#include "ai/boarderhandler.h"
#include "intersect/worldline.h"
#include "main/courseresolve_ps2.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "render/ps2graphicsman.h"
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_00257DC0__12cAIUnknown28);
#ifdef SKIP_ASM
void cAIUnknown28::func_00257DC0()
{
    t3vect colour;
    for (int i = 0; i < 13; i++) {
        Configs[i].Unknown00 = 0;
        Configs[i].Unknown04 = 248;
        Configs[i].Unknown08 = 125;
        Configs[i].Unknown0C = 23;
        Configs[i].Unknown10 = 0.37f;
        Configs[i].Unknown14 = 10000.0f;
        Configs[i].Unknown18 = 248;
        Configs[i].Unknown1C = 103;
        Configs[i].Unknown20 = 28;
        Configs[i].Unknown24 = 0.45f;
        Configs[i].Unknown28 = 153.0f;
        Configs[i].Unknown2C = 0.0f;
        Configs[i].Unknown30 = 33000.0f;
        Configs[i].Unknown34 = 1.739f;
        Configs[i].Unknown38 = 1.137f;
        Configs[i].Unknown3C = 0.151f;
        Configs[i].Unknown40 = 0.296f;
        Configs[i].Unknown44 = 0.525f;
        Configs[i].Unknown48[0] = 0;
        Configs[i].Unknown48[1] = 0;
        Configs[i].Unknown48[2] = 0;
        Configs[i].Unknown54 = 0.0f;
        Configs[i].Unknown58 = 10.0f;
        Configs[i].Unknown5C = 10000.0f;
        Configs[i].Unknown60 = 30000.0f;
        Configs[i].Unknown64 = 20000.0f;
        Configs[i].Unknown68 = 1;
        Configs[i].Unknown6C = 28000.0f;
        Configs[i].Unknown70 = 3;
        Configs[i].Unknown74 = 17000.0f;
        Configs[i].Unknown78 = 2;
        Configs[i].Unknown7C = 0;
        Configs[i].Unknown80 = 0.0f;
        colour.Vector.X = 1.0f;
        colour.Vector.Y = 1.0f;
        colour.Vector.Z = 1.0f;
        Configs[i].Unknown84 = colour;
        Configs[i].Unknown90 = 1.991f;
    }

    Configs[1].Unknown00 = 0;
    Configs[1].Unknown04 = 56;
    Configs[1].Unknown08 = 48;
    Configs[1].Unknown0C = 255;
    Configs[1].Unknown10 = 0.14392857f;
    Configs[1].Unknown14 = 11440.393f;
    Configs[1].Unknown18 = 65;
    Configs[1].Unknown1C = 78;
    Configs[1].Unknown20 = 254;
    Configs[1].Unknown24 = 0.46683717f;
    Configs[1].Unknown28 = 63.46582f;
    Configs[1].Unknown2C = 13.016213f;
    Configs[1].Unknown30 = 40134.617f;
    Configs[1].Unknown34 = 3.009728f;
    Configs[1].Unknown38 = 0.5672372f;
    Configs[1].Unknown3C = 0.04598931f;
    Configs[1].Unknown40 = 0.25927883f;
    Configs[1].Unknown44 = 0.818806f;
    Configs[1].Unknown48[0] = 7;
    Configs[1].Unknown48[1] = 0;
    Configs[1].Unknown48[2] = 38;
    Configs[1].Unknown54 = 1.0f;
    Configs[1].Unknown58 = 10.012498f;
    Configs[1].Unknown5C = 20000.0f;
    Configs[1].Unknown60 = 29001.135f;
    Configs[1].Unknown64 = 18006.082f;
    Configs[1].Unknown68 = 1;
    Configs[1].Unknown6C = 26000.428f;
    Configs[1].Unknown70 = 3;
    Configs[1].Unknown74 = 15003.548f;
    Configs[1].Unknown78 = 3;
    Configs[1].Unknown7C = 0;
    Configs[1].Unknown80 = 0.42827866f;
    colour.Vector.X = 0.0f;
    colour.Vector.Y = 0.0f;
    colour.Vector.Z = 0.3449f;
    Configs[1].Unknown84 = colour;
    Configs[1].Unknown90 = 1.7048194f;

    Configs[3].Unknown00 = 1;
    Configs[3].Unknown04 = 248;
    Configs[3].Unknown08 = 125;
    Configs[3].Unknown0C = 23;
    Configs[3].Unknown10 = 0.7054503f;
    Configs[3].Unknown14 = 9022.335f;
    Configs[3].Unknown18 = 153;
    Configs[3].Unknown1C = 110;
    Configs[3].Unknown20 = 10;
    Configs[3].Unknown24 = 0.72134733f;
    Configs[3].Unknown28 = 25.077047f;
    Configs[3].Unknown2C = 2.4873397f;
    Configs[3].Unknown30 = 31363.266f;
    Configs[3].Unknown34 = 1.739f;
    Configs[3].Unknown38 = 1.137f;
    Configs[3].Unknown3C = 0.151f;
    Configs[3].Unknown40 = 0.296f;
    Configs[3].Unknown44 = 0.525f;
    Configs[3].Unknown48[0] = 47;
    Configs[3].Unknown48[1] = 39;
    Configs[3].Unknown48[2] = 126;
    Configs[3].Unknown54 = 0.0f;
    Configs[3].Unknown58 = 10.0f;
    Configs[3].Unknown5C = 10000.0f;
    Configs[3].Unknown60 = 26030.574f;
    Configs[3].Unknown64 = 18043.135f;
    Configs[3].Unknown68 = 1;
    Configs[3].Unknown6C = 23013.662f;
    Configs[3].Unknown70 = 3;
    Configs[3].Unknown74 = 15054.596f;
    Configs[3].Unknown78 = 3;
    Configs[3].Unknown7C = 0;
    Configs[3].Unknown80 = 1.0f;
    colour.Vector.X = 0.4605f;
    colour.Vector.Y = 0.3207f;
    colour.Vector.Z = 0.2789f;
    Configs[3].Unknown84 = colour;
    Configs[3].Unknown90 = 1.991f;

    Configs[6].Unknown00 = 1;
    Configs[6].Unknown04 = 130;
    Configs[6].Unknown08 = 155;
    Configs[6].Unknown0C = 23;
    Configs[6].Unknown10 = 0.37f;
    Configs[6].Unknown14 = 10000.0f;
    Configs[6].Unknown18 = 225;
    Configs[6].Unknown1C = 110;
    Configs[6].Unknown20 = 28;
    Configs[6].Unknown24 = 0.5511907f;
    Configs[6].Unknown28 = 110.16252f;
    Configs[6].Unknown2C = 0.045f;
    Configs[6].Unknown30 = 23167.068f;
    Configs[6].Unknown34 = 1.739f;
    Configs[6].Unknown38 = 1.137f;
    Configs[6].Unknown3C = 0.151f;
    Configs[6].Unknown40 = 0.296f;
    Configs[6].Unknown44 = 0.525f;
    Configs[6].Unknown48[0] = 0;
    Configs[6].Unknown48[1] = 0;
    Configs[6].Unknown48[2] = 0;
    Configs[6].Unknown54 = 0.0f;
    Configs[6].Unknown58 = 10.0f;
    Configs[6].Unknown5C = 10000.0f;
    Configs[6].Unknown60 = 49548.52f;
    Configs[6].Unknown64 = 20001.838f;
    Configs[6].Unknown68 = 1;
    Configs[6].Unknown6C = 44086.223f;
    Configs[6].Unknown70 = 3;
    Configs[6].Unknown74 = 17000.0f;
    Configs[6].Unknown78 = 3;
    Configs[6].Unknown7C = 1;
    Configs[6].Unknown80 = 1.0f;
    colour.Vector.X = 0.2066f;
    colour.Vector.Y = 0.2055f;
    colour.Vector.Z = 0.3488f;
    Configs[6].Unknown84 = colour;
    Configs[6].Unknown90 = 1.991f;

    Configs[8].Unknown00 = 0;
    Configs[8].Unknown04 = 0;
    Configs[8].Unknown08 = 13;
    Configs[8].Unknown0C = 53;
    Configs[8].Unknown10 = 0.37f;
    Configs[8].Unknown14 = 15514.3115f;
    Configs[8].Unknown18 = 21;
    Configs[8].Unknown1C = 33;
    Configs[8].Unknown20 = 59;
    Configs[8].Unknown24 = 0.34002018f;
    Configs[8].Unknown28 = 269.4479f;
    Configs[8].Unknown2C = 0.0f;
    Configs[8].Unknown30 = 12528.352f;
    Configs[8].Unknown34 = 1.739f;
    Configs[8].Unknown38 = 1.137f;
    Configs[8].Unknown3C = 0.151f;
    Configs[8].Unknown40 = 0.296f;
    Configs[8].Unknown44 = 0.525f;
    Configs[8].Unknown48[0] = 6;
    Configs[8].Unknown48[1] = 22;
    Configs[8].Unknown48[2] = 98;
    Configs[8].Unknown54 = 0.0f;
    Configs[8].Unknown58 = 10.0f;
    Configs[8].Unknown5C = 10000.0f;
    Configs[8].Unknown60 = 30000.0f;
    Configs[8].Unknown64 = 20005.87f;
    Configs[8].Unknown68 = 1;
    Configs[8].Unknown6C = 27027.951f;
    Configs[8].Unknown70 = 3;
    Configs[8].Unknown74 = 17000.0f;
    Configs[8].Unknown78 = 3;
    Configs[8].Unknown7C = 0;
    Configs[8].Unknown80 = 0.0f;
    colour.Vector.X = 1.0f;
    colour.Vector.Y = 1.0f;
    colour.Vector.Z = 1.0f;
    Configs[8].Unknown84 = colour;
    Configs[8].Unknown90 = 1.991f;

    Configs[2].Unknown00 = 1;
    Configs[2].Unknown04 = 235;
    Configs[2].Unknown08 = 97;
    Configs[2].Unknown0C = 255;
    Configs[2].Unknown10 = 0.17093688f;
    Configs[2].Unknown14 = 3390.8699f;
    Configs[2].Unknown18 = 116;
    Configs[2].Unknown1C = 83;
    Configs[2].Unknown20 = 255;
    Configs[2].Unknown24 = 0.3665579f;
    Configs[2].Unknown28 = 100.26078f;
    Configs[2].Unknown2C = 8.122804f;
    Configs[2].Unknown30 = 27121.607f;
    Configs[2].Unknown34 = 1.739f;
    Configs[2].Unknown38 = 1.137f;
    Configs[2].Unknown3C = 0.151f;
    Configs[2].Unknown40 = 0.296f;
    Configs[2].Unknown44 = 0.525f;
    Configs[2].Unknown48[0] = 48;
    Configs[2].Unknown48[1] = 38;
    Configs[2].Unknown48[2] = 130;
    Configs[2].Unknown54 = 0.0f;
    Configs[2].Unknown58 = 10.0f;
    Configs[2].Unknown5C = 10000.0f;
    Configs[2].Unknown60 = 30000.0f;
    Configs[2].Unknown64 = 20003.055f;
    Configs[2].Unknown68 = 1;
    Configs[2].Unknown6C = 27001.23f;
    Configs[2].Unknown70 = 3;
    Configs[2].Unknown74 = 17000.0f;
    Configs[2].Unknown78 = 3;
    Configs[2].Unknown7C = 0;
    Configs[2].Unknown80 = 1.0f;
    colour.Vector.X = 0.3836f;
    colour.Vector.Y = 0.2395f;
    colour.Vector.Z = 0.3828f;
    Configs[2].Unknown84 = colour;
    Configs[2].Unknown90 = 1.991f;

    Configs[5].Unknown00 = 1;
    Configs[5].Unknown04 = 255;
    Configs[5].Unknown08 = 0;
    Configs[5].Unknown0C = 0;
    Configs[5].Unknown10 = 0.23361324f;
    Configs[5].Unknown14 = 6739.653f;
    Configs[5].Unknown18 = 140;
    Configs[5].Unknown1C = 155;
    Configs[5].Unknown20 = 170;
    Configs[5].Unknown24 = 0.4564187f;
    Configs[5].Unknown28 = 83.74996f;
    Configs[5].Unknown2C = 12.63254f;
    Configs[5].Unknown30 = 31717.89f;
    Configs[5].Unknown34 = 1.739f;
    Configs[5].Unknown38 = 1.1424421f;
    Configs[5].Unknown3C = 0.18520367f;
    Configs[5].Unknown40 = 0.13057883f;
    Configs[5].Unknown44 = 0.4271878f;
    Configs[5].Unknown48[0] = 3;
    Configs[5].Unknown48[1] = 8;
    Configs[5].Unknown48[2] = 188;
    Configs[5].Unknown54 = 0.0f;
    Configs[5].Unknown58 = 10.0f;
    Configs[5].Unknown5C = 10000.0f;
    Configs[5].Unknown60 = 17437.762f;
    Configs[5].Unknown64 = 15000.585f;
    Configs[5].Unknown68 = 1;
    Configs[5].Unknown6C = 14542.3545f;
    Configs[5].Unknown70 = 3;
    Configs[5].Unknown74 = 12000.3f;
    Configs[5].Unknown78 = 3;
    Configs[5].Unknown7C = 0;
    Configs[5].Unknown80 = 0.6724496f;
    colour.Vector.X = 0.1254f;
    colour.Vector.Y = 0.2184f;
    colour.Vector.Z = 0.2895f;
    Configs[5].Unknown84 = colour;
    Configs[5].Unknown90 = 1.991f;

    Configs[10].Unknown00 = 0;
    Configs[10].Unknown04 = 248;
    Configs[10].Unknown08 = 125;
    Configs[10].Unknown0C = 23;
    Configs[10].Unknown10 = 0.37f;
    Configs[10].Unknown14 = 10000.0f;
    Configs[10].Unknown18 = 248;
    Configs[10].Unknown1C = 103;
    Configs[10].Unknown20 = 28;
    Configs[10].Unknown24 = 0.45f;
    Configs[10].Unknown28 = 153.0f;
    Configs[10].Unknown2C = 0.0f;
    Configs[10].Unknown30 = 33000.0f;
    Configs[10].Unknown34 = 1.739f;
    Configs[10].Unknown38 = 1.137f;
    Configs[10].Unknown3C = 0.151f;
    Configs[10].Unknown40 = 0.296f;
    Configs[10].Unknown44 = 0.525f;
    Configs[10].Unknown48[0] = 0;
    Configs[10].Unknown48[1] = 0;
    Configs[10].Unknown48[2] = 16;
    Configs[10].Unknown54 = 0.0f;
    Configs[10].Unknown58 = 10.0f;
    Configs[10].Unknown5C = 10000.0f;
    Configs[10].Unknown60 = 40000.0f;
    Configs[10].Unknown64 = 30000.0f;
    Configs[10].Unknown68 = 1;
    Configs[10].Unknown6C = 37001.957f;
    Configs[10].Unknown70 = 3;
    Configs[10].Unknown74 = 26978.516f;
    Configs[10].Unknown78 = 3;
    Configs[10].Unknown7C = 0;
    Configs[10].Unknown80 = 1.0f;
    colour.Vector.X = 0.1762f;
    colour.Vector.Y = 0.3148f;
    colour.Vector.Z = 0.3637f;
    Configs[10].Unknown84 = colour;
    Configs[10].Unknown90 = 1.991f;

    Configs[7].Unknown00 = 0;
    Configs[7].Unknown04 = 193;
    Configs[7].Unknown08 = 123;
    Configs[7].Unknown0C = 23;
    Configs[7].Unknown10 = 0.97190344f;
    Configs[7].Unknown14 = 26330.871f;
    Configs[7].Unknown18 = 98;
    Configs[7].Unknown1C = 103;
    Configs[7].Unknown20 = 51;
    Configs[7].Unknown24 = 1.4146053f;
    Configs[7].Unknown28 = 0.0f;
    Configs[7].Unknown2C = 86.55655f;
    Configs[7].Unknown30 = 40197.19f;
    Configs[7].Unknown34 = 1.739f;
    Configs[7].Unknown38 = 1.137f;
    Configs[7].Unknown3C = 0.151f;
    Configs[7].Unknown40 = 0.296f;
    Configs[7].Unknown44 = 0.525f;
    Configs[7].Unknown48[0] = 54;
    Configs[7].Unknown48[1] = 119;
    Configs[7].Unknown48[2] = 196;
    Configs[7].Unknown54 = 0.0f;
    Configs[7].Unknown58 = 10.0f;
    Configs[7].Unknown5C = 10000.0f;
    Configs[7].Unknown60 = 40000.0f;
    Configs[7].Unknown64 = 21002.453f;
    Configs[7].Unknown68 = 1;
    Configs[7].Unknown6C = 36054.254f;
    Configs[7].Unknown70 = 3;
    Configs[7].Unknown74 = 18097.068f;
    Configs[7].Unknown78 = 3;
    Configs[7].Unknown7C = 0;
    Configs[7].Unknown80 = 1.0f;
    colour.Vector.X = 0.4973f;
    colour.Vector.Y = 0.4133f;
    colour.Vector.Z = 0.3934f;
    Configs[7].Unknown84 = colour;
    Configs[7].Unknown90 = 1.991f;

    Configs[0].Unknown00 = 0;
    Configs[0].Unknown04 = 248;
    Configs[0].Unknown08 = 125;
    Configs[0].Unknown0C = 23;
    Configs[0].Unknown10 = 0.37f;
    Configs[0].Unknown14 = 10000.0f;
    Configs[0].Unknown18 = 248;
    Configs[0].Unknown1C = 103;
    Configs[0].Unknown20 = 28;
    Configs[0].Unknown24 = 0.45f;
    Configs[0].Unknown28 = 153.0f;
    Configs[0].Unknown2C = 0.0f;
    Configs[0].Unknown30 = 33000.0f;
    Configs[0].Unknown34 = 1.739f;
    Configs[0].Unknown38 = 1.137f;
    Configs[0].Unknown3C = 0.151f;
    Configs[0].Unknown40 = 0.296f;
    Configs[0].Unknown44 = 0.525f;
    Configs[0].Unknown48[0] = 52;
    Configs[0].Unknown48[1] = 115;
    Configs[0].Unknown48[2] = 195;
    Configs[0].Unknown54 = 0.0f;
    Configs[0].Unknown58 = 10.0f;
    Configs[0].Unknown5C = 10000.0f;
    Configs[0].Unknown60 = 30000.0f;
    Configs[0].Unknown64 = 20000.0f;
    Configs[0].Unknown68 = 1;
    Configs[0].Unknown6C = 27570.648f;
    Configs[0].Unknown70 = 3;
    Configs[0].Unknown74 = 17000.0f;
    Configs[0].Unknown78 = 2;
    Configs[0].Unknown7C = 0;
    Configs[0].Unknown80 = 0.4071505f;
    colour.Vector.X = 0.0f;
    colour.Vector.Y = 0.0f;
    colour.Vector.Z = 0.0f;
    Configs[0].Unknown84 = colour;
    Configs[0].Unknown90 = 1.991f;

    Configs[11].Unknown00 = 0;
    Configs[11].Unknown04 = 0;
    Configs[11].Unknown08 = 13;
    Configs[11].Unknown0C = 53;
    Configs[11].Unknown10 = 0.37f;
    Configs[11].Unknown14 = 15514.3115f;
    Configs[11].Unknown18 = 21;
    Configs[11].Unknown1C = 33;
    Configs[11].Unknown20 = 59;
    Configs[11].Unknown24 = 0.34002018f;
    Configs[11].Unknown28 = 269.4479f;
    Configs[11].Unknown2C = 0.0f;
    Configs[11].Unknown30 = 12528.352f;
    Configs[11].Unknown34 = 1.739f;
    Configs[11].Unknown38 = 1.137f;
    Configs[11].Unknown3C = 0.151f;
    Configs[11].Unknown40 = 0.296f;
    Configs[11].Unknown44 = 0.525f;
    Configs[11].Unknown48[0] = 165;
    Configs[11].Unknown48[1] = 201;
    Configs[11].Unknown48[2] = 236;
    Configs[11].Unknown54 = 0.0f;
    Configs[11].Unknown58 = 10.0f;
    Configs[11].Unknown5C = 10000.0f;
    Configs[11].Unknown60 = 30000.0f;
    Configs[11].Unknown64 = 20005.87f;
    Configs[11].Unknown68 = 1;
    Configs[11].Unknown6C = 27027.951f;
    Configs[11].Unknown70 = 3;
    Configs[11].Unknown74 = 17000.0f;
    Configs[11].Unknown78 = 3;
    Configs[11].Unknown7C = 0;
    Configs[11].Unknown80 = 0.81631136f;
    colour.Vector.X = 0.4145f;
    colour.Vector.Y = 0.384f;
    colour.Vector.Z = 0.3395f;
    Configs[11].Unknown84 = colour;
    Configs[11].Unknown90 = 1.991f;

    Configs[4].Unknown00 = 0;
    Configs[4].Unknown04 = 49;
    Configs[4].Unknown08 = 56;
    Configs[4].Unknown0C = 106;
    Configs[4].Unknown10 = 0.37f;
    Configs[4].Unknown14 = 10000.0f;
    Configs[4].Unknown18 = 248;
    Configs[4].Unknown1C = 103;
    Configs[4].Unknown20 = 28;
    Configs[4].Unknown24 = 0.45f;
    Configs[4].Unknown28 = 153.0f;
    Configs[4].Unknown2C = 0.0f;
    Configs[4].Unknown30 = 33000.0f;
    Configs[4].Unknown34 = 1.8837168f;
    Configs[4].Unknown38 = 0.40442967f;
    Configs[4].Unknown3C = 0.01296179f;
    Configs[4].Unknown40 = 0.21340518f;
    Configs[4].Unknown44 = 0.3202489f;
    Configs[4].Unknown48[0] = 49;
    Configs[4].Unknown48[1] = 56;
    Configs[4].Unknown48[2] = 106;
    Configs[4].Unknown54 = 0.2500495f;
    Configs[4].Unknown58 = 10.0f;
    Configs[4].Unknown5C = 10000.0f;
    Configs[4].Unknown60 = 28506.406f;
    Configs[4].Unknown64 = 17012.078f;
    Configs[4].Unknown68 = 1;
    Configs[4].Unknown6C = 24518.7f;
    Configs[4].Unknown70 = 3;
    Configs[4].Unknown74 = 11502.665f;
    Configs[4].Unknown78 = 3;
    Configs[4].Unknown7C = 1;
    Configs[4].Unknown80 = 1.0f;
    colour.Vector.X = 0.2742f;
    colour.Vector.Y = 0.3457f;
    colour.Vector.Z = 0.3828f;
    Configs[4].Unknown84 = colour;
    Configs[4].Unknown90 = 1.991f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_00259028__12cAIUnknown28);
#ifdef SKIP_ASM
void cAIUnknown28::func_00259028()
{
}
#endif

#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range, as in tu_0025EDF0.
inline int clampCell(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

// The columns and rows of terrain groups a test can touch. Descriptive names; three functions have the three steps
// inline.
inline void resetCellRange(int& minX, int& minY, int& maxX, int& maxY)
{
    minX = 0x7FFFFFFF;
    minY = 0x7FFFFFFF;
    maxX = 0;
    maxY = 0;
}
// Adds a point's cell, counted from 1, and the two before it in each direction, and keeps the range inside the course.
inline void addToCellRange(float x, float y, int& minX, int& minY, int& maxX, int& maxY)
{
    const cAIUnknownRefTable* table = D_00346488.Resolver.RefMan.Table;
    int column = EA::Math::floatToInt((x - table->Unknown04 + table->Unknown28) / table->Unknown28);
    int row = EA::Math::floatToInt((y - table->Unknown08 + table->Unknown28) / table->Unknown28);
    if (column - 2 < minX) {
        minX = column - 2;
    }
    if (maxX < column) {
        maxX = column;
    }
    if (row - 2 < minY) {
        minY = row - 2;
    }
    if (maxY < row) {
        maxY = row;
    }
    if (minX < 0) {
        minX = 0;
    }
    if (table->Unknown2C - 1 < maxX) {
        maxX = table->Unknown2C - 1;
    }
    if (minY < 0) {
        minY = 0;
    }
    if (table->Unknown30 - 1 < maxY) {
        maxY = table->Unknown30 - 1;
    }
}

// Descriptive names: a group's place in the table, and the group at a column and row. x and y are kept inside the
// course.
inline int getGroupIndex(cObjUnknown346488* table, int x, int y)
{
    return clampCell(x, 0, table->Resolver.RefMan.Table->Unknown2C - 1) +
           clampCell(y, 0, table->Resolver.RefMan.Table->Unknown30 - 1) * table->Resolver.RefMan.Table->Unknown2C;
}
inline tPS2TGroup* getGroup(cObjUnknown346488* table, int x, int y)
{
    return static_cast<tPS2TGroup*>(table->Resolver.RefMan.Table->Objects[getGroupIndex(table, x, y)]);
}

// Descriptive name: a corner of a bounding box as a vector.
inline const t3Vector& asVector(const float* corner)
{
    return *reinterpret_cast<const t3Vector*>(corner);
}

// Descriptive name: whether a point is inside a box, seen from above.
inline bool isInside(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& position)
{
    return boxMin.Vector.X <= position.Vector.X && position.Vector.X <= boxMax.Vector.X &&
           boxMin.Vector.Y <= position.Vector.Y && position.Vector.Y <= boxMax.Vector.Y;
}

t4Vector func_00178078(const t4Matrix& m, const t4Vector& v); // the product, out of line

// Turns a matrix of a rotation and a translation into its inverse. Descriptive name.
inline void invertRigid(t4Matrix& m)
{
    float swapped = m.Rows[0].Vector.Y;
    m.Rows[0].Vector.Y = m.Rows[1].Vector.X;
    m.Rows[1].Vector.X = swapped;
    swapped = m.Rows[0].Vector.Z;
    m.Rows[0].Vector.Z = m.Rows[2].Vector.X;
    m.Rows[2].Vector.X = swapped;
    swapped = m.Rows[1].Vector.Z;
    m.Rows[1].Vector.Z = m.Rows[2].Vector.Y;
    m.Rows[2].Vector.Y = swapped;
    t4Vector position = -1.0f * getMatrixPosition(m);
    position.Vector.W = 0.0f;
    position = func_00178078(m, position);
    position.Vector.W = 1.0f;
    m.Rows[3] = position;
}

// Descriptive names: an instance's sphere tree and collision mesh for one of its model's meshes.
inline bxSphereTree* getMeshTree(cObjUnknown346488* table, const tInstanceRecord* inst, int mesh)
{
    return &table->SphereTrees[inst->UnknownEC->Unknown12].Trees[mesh];
}
inline const tPolyModelMesh* getMeshPolyModel(cObjUnknown346488* table, const tInstanceRecord* inst, int mesh)
{
    return &table->PolyModelMeshes[inst->UnknownEC->Unknown12].Meshes[mesh];
}

cAnimObjectNode& func_0017D1C8(cControllerNode& node); // the animation node a controller node is part of
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_00259030__FP17cObjUnknown346488RC8t4VectorPfPiP8t4Vector);
#ifdef SKIP_ASM
int func_00259030(cObjUnknown346488* table, const t4Vector& position, float* height, int* surface, t4Vector* normal)
{
    t4Vector start = position;
    t4Vector end = position;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (group && isInside(asVector(group->BBoxMin), asVector(group->BBoxMax), position)) {
                if (group->BBoxMin[2] < start.Vector.Z) {
                    start.Vector.Z = group->BBoxMin[2];
                }
                if (end.Vector.Z < group->BBoxMax[2]) {
                    end.Vector.Z = group->BBoxMax[2];
                }
            }
        }
    }
    if (end.Vector.Z <= start.Vector.Z) {
        return 0;
    }
    tIntersectInfo info;
    cWorldLine line(start, end, (position.Vector.Z - start.Vector.Z) / (end.Vector.Z - start.Vector.Z),
                    kIntPrecision_High);
    // How far along the line the nearest hit is, negative without one. The match needs it (98.4% without).
    float hitParam = func_0025AFF8(table, &line, &info, 0);
    int found = 0;
    if (hitParam >= 0.0f) {
        *height = info.Ipos.Vector.Z;
        *surface = info.HitType == 0 ? info.Stype : 1;
        if (normal) {
            *normal = info.Inorm;
        }
        found = 1;
    }
    return found;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_00259330__FP17cObjUnknown346488RC8t4VectorT1P14tIntersectInfo);
#ifdef SKIP_ASM
// Descriptive names (each is inlined several times below).
inline bool isNear(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& position, float radius)
{
    bool near = false;
    if (boxMin.Vector.X <= position.Vector.X + radius && position.Vector.X - radius <= boxMax.Vector.X &&
        boxMin.Vector.Y <= position.Vector.Y + radius && position.Vector.Y - radius <= boxMax.Vector.Y &&
        boxMin.Vector.Z <= position.Vector.Z + radius && position.Vector.Z - radius <= boxMax.Vector.Z) {
        near = true;
    }
    return near;
}
// The point at w on a cubic, and the cubic's tangent there (SSX 3 names).
inline t4Vector splineEval(const t4Matrix& emat, float w)
{
    t4Vector v;
    v.w() = 1.0f;
    v.z() = w;
    v.y() = w * v.z();
    v.x() = w * v.y();
    return emat * v;
}
inline t4Vector splineSlope(const t4Matrix& emat, float w)
{
    t4Vector v;
    v.w() = 0.0f;
    v.z() = 1.0f;
    v.y() = w * 2.0f;
    v.x() = w * 3.0f * w;
    return emat * v;
}

bool func_00259330(cObjUnknown346488* table, const t4Vector& position, const t4Vector& direction, tIntersectInfo* info)
{
    bool found = false;
    float nearest = 0.0f;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            const tPS2TGroup* group = getGroup(table, x, y);
            if (group && isNear(asVector(group->BBoxMin), asVector(group->BBoxMax), position, 300.0f)) {
                for (int i = 0; i < D_00346488.Resolver.RefMan.Table->NumINodes; i++) {
                    const tPS2INode* node = &group->Unknown38INodes[i];
                    if (!node->isEmpty() &&
                        isNear(asVector(node->BBoxMin), asVector(node->BBoxMax), position, 300.0f) &&
                        node->NumSplinesInside) {
                        for (int j = 0; j < node->NumSplinesInside; j++) {
                            const tAIUnknownRef80* segment = node->Splines[j].Pointer;
                            const tAIUnknownRef28* spline = segment->Spline;
                            if (!spline->isHidden() &&
                                isNear(segment->BoundMin, segment->BoundMax, position, 300.0f)) {
                                // The chord nearest the point, then a golden section search around it (SSX 3's
                                // staticSplineSegmentIntersect).
                                int k;
                                t4Vector lastp;
                                const float kTopSplit = 0.618034f;
                                const float kBottomSplit = 1.0f - kTopSplit;
                                float dist0, dist1, dist2, dist3;
                                float x0 = 0.0f;
                                float x3 = 1.0f;
                                t4Vector nextp;
                                t4Vector chord;
                                lastp = splineEval(segment->Curve, x0);
                                float closestDist = ~(position - lastp);
                                int closest = 0;
                                for (k = 1; k < 5; k++) {
                                    nextp = splineEval(segment->Curve, k * 0.25f);
                                    chord = nextp - lastp;
                                    float t = ((position - lastp) * chord) / (chord * chord);
                                    if (t < 0.0f) {
                                        t = 0.0f;
                                    }
                                    if (t > 1.0f) {
                                        t = 1.0f;
                                    }
                                    chord = lastp + t * chord;
                                    float chordDist = ~(position - chord);
                                    if (chordDist < closestDist) {
                                        closest = k;
                                        closestDist = chordDist;
                                    }
                                    lastp = nextp;
                                }
                                const float minx[5] = {0.0f, 0.0f, 0.0f, 0.25f, 0.25f};
                                const float maxx[5] = {0.75f, 0.75f, 1.0f, 1.0f, 1.0f};
                                x0 = minx[closest];
                                x3 = maxx[closest];
                                float x1 = x0 + (x3 - x0) * kBottomSplit;
                                float x2 = x0 + (x3 - x0) * kTopSplit;
                                lastp = splineEval(segment->Curve, x0);
                                dist0 = ~(lastp - position);
                                lastp = splineEval(segment->Curve, x1);
                                dist1 = ~(lastp - position);
                                lastp = splineEval(segment->Curve, x2);
                                dist2 = ~(lastp - position);
                                lastp = splineEval(segment->Curve, x3);
                                dist3 = ~(lastp - position);
                                float lastd = dist2;
                                float lastt = x2;
                                for (k = 0; k < 24 && !(EA::Math::fAbs(x3 - x0) <= 0.0005f); k++) {
                                    if (dist2 < dist1) {
                                        x0 = x1;
                                        x1 = x2;
                                        x2 = x1 * kTopSplit + x3 * kBottomSplit;
                                        lastp = splineEval(segment->Curve, x2);
                                        float probe = ~(lastp - position);
                                        dist0 = dist1;
                                        dist1 = dist2;
                                        dist2 = probe;
                                        lastt = x2;
                                        lastd = dist2;
                                    } else {
                                        x3 = x2;
                                        x2 = x1;
                                        x1 = x2 * kTopSplit + x0 * kBottomSplit;
                                        lastp = splineEval(segment->Curve, x1);
                                        float probe = ~(lastp - position);
                                        dist3 = dist2;
                                        dist2 = dist1;
                                        dist1 = probe;
                                        lastt = x1;
                                        lastd = dist1;
                                    }
                                }
                                if (!found || lastd < nearest) {
                                    found = true;
                                    nearest = lastd;
                                    info->Ipos = lastp;
                                    info->Inorm = !splineSlope(segment->Curve, lastt);
                                    info->Stype = spline ? spline->Unknown24 : 0xD;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025A028__FPfP20tBoarderRenderVectorP8t4VectorPC8t4VectorPC20tBoarderRenderVector);
#ifdef SKIP_ASM
void func_0025A028(float* values, tBoarderRenderVector* colours, t4Vector* directions, const t4Vector* direction,
                   const tBoarderRenderVector* colour)
{
    float value = EA::Math::fAbs(colour->Values[1] + colour->Values[2] + colour->Values[3]);
    if (values[0] < value) {
        if (values[1] < value) {
            values[0] = values[1];
            colours[0] = colours[1];
            directions[0] = directions[1];
            if (values[2] < value) {
                values[1] = values[2];
                colours[1] = colours[2];
                directions[1] = directions[2];
                values[2] = value;
                colours[2] = *colour;
                directions[2] = *direction;
            } else {
                values[1] = value;
                colours[1] = *colour;
                directions[1] = *direction;
            }
        } else {
            values[0] = value;
            colours[0] = *colour;
            directions[0] = *direction;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025A160__FP17cObjUnknown346488PC6t4vectP20tBoarderRenderVectorT2T2);
#ifdef SKIP_ASM

// Descriptive names (each is inlined twice or more below).
inline float lightFalloff(int kind, float distance)
{
    switch (kind) {
    case 1:
        if (distance < 100.0f) {
            return 1.0f;
        }
        return 100.0f / distance;
    case 2:
        if (!(distance < 100.0f)) {
            return 10000.0f / (distance * distance);
        }
        break;
    case 3:
        if (!(distance < 100.0f)) {
            return 1000000.0f / (distance * distance * distance);
        }
        break;
    }
    return 1.0f;
}
inline float power(float base, int exponent)
{
    float result = 1.0f;
    if (exponent == 0) {
        return result;
    }
    if (exponent < 0) {
        base = 1.0f / base;
        exponent = -exponent;
    }
    if (base == 0.0f) {
        return 0.0f;
    }
    for (;;) {
        if (exponent & 1) {
            result *= base;
        }
        exponent >>= 1;
        if (exponent == 0) {
            return result;
        }
        base *= base;
    }
}
inline float clampUnit(float x)
{
    return (x < 0.0f ? 0.0f : x) > 1.0f ? 1.0f : (x < 0.0f ? 0.0f : x);
}
inline void tintLight(tBoarderRenderVector& colour, const tBoarderRenderVector& tint)
{
    colour.Values[0] *= tint.Values[0];
    colour.Values[1] *= tint.Values[1];
    colour.Values[2] *= tint.Values[2];
    colour.Values[3] *= tint.Values[3];
}
inline void addLight(tBoarderRenderVector& colour, const tAIUnknownRef5C* light, float scale)
{
    colour.Values[1] += light->Unknown10.Vector.X * scale;
    colour.Values[2] += light->Unknown10.Vector.Y * scale;
    colour.Values[3] += light->Unknown10.Vector.Z * scale;
}

// 99.1%, see doc/problematic_functions.md
// The course's light at a point: the ambient colour, and the colours and directions of the three brightest lights.
void func_0025A160(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions)
{
    *ambient = tBoarderRenderVector(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector* lightDirections = reinterpret_cast<t4Vector*>(directions);
    float values[3];
    int i;
    for (i = 0; i < 3; i++) {
        colours[i] = tBoarderRenderVector(0.0f, 0.0f, 0.0f, 0.0f);
        lightDirections[i] = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
        values[i] = 0.0f;
    }
    const t4Vector& point = *static_cast<const t4Vector*>(position);
    float x = point.Vector.X;
    float y = point.Vector.Y;
    int column = EA::Math::floatToInt((x - table->Resolver.RefMan.Table->Unknown04 + table->Resolver.RefMan.Table->Unknown28) /
                                         table->Resolver.RefMan.Table->Unknown28) - 1;
    int row = EA::Math::floatToInt((y - table->Resolver.RefMan.Table->Unknown08 + table->Resolver.RefMan.Table->Unknown28) /
                                      table->Resolver.RefMan.Table->Unknown28) - 1;
    const tPS2TGroup* group = getGroup(table, column, row);
    if (!group) {
        return;
    }
    t3Vector centre = asVector3(
        t4Vector(column * table->Resolver.RefMan.Table->Unknown28 + table->Resolver.RefMan.Table->Unknown28 * 0.5f +
                     table->Resolver.RefMan.Table->Unknown04,
                 row * table->Resolver.RefMan.Table->Unknown28 + table->Resolver.RefMan.Table->Unknown28 * 0.5f +
                     table->Resolver.RefMan.Table->Unknown08,
                 0.0f, 1.0f));
    const tPS2INode* node =
        table->func_00260D08(group, x - centre.Vector.X, y - centre.Vector.Y);
    const tLightRef* lights = node->LightsCrossing;
    bool tinted = false;
    tBoarderRenderVector tint;
    {
        t3Vector black;
        black.Vector.X = 0.0f;
        black.Vector.Y = 0.0f;
        black.Vector.Z = 0.0f;
        tint.Values[0] = 1.0f;
        tint.Values[1] = black.Vector.X;
        tint.Values[2] = black.Vector.Y;
        tint.Values[3] = black.Vector.Z;
    }
    for (i = 0; i < node->NumLightsCrossing; i++) {
        const tAIUnknownRef5C* light = lights[i].Pointer;
        if (light->Unknown04 & 0x100) {
            switch (light->Unknown00) {
            case 2: {
                t4Vector direction = t4Vector(light->Unknown28, 1.0f) - point;
                float distance = ~direction;
                addLight(tint, light, lightFalloff(light->Unknown50, distance));
                tinted = true;
                break;
            }
            case 1: {
                t4Vector direction = t4Vector(light->Unknown28, 1.0f) - point;
                float distance = ~direction;
                direction /= distance;
                float cosine = -(direction * t4Vector(light->Unknown1C, 0.0f));
                if (light->Unknown4C < cosine) {
                    float intensity = lightFalloff(light->Unknown50, distance);
                    intensity *= power(cosine, static_cast<int>(light->Unknown54));
                    addLight(tint, light, intensity);
                    tinted = true;
                }
                break;
            }
            }
        }
    }
    if (tinted) {
        tint.Values[1] = clampUnit(tint.Values[1] + 1.0f);
        tint.Values[2] = clampUnit(tint.Values[2] + 1.0f);
        tint.Values[3] = clampUnit(tint.Values[3] + 1.0f);
    }
    for (i = 0; i < node->NumLightsCrossing; i++) {
        const tAIUnknownRef5C* light = lights[i].Pointer;
        if (!(light->Unknown04 & 0x100)) {
            switch (light->Unknown00) {
            case 2: {
                t4Vector direction = t4Vector(light->Unknown28, 1.0f) - point;
                float distance = ~direction;
                direction /= distance;
                float intensity = lightFalloff(light->Unknown50, distance);
                tBoarderRenderVector colour(0.0f, light->Unknown10.Vector.X * intensity,
                                            light->Unknown10.Vector.Y * intensity,
                                            light->Unknown10.Vector.Z * intensity);
                if (tinted && !(light->Unknown04 & 0x200)) {
                    tintLight(colour, tint);
                }
                func_0025A028(values, colours, lightDirections, &direction, &colour);
                break;
            }
            case 3:
                ambient->Values[1] += light->Unknown10.Vector.X;
                ambient->Values[2] += light->Unknown10.Vector.Y;
                ambient->Values[3] += light->Unknown10.Vector.Z;
                if (tinted && !(light->Unknown04 & 0x200)) {
                    tintLight(*ambient, tint);
                }
                break;
            case 0: {
                tBoarderRenderVector colour(0.0f, light->Unknown10.Vector.X, light->Unknown10.Vector.Y,
                                            light->Unknown10.Vector.Z);
                if (tinted && !(light->Unknown04 & 0x200)) {
                    tintLight(colour, tint);
                }
                t4Vector direction = -1.0f * t4Vector(light->Unknown1C, 0.0f);
                func_0025A028(values, colours, lightDirections, &direction, &colour);
                break;
            }
            case 1: {
                t4Vector direction = t4Vector(light->Unknown28, 1.0f) - point;
                float distance = ~direction;
                direction /= distance;
                float cosine = -(direction * t4Vector(light->Unknown1C, 0.0f));
                if (light->Unknown4C < cosine) {
                    float intensity = lightFalloff(light->Unknown50, distance);
                    intensity *= power(cosine, static_cast<int>(light->Unknown54));
                    tBoarderRenderVector colour(0.0f, intensity * light->Unknown10.Vector.X,
                                                intensity * light->Unknown10.Vector.Y,
                                                intensity * light->Unknown10.Vector.Z);
                    if (tinted && !(light->Unknown04 & 0x200)) {
                        tintLight(colour, tint);
                    }
                    func_0025A028(values, colours, lightDirections, &direction, &colour);
                }
                break;
            }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025AF70__FPfPC20tBoarderRenderVector);
#ifdef SKIP_ASM
int func_0025AF70(float* values, const tBoarderRenderVector* colour)
{
    float value = EA::Math::fAbs(colour->Values[1] + colour->Values[2] + colour->Values[3]);
    int lowest = 0;
    for (int i = 1; i < 4; i++) {
        if (values[i] < values[lowest]) {
            lowest = i;
        }
    }
    if (values[lowest] < value) {
        values[lowest] = value;
        return lowest;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025AFF8__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP8tIntHint);
#ifdef SKIP_ASM
float func_0025AFF8(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint)
{
    float best = 1.0e20f;
    float ideal = test->GetIdealParam();
    bool noGems = D_0032DE8C != 3 && D_0032DE8C != 5;
    const t4Vector& center = test->boxCenter;
    tIntersectInfo hit;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    t4Vector point(center.Vector.X, center.Vector.Y, center.Vector.Z, 1.0f);
    t4Vector normal;
    tAIFwdDiff* diff;
    float t;
    addToCellRange(point.Vector.X, point.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (group && test->IsInBox(asVector(group->BBoxMin), asVector(group->BBoxMax))) {
                const tPS2INode* node = group->Unknown38INodes;
                for (int i = 0; i < D_00346488.Resolver.RefMan.Table->NumINodes; i++, node++) {
                    int numModels = noGems ? node->NumModelsInside : node->NumModelsAndGemsInside;
                    if ((node->NumPatchesInside || numModels) &&
                        test->IsInBox(asVector(node->BBoxMin), asVector(node->BBoxMax))) {
                        const tPatchRef* patches = node->Patches;
                        for (int j = 0; j < node->NumPatchesInside; j++, patches++) {
                            const tPatchRecord* patch = reinterpret_cast<const tPatchRecord*>(patches->Pointer);
                            if ((patch->Unknown1AC >= 0 || !noGems) && patch->Unknown1A8 != 0x11 &&
                                test->IsInBox(patch->m_fvMin, patch->m_fvMax)) {
                                D_00346488.func_0025C750(patch, &diff);
                                if (test->IsPatchInt(patch, diff, point, normal, t, hint)) {
                                    if (hint) {
                                        hint->Unknown10 = getGroupIndex(table, x, y);
                                        hint->Unknown12 = i;
                                        hint->Unknown14 = j;
                                    }
                                    if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal) &&
                                        !test->func_0025D7A8(normal, t)) {
                                        info->Ipos = point;
                                        info->Inorm = normal;
                                        info->Inst = 0;
                                        info->Stype = patch->Unknown1A8;
                                        info->SphTree = 0;
                                        info->HitType = tUnknown2E0_0;
                                        if (ideal < 0.0f) {
                                            return t;
                                        }
                                        best = t;
                                    }
                                }
                            }
                        }
                        tInstanceRecord** models = node->Models;
                        for (int j = 0; j < numModels; j++) {
                            tInstanceRecord* inst = models[j];
                            if (inst->UnknownEC->SurfaceType != -1 && (inst->m_iFlags & 0x20) &&
                                test->IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                                float t = func_0025BF48(table, test, &hit, inst);
                                if (t >= 0.0f && EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal) &&
                                    !test->func_0025D7A8(hit.Inorm, t)) {
                                    *info = hit;
                                    if (ideal < 0.0f) {
                                        return t;
                                    }
                                    best = t;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return best == 1.0e20f ? -1.0f : best;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025B878__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
float func_0025B878(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    int numINodes = D_00346488.Resolver.RefMan.Table->NumINodes;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(test->boxCenter.Vector.X, test->boxCenter.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (group && test->IsInBox(asVector(group->BBoxMin), asVector(group->BBoxMax))) {
                for (int i = 0; i < numINodes; i++) {
                    tPS2INode* node = &group->Unknown38INodes[i];
                    if (!node->isEmpty() && test->IsInBox(asVector(node->BBoxMin), asVector(node->BBoxMax))) {
                        const tAIUnknownRoster* roster = D_0032B390.getRoster();
                        int numModels = roster->Unknown320 == 3 || roster->Unknown320 == 5 ?
                                            node->NumModelsAndGemsInside :
                                            node->NumModelsInside;
                        for (int j = 0; j < numModels; j++) {
                            tInstanceRecord* inst = node->Models[j];
                            if ((inst->m_iFlags & 0x20) && inst->UnknownEC->SurfaceType == -1) {
                                if (inst->m_pActiveNode && inst->m_pActiveNode->func_0017DD78()) {
                                    t4Vector boxMin =
                                        t4Vector(inst->m_fvMin, 1.0f) - getMatrixPosition(inst->m_fmTransform);
                                    t4Vector boxMax =
                                        t4Vector(inst->m_fvMax, 1.0f) - getMatrixPosition(inst->m_fmTransform);
                                    float low = boxMin.Vector.X;
                                    if (boxMin.Vector.Y < low) {
                                        low = boxMin.Vector.Y;
                                    }
                                    if (boxMin.Vector.Z < low) {
                                        low = boxMin.Vector.Z;
                                    }
                                    boxMin.Vector.X = low;
                                    boxMin.Vector.Y = low;
                                    boxMin.Vector.Z = low;
                                    float high = boxMax.Vector.X;
                                    if (high < boxMax.Vector.Y) {
                                        high = boxMax.Vector.Y;
                                    }
                                    if (high < boxMax.Vector.Z) {
                                        high = boxMax.Vector.Z;
                                    }
                                    boxMax.Vector.X = high;
                                    boxMax.Vector.Y = high;
                                    boxMax.Vector.Z = high;
                                    boxMin += getMatrixPosition(inst->m_fmTransform);
                                    boxMax += getMatrixPosition(inst->m_fmTransform);
                                    if (!test->IsInBox(boxMin, boxMax)) {
                                        continue;
                                    }
                                } else if (!test->IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                                    continue;
                                }
                                float t = func_0025BF48(table, test, info, inst);
                                if (t >= 0.0f) {
                                    return t;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return -1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025BF48__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord);
#ifdef SKIP_ASM
float func_0025BF48(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst)
{
    float best = 1.0e20f;
    int method = inst->UnknownEC->Method;
    if (method != 3 && method != 1 && method != 2) {
        return -1.0f;
    }
    const t4Matrix* root = &inst->m_fmTransform; // as in SSX 3's instanceIntersect
    float ideal = test->GetIdealParam();
    tModelRecord* model = inst->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t4Matrix matrices[24];
    bool animated = false;
    if (inst->m_pActiveNode) {
        animated = inst->m_pActiveNode->func_0017DD78();
    }
    int frame = 0;
    int collideMesh = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Unknown10 && animated) {
            int parentMesh = mesh->Unknown00;
            if (parentMesh != -1) {
                matrices[i] = *func_0017D1C8(*inst->m_pActiveNode).func_001998D0(frame++) * matrices[parentMesh];
            } else {
                matrices[i] = *func_0017D1C8(*inst->m_pActiveNode).func_001998D0(frame++);
            }
        } else {
            if (mesh->Unknown14) {
                matrices[i] = *mesh->Unknown14;
            } else {
                matrices[i] = t4Matrix::Identity;
            }
            if (mesh->Unknown00 != -1) {
                matrices[i] = matrices[i] * matrices[mesh->Unknown00];
            }
        }
        t4Matrix world = matrices[i] * *root;
        t4Matrix inverse = world;
        invertRigid(inverse);
        if (i != 0) {
            test->UnTransform();
        }
        test->Transform(inverse);
        if (mesh->Data) {
            t4Vector point;
            t4Vector normal;
            float t;
            bool hit;
            bxSphereTree* tree = 0;
            if (method == 2) {
                hit = test->IsBoxInt(mesh->Data->BBoxMin, mesh->Data->BBoxMax, &point, &normal, &t);
            } else if (method == 3) {
                tree = getMeshTree(table, inst, collideMesh++);
                hit = test->IsSphTreeInt(tree, &point, &normal, &t);
            } else {
                const tPolyModelMesh* polyMesh = getMeshPolyModel(table, inst, collideMesh++);
                hit = test->IsMeshInt(polyMesh, mesh->Data->Flags & 1, &point, &normal, &t);
            }
            if (hit && EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal)) {
                info->Ipos = world * point;
                info->Inorm = world * normal;
                if (inst->UnknownEC->SurfaceType != -1) {
                    if (mesh->Unknown10) {
                        info->HitType = tUnknown2E0_2;
                    } else {
                        info->HitType = tUnknown2E0_0;
                    }
                    info->Stype = inst->UnknownEC->SurfaceType;
                    info->Inst = inst;
                } else {
                    info->HitType = tUnknown2E0_1;
                    info->Stype = -1;
                    info->Inst = inst;
                }
                info->SphTree = tree;
                if (ideal < 0.0f) {
                    test->UnTransform();
                    return t;
                }
                best = t;
            }
        }
    }
    test->UnTransform();
    return best == 1.0e20f ? -1.0f : best;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025C690__FP17cObjUnknown346488P19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
bool func_0025C690(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    if (func_0025AFF8(&D_00346488, test, info, 0) > 0.0f) {
        return true;
    }
    if (func_0025B878(&D_00346488, test, info) > 0.0f && info->Inst && (info->Inst->m_iFlags & 0x80) &&
        info->Inst->UnknownEC->Unknown00 != 0.0f) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025C750__17cObjUnknown346488PC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
void cObjUnknown346488::func_0025C750(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    FwdDiffCache.func_00251F50(patch, diff);
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025C758__FRC8t4MatrixRC8t4Vector);
#ifdef SKIP_ASM
// This unit's out-of-line copies of two of the vector operators.
t4Vector func_0025C758(const t4Matrix& m, const t4Vector& v)
{
    return m * v;
}
#endif

INCLUDE_ASM("_Unknown/tu_00257DC0", func_0025C798__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_0025C798(const t4Vector& v, float scale)
{
    return v * scale;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00257DC0", D_003A78D8);

INCLUDE_RODATA("_Unknown/tu_00257DC0", D_003A78E0);

