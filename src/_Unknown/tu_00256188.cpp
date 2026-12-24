#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "_Unknown/tu_00256188.h"
#include "ai/ai.h"
#include "eekernel.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00256188", initSurfaces__12cAIUnknown24);
#ifdef SKIP_ASM
void cAIUnknown24::initSurfaces()
{
    for (int i = 0; i < 20; i++) {
        SurfData[i].Gravity = 980.0f;
        SurfData[i].Unknown04 = 0.01f;
        SurfData[i].Unknown08 = 0.0f;
        SurfData[i].Unknown0C = 0.025f;
        SurfData[i].Dig = 1.0f;
        SurfData[i].MaxLeanAngle = 58.3f;
        SurfData[i].AirHeight = 20.0f;
        SurfData[i].PowderDepth1G = 10.0f;
        SurfData[i].PowderDepth3G = 20.0f;
        SurfData[i].PowderDamping = 30.0f;
        SurfData[i].Unknown28 = 10.0f;
        SurfData[i].AutoBoostSpeed = 52.5f;
        SurfData[i].AutoBoostFactor = 2.2f;
        SurfData[i].Unknown34 = 1.0f;
        SurfData[i].Unknown38 = 2.0f;
        SurfData[i].SprayMinLife = 0.4f;
        SurfData[i].SprayMaxLife = 0.6f;
        SurfData[i].SprayTexture = 13;
        SurfData[i].Unknown48 = 0.7f;
        SurfData[i].Unknown4C = 0.1f;
        SurfData[i].SprayOpacity = 0.2f;
        SurfData[i].Unknown54 = 3;
        SurfData[i].Unknown58 = 0.6f;
        SurfData[i].Unknown5C = 0.4f;
        SurfData[i].Unknown60 = 2.0f;
    }

    SurfData[1].Gravity = 1300.8503f;
    SurfData[1].Unknown04 = 0.00203523f;
    SurfData[1].Unknown08 = 0.001959f;
    SurfData[1].Unknown0C = 0.0075094f;
    SurfData[1].Dig = 1.2017012f;
    SurfData[1].MaxLeanAngle = 58.3f;
    SurfData[1].AirHeight = 2.742038f;
    SurfData[1].PowderDepth1G = 0.5f;
    SurfData[1].PowderDepth3G = 2.504172f;
    SurfData[1].PowderDamping = 5.0087566f;
    SurfData[1].Unknown28 = 1.7400384f;
    SurfData[1].AutoBoostSpeed = 51.85011f;
    SurfData[1].AutoBoostFactor = 2.0011878f;
    SurfData[1].Unknown34 = 0.07522967f;
    SurfData[1].Unknown38 = 3.0081785f;
    SurfData[1].SprayMinLife = 0.13618115f;
    SurfData[1].SprayMaxLife = 0.24252035f;
    SurfData[1].SprayTexture = 16;
    SurfData[1].Unknown48 = 0.5372592f;
    SurfData[1].Unknown4C = 0.13669607f;
    SurfData[1].SprayOpacity = 0.40091908f;
    SurfData[1].Unknown54 = 3;
    SurfData[1].Unknown58 = 0.25141403f;
    SurfData[1].Unknown5C = 0.46660984f;
    SurfData[1].Unknown60 = 1.6606796f;

    SurfData[3].Gravity = 1151.3117f;
    SurfData[3].Unknown04 = 0.04995973f;
    SurfData[3].Unknown08 = 0.00505f;
    SurfData[3].Unknown0C = 0.00507512f;
    SurfData[3].Dig = 3.0013316f;
    SurfData[3].MaxLeanAngle = 58.3f;
    SurfData[3].AirHeight = 15.041249f;
    SurfData[3].PowderDepth1G = 15.0913315f;
    SurfData[3].PowderDepth3G = 29.781736f;
    SurfData[3].PowderDamping = 2.8421545f;
    SurfData[3].Unknown28 = 0.00481652f;
    SurfData[3].AutoBoostSpeed = 40.514927f;
    SurfData[3].AutoBoostFactor = 3.0869503f;
    SurfData[3].Unknown34 = 0.50515896f;
    SurfData[3].Unknown38 = 7.852363f;
    SurfData[3].SprayMinLife = 0.35565394f;
    SurfData[3].SprayMaxLife = 0.5816029f;
    SurfData[3].SprayTexture = 20;
    SurfData[3].Unknown48 = 0.3811944f;
    SurfData[3].Unknown4C = 0.16391587f;
    SurfData[3].SprayOpacity = 0.23103179f;
    SurfData[3].Unknown54 = 3;
    SurfData[3].Unknown58 = 0.2586234f;
    SurfData[3].Unknown5C = 1.1425539f;
    SurfData[3].Unknown60 = 3.0034678f;

    SurfData[2].Gravity = 1200.45f;
    SurfData[2].Unknown04 = 0.00606137f;
    SurfData[2].Unknown08 = 0.00609999f;
    SurfData[2].Unknown0C = 0.00883502f;
    SurfData[2].Dig = 1.5090827f;
    SurfData[2].MaxLeanAngle = 58.3f;
    SurfData[2].AirHeight = 2.8492591f;
    SurfData[2].PowderDepth1G = 0.5f;
    SurfData[2].PowderDepth3G = 3.0887682f;
    SurfData[2].PowderDamping = 5.529695f;
    SurfData[2].Unknown28 = 1.001848f;
    SurfData[2].AutoBoostSpeed = 45.677147f;
    SurfData[2].AutoBoostFactor = 1.8106651f;
    SurfData[2].Unknown34 = 0.1590879f;
    SurfData[2].Unknown38 = 4.323114f;
    SurfData[2].SprayMinLife = 0.3022099f;
    SurfData[2].SprayMaxLife = 0.45175603f;
    SurfData[2].SprayTexture = 13;
    SurfData[2].Unknown48 = 0.6305909f;
    SurfData[2].Unknown4C = 0.1466347f;
    SurfData[2].SprayOpacity = 0.40657505f;
    SurfData[2].Unknown54 = 3;
    SurfData[2].Unknown58 = 0.6f;
    SurfData[2].Unknown5C = 0.4f;
    SurfData[2].Unknown60 = 2.0f;

    SurfData[5].Gravity = 1350.9349f;
    SurfData[5].Unknown04 = 0.0f;
    SurfData[5].Unknown08 = 0.0f;
    SurfData[5].Unknown0C = 0.00254113f;
    SurfData[5].Dig = 0.0025f;
    SurfData[5].MaxLeanAngle = 45.00043f;
    SurfData[5].AirHeight = 2.7754137f;
    SurfData[5].PowderDepth1G = 0.5f;
    SurfData[5].PowderDepth3G = 2.2502747f;
    SurfData[5].PowderDamping = 4.0524116f;
    SurfData[5].Unknown28 = 2.037331f;
    SurfData[5].AutoBoostSpeed = 64.037346f;
    SurfData[5].AutoBoostFactor = 3.0031888f;
    SurfData[5].Unknown34 = 0.19994426f;
    SurfData[5].Unknown38 = 1.2138767f;
    SurfData[5].SprayMinLife = 0.1f;
    SurfData[5].SprayMaxLife = 0.26947728f;
    SurfData[5].SprayTexture = 15;
    SurfData[5].Unknown48 = 0.6424046f;
    SurfData[5].Unknown4C = 0.17402635f;
    SurfData[5].SprayOpacity = 0.5079935f;
    SurfData[5].Unknown54 = 3;
    SurfData[5].Unknown58 = 0.00078f;
    SurfData[5].Unknown5C = 0.40619814f;
    SurfData[5].Unknown60 = 2.0f;

    SurfData[11].Gravity = 980.0f;
    SurfData[11].Unknown04 = 0.01095642f;
    SurfData[11].Unknown08 = 0.00249097f;
    SurfData[11].Unknown0C = 0.025f;
    SurfData[11].Dig = 0.0f;
    SurfData[11].MaxLeanAngle = 58.3f;
    SurfData[11].AirHeight = 0.6998554f;
    SurfData[11].PowderDepth1G = 0.5f;
    SurfData[11].PowderDepth3G = 1.0f;
    SurfData[11].PowderDamping = 17.929438f;
    SurfData[11].Unknown28 = 1.3515263f;
    SurfData[11].AutoBoostSpeed = 26.319613f;
    SurfData[11].AutoBoostFactor = 1.4668111f;
    SurfData[11].Unknown34 = 0.0f;
    SurfData[11].Unknown38 = 2.0f;
    SurfData[11].SprayMinLife = 0.4f;
    SurfData[11].SprayMaxLife = 0.6f;
    SurfData[11].SprayTexture = 13;
    SurfData[11].Unknown48 = 0.7f;
    SurfData[11].Unknown4C = 0.1f;
    SurfData[11].SprayOpacity = 0.2f;
    SurfData[11].Unknown54 = 3;
    SurfData[11].Unknown58 = 0.0f;
    SurfData[11].Unknown5C = 0.4f;
    SurfData[11].Unknown60 = 2.0f;

    SurfData[4].Gravity = 999.1353f;
    SurfData[4].Unknown04 = 0.14174813f;
    SurfData[4].Unknown08 = 0.01857482f;
    SurfData[4].Unknown0C = 0.00794504f;
    SurfData[4].Dig = 3.5026047f;
    SurfData[4].MaxLeanAngle = 58.3f;
    SurfData[4].AirHeight = 30.032816f;
    SurfData[4].PowderDepth1G = 25.204f;
    SurfData[4].PowderDepth3G = 35.626766f;
    SurfData[4].PowderDamping = 2.975872f;
    SurfData[4].Unknown28 = 0.21829268f;
    SurfData[4].AutoBoostSpeed = 36.103905f;
    SurfData[4].AutoBoostFactor = 2.0198593f;
    SurfData[4].Unknown34 = 0.0f;
    SurfData[4].Unknown38 = 2.0f;
    SurfData[4].SprayMinLife = 0.4f;
    SurfData[4].SprayMaxLife = 0.6f;
    SurfData[4].SprayTexture = 13;
    SurfData[4].Unknown48 = 0.7f;
    SurfData[4].Unknown4C = 0.1f;
    SurfData[4].SprayOpacity = 0.2f;
    SurfData[4].Unknown54 = 3;
    SurfData[4].Unknown58 = 1.0787573f;
    SurfData[4].Unknown5C = 0.86519486f;
    SurfData[4].Unknown60 = 3.9505334f;

    SurfData[12].Gravity = 980.0f;
    SurfData[12].Unknown04 = 0.01f;
    SurfData[12].Unknown08 = 0.00257639f;
    SurfData[12].Unknown0C = 0.0f;
    SurfData[12].Dig = 0.892281f;
    SurfData[12].MaxLeanAngle = 58.3f;
    SurfData[12].AirHeight = 3.9501655f;
    SurfData[12].PowderDepth1G = 0.5f;
    SurfData[12].PowderDepth3G = 6.320505f;
    SurfData[12].PowderDamping = 30.0f;
    SurfData[12].Unknown28 = 2.0202375f;
    SurfData[12].AutoBoostSpeed = 54.39259f;
    SurfData[12].AutoBoostFactor = 2.2119992f;
    SurfData[12].Unknown34 = 0.0f;
    SurfData[12].Unknown38 = 2.0f;
    SurfData[12].SprayMinLife = 0.33486733f;
    SurfData[12].SprayMaxLife = 0.5972109f;
    SurfData[12].SprayTexture = 7;
    SurfData[12].Unknown48 = 0.6823921f;
    SurfData[12].Unknown4C = 0.1f;
    SurfData[12].SprayOpacity = 0.2f;
    SurfData[12].Unknown54 = 3;
    SurfData[12].Unknown58 = 0.0f;
    SurfData[12].Unknown5C = 0.4f;
    SurfData[12].Unknown60 = 2.0f;

    SurfData[13].Gravity = 980.0f;
    SurfData[13].Unknown04 = 0.03970734f;
    SurfData[13].Unknown08 = 0.14873023f;
    SurfData[13].Unknown0C = 0.04454613f;
    SurfData[13].Dig = 0.09999993f;
    SurfData[13].MaxLeanAngle = 58.3f;
    SurfData[13].AirHeight = 2.6432114f;
    SurfData[13].PowderDepth1G = 0.5f;
    SurfData[13].PowderDepth3G = 1.512699f;
    SurfData[13].PowderDamping = 0.0f;
    SurfData[13].Unknown28 = 3.8466616f;
    SurfData[13].AutoBoostSpeed = 60.911278f;
    SurfData[13].AutoBoostFactor = 1.4278634f;
    SurfData[13].Unknown34 = 0.0f;
    SurfData[13].Unknown38 = 2.0f;
    SurfData[13].SprayMinLife = 0.4f;
    SurfData[13].SprayMaxLife = 0.6f;
    SurfData[13].SprayTexture = 13;
    SurfData[13].Unknown48 = 0.7f;
    SurfData[13].Unknown4C = 0.1f;
    SurfData[13].SprayOpacity = 0.2f;
    SurfData[13].Unknown54 = 3;
    SurfData[13].Unknown58 = 0.0f;
    SurfData[13].Unknown5C = 0.4f;
    SurfData[13].Unknown60 = 2.0f;

    SurfData[14].Gravity = 980.0f;
    SurfData[14].Unknown04 = 0.00443646f;
    SurfData[14].Unknown08 = 0.00195f;
    SurfData[14].Unknown0C = 0.00576084f;
    SurfData[14].Dig = 0.02999999f;
    SurfData[14].MaxLeanAngle = 58.3f;
    SurfData[14].AirHeight = 1.5632793f;
    SurfData[14].PowderDepth1G = 0.5f;
    SurfData[14].PowderDepth3G = 5.137617f;
    SurfData[14].PowderDamping = 30.0f;
    SurfData[14].Unknown28 = 2.1839056f;
    SurfData[14].AutoBoostSpeed = 65.33835f;
    SurfData[14].AutoBoostFactor = 2.2f;
    SurfData[14].Unknown34 = 0.0f;
    SurfData[14].Unknown38 = 2.0f;
    SurfData[14].SprayMinLife = 0.4f;
    SurfData[14].SprayMaxLife = 0.6f;
    SurfData[14].SprayTexture = 13;
    SurfData[14].Unknown48 = 0.7f;
    SurfData[14].Unknown4C = 0.1f;
    SurfData[14].SprayOpacity = 0.2f;
    SurfData[14].Unknown54 = 3;
    SurfData[14].Unknown58 = 0.0f;
    SurfData[14].Unknown5C = 0.4f;
    SurfData[14].Unknown60 = 2.0f;

    SurfData[7].Gravity = 980.0f;
    SurfData[7].Unknown04 = 0.02913325f;
    SurfData[7].Unknown08 = 0.01152707f;
    SurfData[7].Unknown0C = 0.0f;
    SurfData[7].Dig = 0.19626781f;
    SurfData[7].MaxLeanAngle = 58.3f;
    SurfData[7].AirHeight = 21.372303f;
    SurfData[7].PowderDepth1G = 13.820543f;
    SurfData[7].PowderDepth3G = 30.27123f;
    SurfData[7].PowderDamping = 45.211155f;
    SurfData[7].Unknown28 = 9.692286f;
    SurfData[7].AutoBoostSpeed = 40.78469f;
    SurfData[7].AutoBoostFactor = 2.3915796f;
    SurfData[7].Unknown34 = 0.0f;
    SurfData[7].Unknown38 = 6.1382065f;
    SurfData[7].SprayMinLife = 0.1f;
    SurfData[7].SprayMaxLife = 1.0751205f;
    SurfData[7].SprayTexture = 17;
    SurfData[7].Unknown48 = 0.51357f;
    SurfData[7].Unknown4C = 0.01591003f;
    SurfData[7].SprayOpacity = 0.11535232f;
    SurfData[7].Unknown54 = 3;
    SurfData[7].Unknown58 = 0.6f;
    SurfData[7].Unknown5C = 0.4f;
    SurfData[7].Unknown60 = 2.0f;

    SurfData[8].Gravity = 980.0f;
    SurfData[8].Unknown04 = 0.00860677f;
    SurfData[8].Unknown08 = 0.00784895f;
    SurfData[8].Unknown0C = 0.00770932f;
    SurfData[8].Dig = 1.5798668f;
    SurfData[8].MaxLeanAngle = 58.3f;
    SurfData[8].AirHeight = 20.0f;
    SurfData[8].PowderDepth1G = 14.350908f;
    SurfData[8].PowderDepth3G = 23.522516f;
    SurfData[8].PowderDamping = 39.40167f;
    SurfData[8].Unknown28 = 10.0f;
    SurfData[8].AutoBoostSpeed = 43.2219f;
    SurfData[8].AutoBoostFactor = 2.0080044f;
    SurfData[8].Unknown34 = 0.0f;
    SurfData[8].Unknown38 = 7.583787f;
    SurfData[8].SprayMinLife = 0.17031771f;
    SurfData[8].SprayMaxLife = 0.39384925f;
    SurfData[8].SprayTexture = 10;
    SurfData[8].Unknown48 = 0.8192032f;
    SurfData[8].Unknown4C = 1.0f;
    SurfData[8].SprayOpacity = 0.10827239f;
    SurfData[8].Unknown54 = 3;
    SurfData[8].Unknown58 = 0.6f;
    SurfData[8].Unknown5C = 0.4f;
    SurfData[8].Unknown60 = 2.0f;

    SurfData[15].Gravity = 980.0f;
    SurfData[15].Unknown04 = 0.00217328f;
    SurfData[15].Unknown08 = 0.00223177f;
    SurfData[15].Unknown0C = 0.00768053f;
    SurfData[15].Dig = 1.0f;
    SurfData[15].MaxLeanAngle = 58.3f;
    SurfData[15].AirHeight = 20.0f;
    SurfData[15].PowderDepth1G = 10.0f;
    SurfData[15].PowderDepth3G = 20.0f;
    SurfData[15].PowderDamping = 30.0f;
    SurfData[15].Unknown28 = 10.0f;
    SurfData[15].AutoBoostSpeed = 52.5f;
    SurfData[15].AutoBoostFactor = 2.2f;
    SurfData[15].Unknown34 = 0.0f;
    SurfData[15].Unknown38 = 2.0f;
    SurfData[15].SprayMinLife = 0.4f;
    SurfData[15].SprayMaxLife = 0.6f;
    SurfData[15].SprayTexture = 13;
    SurfData[15].Unknown48 = 0.7f;
    SurfData[15].Unknown4C = 0.1f;
    SurfData[15].SprayOpacity = 0.2f;
    SurfData[15].Unknown54 = 3;
    SurfData[15].Unknown58 = 0.6f;
    SurfData[15].Unknown5C = 0.4f;
    SurfData[15].Unknown60 = 2.0f;

    SurfData[0].Gravity = 989.8258f;
    SurfData[0].Unknown04 = 1.0f;
    SurfData[0].Unknown08 = 1.0f;
    SurfData[0].Unknown0C = 1.0f;
    SurfData[0].Dig = 1.0f;
    SurfData[0].MaxLeanAngle = 58.3f;
    SurfData[0].AirHeight = 7.3472257f;
    SurfData[0].PowderDepth1G = 100.0f;
    SurfData[0].PowderDepth3G = 117.843895f;
    SurfData[0].PowderDamping = 11.613437f;
    SurfData[0].Unknown28 = 1.3268946f;
    SurfData[0].AutoBoostSpeed = 0.0f;
    SurfData[0].AutoBoostFactor = 0.0f;
    SurfData[0].Unknown34 = 0.0f;
    SurfData[0].Unknown38 = 2.0f;
    SurfData[0].SprayMinLife = 0.4f;
    SurfData[0].SprayMaxLife = 0.6f;
    SurfData[0].SprayTexture = 13;
    SurfData[0].Unknown48 = 0.7f;
    SurfData[0].Unknown4C = 0.1f;
    SurfData[0].SprayOpacity = 0.2f;
    SurfData[0].Unknown54 = 3;
    SurfData[0].Unknown58 = 0.6f;
    SurfData[0].Unknown5C = 0.4f;
    SurfData[0].Unknown60 = 2.0f;

    SurfData[16].Gravity = 980.0f;
    SurfData[16].Unknown04 = 0.01f;
    SurfData[16].Unknown08 = 0.0f;
    SurfData[16].Unknown0C = 0.025f;
    SurfData[16].Dig = 1.0f;
    SurfData[16].MaxLeanAngle = 58.3f;
    SurfData[16].AirHeight = 20.0f;
    SurfData[16].PowderDepth1G = 10.0f;
    SurfData[16].PowderDepth3G = 20.0f;
    SurfData[16].PowderDamping = 30.0f;
    SurfData[16].Unknown28 = 10.0f;
    SurfData[16].AutoBoostSpeed = 52.5f;
    SurfData[16].AutoBoostFactor = 2.2f;
    SurfData[16].Unknown34 = 0.0f;
    SurfData[16].Unknown38 = 2.0f;
    SurfData[16].SprayMinLife = 0.4f;
    SurfData[16].SprayMaxLife = 0.6f;
    SurfData[16].SprayTexture = 8;
    SurfData[16].Unknown48 = 0.7f;
    SurfData[16].Unknown4C = 0.1f;
    SurfData[16].SprayOpacity = 0.2f;
    SurfData[16].Unknown54 = 3;
    SurfData[16].Unknown58 = 0.0f;
    SurfData[16].Unknown5C = 0.4f;
    SurfData[16].Unknown60 = 2.0f;

    SurfData[19].Gravity = 980.0f;
    SurfData[19].Unknown04 = 0.01f;
    SurfData[19].Unknown08 = 0.0f;
    SurfData[19].Unknown0C = 0.025f;
    SurfData[19].Dig = 1.0f;
    SurfData[19].MaxLeanAngle = 58.3f;
    SurfData[19].AirHeight = 20.0f;
    SurfData[19].PowderDepth1G = 10.0f;
    SurfData[19].PowderDepth3G = 20.0f;
    SurfData[19].PowderDamping = 30.0f;
    SurfData[19].Unknown28 = 10.0f;
    SurfData[19].AutoBoostSpeed = 52.5f;
    SurfData[19].AutoBoostFactor = 2.2f;
    SurfData[19].Unknown34 = 1.0f;
    SurfData[19].Unknown38 = 2.0f;
    SurfData[19].SprayMinLife = 0.4f;
    SurfData[19].SprayMaxLife = 0.6f;
    SurfData[19].SprayTexture = 13;
    SurfData[19].Unknown48 = 0.7f;
    SurfData[19].Unknown4C = 0.1f;
    SurfData[19].SprayOpacity = 0.2f;
    SurfData[19].Unknown54 = 3;
    SurfData[19].Unknown58 = 0.6f;
    SurfData[19].Unknown5C = 0.4f;
    SurfData[19].Unknown60 = 2.0f;

    SurfData[18].Gravity = 1350.8608f;
    SurfData[18].Unknown04 = 0.0f;
    SurfData[18].Unknown08 = 0.0f;
    SurfData[18].Unknown0C = 0.0026f;
    SurfData[18].Dig = 1.2091496f;
    SurfData[18].MaxLeanAngle = 58.3f;
    SurfData[18].AirHeight = 2.5846832f;
    SurfData[18].PowderDepth1G = 0.5015271f;
    SurfData[18].PowderDepth3G = 5.0519357f;
    SurfData[18].PowderDamping = 40.007523f;
    SurfData[18].Unknown28 = 1.0809666f;
    SurfData[18].AutoBoostSpeed = 60.043636f;
    SurfData[18].AutoBoostFactor = 3.004783f;
    SurfData[18].Unknown34 = 1.8540928f;
    SurfData[18].Unknown38 = 2.5569308f;
    SurfData[18].SprayMinLife = 0.1010619f;
    SurfData[18].SprayMaxLife = 0.2674004f;
    SurfData[18].SprayTexture = 15;
    SurfData[18].Unknown48 = 0.6841774f;
    SurfData[18].Unknown4C = 0.41006058f;
    SurfData[18].SprayOpacity = 0.2f;
    SurfData[18].Unknown54 = 0;
    SurfData[18].Unknown58 = 0.0f;
    SurfData[18].Unknown5C = 0.0f;
    SurfData[18].Unknown60 = 0.0f;

    SurfData[9].Gravity = 980.0f;
    SurfData[9].Unknown04 = 0.05450137f;
    SurfData[9].Unknown08 = 0.00501111f;
    SurfData[9].Unknown0C = 0.0052217f;
    SurfData[9].Dig = 0.892281f;
    SurfData[9].MaxLeanAngle = 21.339895f;
    SurfData[9].AirHeight = 2.0203078f;
    SurfData[9].PowderDepth1G = 0.5f;
    SurfData[9].PowderDepth3G = 1.5355873f;
    SurfData[9].PowderDamping = 30.0f;
    SurfData[9].Unknown28 = 2.0202375f;
    SurfData[9].AutoBoostSpeed = 19.584848f;
    SurfData[9].AutoBoostFactor = 1.677919f;
    SurfData[9].Unknown34 = 0.03189112f;
    SurfData[9].Unknown38 = 2.0f;
    SurfData[9].SprayMinLife = 0.33486733f;
    SurfData[9].SprayMaxLife = 0.5972109f;
    SurfData[9].SprayTexture = 13;
    SurfData[9].Unknown48 = 0.6823921f;
    SurfData[9].Unknown4C = 0.1f;
    SurfData[9].SprayOpacity = 0.2f;
    SurfData[9].Unknown54 = 2;
    SurfData[9].Unknown58 = 0.0f;
    SurfData[9].Unknown5C = 0.4f;
    SurfData[9].Unknown60 = 2.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_002575B0__12cAIUnknown24);
#ifdef SKIP_ASM
void cAIUnknown24::func_002575B0()
{
}
#endif

#ifdef SKIP_ASM
// The VU0 microprogram chains.
extern char D_0031CAC0[];
extern char D_0031D1D0[];
#endif

INCLUDE_ASM("_Unknown/tu_00256188", UploadProgramChainA__17cPatchTessellator);
#ifdef SKIP_ASM
void cPatchTessellator::UploadProgramChainA()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(D_0031CAC0);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", UploadProgramChainB__17cPatchTessellator);
#ifdef SKIP_ASM
void cPatchTessellator::UploadProgramChainB()
{
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    *reinterpret_cast<volatile unsigned int*>(0x10008030) = reinterpret_cast<unsigned int>(D_0031D1D0);
    *reinterpret_cast<volatile unsigned int*>(0x10008020) = 0;
    *reinterpret_cast<volatile unsigned int*>(0x10008000) = 0x104;
    while (*reinterpret_cast<volatile unsigned int*>(0x10008000) & 0x100) {
    }
    FlushCache(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", LoadBasis__17cPatchTessellatorPC8t4Matrix);
#ifdef SKIP_ASM
// EA hand-written VU0 code (SSX 3 has the same function).
void cPatchTessellator::LoadBasis(const t4Matrix* basis)
{
    asm volatile("lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x10(%0)\n"
                 "lqc2 $vf3, 0x20(%0)\n"
                 "lqc2 $vf4, 0x30(%0)\n"
                 "lqc2 $vf5, 0x40(%0)\n"
                 "lqc2 $vf6, 0x50(%0)\n"
                 "lqc2 $vf7, 0x60(%0)\n"
                 "lqc2 $vf8, 0x70(%0)\n"
                 "lqc2 $vf9, 0x80(%0)\n"
                 "lqc2 $vf10, 0x90(%0)\n"
                 "lqc2 $vf11, 0xA0(%0)\n"
                 "lqc2 $vf12, 0xB0(%0)\n"
                 "lqc2 $vf13, 0xC0(%0)\n"
                 "lqc2 $vf14, 0xD0(%0)\n"
                 "lqc2 $vf15, 0xE0(%0)\n"
                 "lqc2 $vf16, 0xF0(%0)\n"
                 "lui $2, 0\n"
                 "addiu $2, $2, 0\n"
                 "srl $2, $2, 3\n"
                 "ctc2.ni $2, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27"
                 :
                 : "r"(basis)
                 : "$2", "memory");
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", ReadResults__17cPatchTessellatorP8t4Vector);
#ifdef SKIP_ASM
void cPatchTessellator::ReadResults(t4Vector* dest)
{
    const t4Vector* src = reinterpret_cast<const t4Vector*>(0x11004200);
    for (int i = 9; i >= 0; i--) {
        dest[0] = src[0];
        dest[1] = src[1];
        dest[2] = src[2];
        dest[3] = src[3];
        dest[4] = src[4];
        dest[5] = src[5];
        dest[6] = src[6];
        dest[7] = src[7];
        dest[8] = src[8];
        dest[9] = src[9];
        src += 10;
        dest += 10;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", GetVi1__17cPatchTessellator);
#ifdef SKIP_ASM
// EA hand-written VU0 code: cfc2.i waits for the microprogram.
int cPatchTessellator::GetVi1()
{
    int vi1;
    asm volatile("cfc2.i %0, $vi1" : "=r"(vi1));
    return vi1;
}
#endif

#ifdef SKIP_ASM
cPatchTessellator gPatchTessellator;
#endif

INCLUDE_ASM("_Unknown/tu_00256188", _GLOBAL_$D$initSurfaces__12cAIUnknown24);

INCLUDE_ASM("_Unknown/tu_00256188", _GLOBAL_$I$initSurfaces__12cAIUnknown24);

INCLUDE_ASM("_Unknown/tu_00256188", _$_17cPatchTessellator);
#ifdef SKIP_ASM
cPatchTessellator::~cPatchTessellator()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_002577D0__FPv);
