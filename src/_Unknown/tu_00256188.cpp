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

INCLUDE_ASM("_Unknown/tu_00256188", func_00256188__12cAIUnknown24);
#ifdef SKIP_ASM
void cAIUnknown24::func_00256188()
{
    for (int i = 0; i < 20; i++) {
        Unknown000[i].Gravity = 980.0f;
        Unknown000[i].Unknown04 = 0.01f;
        Unknown000[i].Unknown08 = 0.0f;
        Unknown000[i].Unknown0C = 0.025f;
        Unknown000[i].Dig = 1.0f;
        Unknown000[i].MaxLeanAngle = 58.3f;
        Unknown000[i].AirHeight = 20.0f;
        Unknown000[i].PowderDepth1G = 10.0f;
        Unknown000[i].PowderDepth3G = 20.0f;
        Unknown000[i].PowderDamping = 30.0f;
        Unknown000[i].Unknown28 = 10.0f;
        Unknown000[i].AutoBoostSpeed = 52.5f;
        Unknown000[i].AutoBoostFactor = 2.2f;
        Unknown000[i].Unknown34 = 1.0f;
        Unknown000[i].Unknown38 = 2.0f;
        Unknown000[i].SprayMinLife = 0.4f;
        Unknown000[i].SprayMaxLife = 0.6f;
        Unknown000[i].SprayTexture = 13;
        Unknown000[i].Unknown48 = 0.7f;
        Unknown000[i].Unknown4C = 0.1f;
        Unknown000[i].SprayOpacity = 0.2f;
        Unknown000[i].Unknown54 = 3;
        Unknown000[i].Unknown58 = 0.6f;
        Unknown000[i].Unknown5C = 0.4f;
        Unknown000[i].Unknown60 = 2.0f;
    }

    Unknown000[1].Gravity = 1300.8503f;
    Unknown000[1].Unknown04 = 0.00203523f;
    Unknown000[1].Unknown08 = 0.001959f;
    Unknown000[1].Unknown0C = 0.0075094f;
    Unknown000[1].Dig = 1.2017012f;
    Unknown000[1].MaxLeanAngle = 58.3f;
    Unknown000[1].AirHeight = 2.742038f;
    Unknown000[1].PowderDepth1G = 0.5f;
    Unknown000[1].PowderDepth3G = 2.504172f;
    Unknown000[1].PowderDamping = 5.0087566f;
    Unknown000[1].Unknown28 = 1.7400384f;
    Unknown000[1].AutoBoostSpeed = 51.85011f;
    Unknown000[1].AutoBoostFactor = 2.0011878f;
    Unknown000[1].Unknown34 = 0.07522967f;
    Unknown000[1].Unknown38 = 3.0081785f;
    Unknown000[1].SprayMinLife = 0.13618115f;
    Unknown000[1].SprayMaxLife = 0.24252035f;
    Unknown000[1].SprayTexture = 16;
    Unknown000[1].Unknown48 = 0.5372592f;
    Unknown000[1].Unknown4C = 0.13669607f;
    Unknown000[1].SprayOpacity = 0.40091908f;
    Unknown000[1].Unknown54 = 3;
    Unknown000[1].Unknown58 = 0.25141403f;
    Unknown000[1].Unknown5C = 0.46660984f;
    Unknown000[1].Unknown60 = 1.6606796f;

    Unknown000[3].Gravity = 1151.3117f;
    Unknown000[3].Unknown04 = 0.04995973f;
    Unknown000[3].Unknown08 = 0.00505f;
    Unknown000[3].Unknown0C = 0.00507512f;
    Unknown000[3].Dig = 3.0013316f;
    Unknown000[3].MaxLeanAngle = 58.3f;
    Unknown000[3].AirHeight = 15.041249f;
    Unknown000[3].PowderDepth1G = 15.0913315f;
    Unknown000[3].PowderDepth3G = 29.781736f;
    Unknown000[3].PowderDamping = 2.8421545f;
    Unknown000[3].Unknown28 = 0.00481652f;
    Unknown000[3].AutoBoostSpeed = 40.514927f;
    Unknown000[3].AutoBoostFactor = 3.0869503f;
    Unknown000[3].Unknown34 = 0.50515896f;
    Unknown000[3].Unknown38 = 7.852363f;
    Unknown000[3].SprayMinLife = 0.35565394f;
    Unknown000[3].SprayMaxLife = 0.5816029f;
    Unknown000[3].SprayTexture = 20;
    Unknown000[3].Unknown48 = 0.3811944f;
    Unknown000[3].Unknown4C = 0.16391587f;
    Unknown000[3].SprayOpacity = 0.23103179f;
    Unknown000[3].Unknown54 = 3;
    Unknown000[3].Unknown58 = 0.2586234f;
    Unknown000[3].Unknown5C = 1.1425539f;
    Unknown000[3].Unknown60 = 3.0034678f;

    Unknown000[2].Gravity = 1200.45f;
    Unknown000[2].Unknown04 = 0.00606137f;
    Unknown000[2].Unknown08 = 0.00609999f;
    Unknown000[2].Unknown0C = 0.00883502f;
    Unknown000[2].Dig = 1.5090827f;
    Unknown000[2].MaxLeanAngle = 58.3f;
    Unknown000[2].AirHeight = 2.8492591f;
    Unknown000[2].PowderDepth1G = 0.5f;
    Unknown000[2].PowderDepth3G = 3.0887682f;
    Unknown000[2].PowderDamping = 5.529695f;
    Unknown000[2].Unknown28 = 1.001848f;
    Unknown000[2].AutoBoostSpeed = 45.677147f;
    Unknown000[2].AutoBoostFactor = 1.8106651f;
    Unknown000[2].Unknown34 = 0.1590879f;
    Unknown000[2].Unknown38 = 4.323114f;
    Unknown000[2].SprayMinLife = 0.3022099f;
    Unknown000[2].SprayMaxLife = 0.45175603f;
    Unknown000[2].SprayTexture = 13;
    Unknown000[2].Unknown48 = 0.6305909f;
    Unknown000[2].Unknown4C = 0.1466347f;
    Unknown000[2].SprayOpacity = 0.40657505f;
    Unknown000[2].Unknown54 = 3;
    Unknown000[2].Unknown58 = 0.6f;
    Unknown000[2].Unknown5C = 0.4f;
    Unknown000[2].Unknown60 = 2.0f;

    Unknown000[5].Gravity = 1350.9349f;
    Unknown000[5].Unknown04 = 0.0f;
    Unknown000[5].Unknown08 = 0.0f;
    Unknown000[5].Unknown0C = 0.00254113f;
    Unknown000[5].Dig = 0.0025f;
    Unknown000[5].MaxLeanAngle = 45.00043f;
    Unknown000[5].AirHeight = 2.7754137f;
    Unknown000[5].PowderDepth1G = 0.5f;
    Unknown000[5].PowderDepth3G = 2.2502747f;
    Unknown000[5].PowderDamping = 4.0524116f;
    Unknown000[5].Unknown28 = 2.037331f;
    Unknown000[5].AutoBoostSpeed = 64.037346f;
    Unknown000[5].AutoBoostFactor = 3.0031888f;
    Unknown000[5].Unknown34 = 0.19994426f;
    Unknown000[5].Unknown38 = 1.2138767f;
    Unknown000[5].SprayMinLife = 0.1f;
    Unknown000[5].SprayMaxLife = 0.26947728f;
    Unknown000[5].SprayTexture = 15;
    Unknown000[5].Unknown48 = 0.6424046f;
    Unknown000[5].Unknown4C = 0.17402635f;
    Unknown000[5].SprayOpacity = 0.5079935f;
    Unknown000[5].Unknown54 = 3;
    Unknown000[5].Unknown58 = 0.00078f;
    Unknown000[5].Unknown5C = 0.40619814f;
    Unknown000[5].Unknown60 = 2.0f;

    Unknown000[11].Gravity = 980.0f;
    Unknown000[11].Unknown04 = 0.01095642f;
    Unknown000[11].Unknown08 = 0.00249097f;
    Unknown000[11].Unknown0C = 0.025f;
    Unknown000[11].Dig = 0.0f;
    Unknown000[11].MaxLeanAngle = 58.3f;
    Unknown000[11].AirHeight = 0.6998554f;
    Unknown000[11].PowderDepth1G = 0.5f;
    Unknown000[11].PowderDepth3G = 1.0f;
    Unknown000[11].PowderDamping = 17.929438f;
    Unknown000[11].Unknown28 = 1.3515263f;
    Unknown000[11].AutoBoostSpeed = 26.319613f;
    Unknown000[11].AutoBoostFactor = 1.4668111f;
    Unknown000[11].Unknown34 = 0.0f;
    Unknown000[11].Unknown38 = 2.0f;
    Unknown000[11].SprayMinLife = 0.4f;
    Unknown000[11].SprayMaxLife = 0.6f;
    Unknown000[11].SprayTexture = 13;
    Unknown000[11].Unknown48 = 0.7f;
    Unknown000[11].Unknown4C = 0.1f;
    Unknown000[11].SprayOpacity = 0.2f;
    Unknown000[11].Unknown54 = 3;
    Unknown000[11].Unknown58 = 0.0f;
    Unknown000[11].Unknown5C = 0.4f;
    Unknown000[11].Unknown60 = 2.0f;

    Unknown000[4].Gravity = 999.1353f;
    Unknown000[4].Unknown04 = 0.14174813f;
    Unknown000[4].Unknown08 = 0.01857482f;
    Unknown000[4].Unknown0C = 0.00794504f;
    Unknown000[4].Dig = 3.5026047f;
    Unknown000[4].MaxLeanAngle = 58.3f;
    Unknown000[4].AirHeight = 30.032816f;
    Unknown000[4].PowderDepth1G = 25.204f;
    Unknown000[4].PowderDepth3G = 35.626766f;
    Unknown000[4].PowderDamping = 2.975872f;
    Unknown000[4].Unknown28 = 0.21829268f;
    Unknown000[4].AutoBoostSpeed = 36.103905f;
    Unknown000[4].AutoBoostFactor = 2.0198593f;
    Unknown000[4].Unknown34 = 0.0f;
    Unknown000[4].Unknown38 = 2.0f;
    Unknown000[4].SprayMinLife = 0.4f;
    Unknown000[4].SprayMaxLife = 0.6f;
    Unknown000[4].SprayTexture = 13;
    Unknown000[4].Unknown48 = 0.7f;
    Unknown000[4].Unknown4C = 0.1f;
    Unknown000[4].SprayOpacity = 0.2f;
    Unknown000[4].Unknown54 = 3;
    Unknown000[4].Unknown58 = 1.0787573f;
    Unknown000[4].Unknown5C = 0.86519486f;
    Unknown000[4].Unknown60 = 3.9505334f;

    Unknown000[12].Gravity = 980.0f;
    Unknown000[12].Unknown04 = 0.01f;
    Unknown000[12].Unknown08 = 0.00257639f;
    Unknown000[12].Unknown0C = 0.0f;
    Unknown000[12].Dig = 0.892281f;
    Unknown000[12].MaxLeanAngle = 58.3f;
    Unknown000[12].AirHeight = 3.9501655f;
    Unknown000[12].PowderDepth1G = 0.5f;
    Unknown000[12].PowderDepth3G = 6.320505f;
    Unknown000[12].PowderDamping = 30.0f;
    Unknown000[12].Unknown28 = 2.0202375f;
    Unknown000[12].AutoBoostSpeed = 54.39259f;
    Unknown000[12].AutoBoostFactor = 2.2119992f;
    Unknown000[12].Unknown34 = 0.0f;
    Unknown000[12].Unknown38 = 2.0f;
    Unknown000[12].SprayMinLife = 0.33486733f;
    Unknown000[12].SprayMaxLife = 0.5972109f;
    Unknown000[12].SprayTexture = 7;
    Unknown000[12].Unknown48 = 0.6823921f;
    Unknown000[12].Unknown4C = 0.1f;
    Unknown000[12].SprayOpacity = 0.2f;
    Unknown000[12].Unknown54 = 3;
    Unknown000[12].Unknown58 = 0.0f;
    Unknown000[12].Unknown5C = 0.4f;
    Unknown000[12].Unknown60 = 2.0f;

    Unknown000[13].Gravity = 980.0f;
    Unknown000[13].Unknown04 = 0.03970734f;
    Unknown000[13].Unknown08 = 0.14873023f;
    Unknown000[13].Unknown0C = 0.04454613f;
    Unknown000[13].Dig = 0.09999993f;
    Unknown000[13].MaxLeanAngle = 58.3f;
    Unknown000[13].AirHeight = 2.6432114f;
    Unknown000[13].PowderDepth1G = 0.5f;
    Unknown000[13].PowderDepth3G = 1.512699f;
    Unknown000[13].PowderDamping = 0.0f;
    Unknown000[13].Unknown28 = 3.8466616f;
    Unknown000[13].AutoBoostSpeed = 60.911278f;
    Unknown000[13].AutoBoostFactor = 1.4278634f;
    Unknown000[13].Unknown34 = 0.0f;
    Unknown000[13].Unknown38 = 2.0f;
    Unknown000[13].SprayMinLife = 0.4f;
    Unknown000[13].SprayMaxLife = 0.6f;
    Unknown000[13].SprayTexture = 13;
    Unknown000[13].Unknown48 = 0.7f;
    Unknown000[13].Unknown4C = 0.1f;
    Unknown000[13].SprayOpacity = 0.2f;
    Unknown000[13].Unknown54 = 3;
    Unknown000[13].Unknown58 = 0.0f;
    Unknown000[13].Unknown5C = 0.4f;
    Unknown000[13].Unknown60 = 2.0f;

    Unknown000[14].Gravity = 980.0f;
    Unknown000[14].Unknown04 = 0.00443646f;
    Unknown000[14].Unknown08 = 0.00195f;
    Unknown000[14].Unknown0C = 0.00576084f;
    Unknown000[14].Dig = 0.02999999f;
    Unknown000[14].MaxLeanAngle = 58.3f;
    Unknown000[14].AirHeight = 1.5632793f;
    Unknown000[14].PowderDepth1G = 0.5f;
    Unknown000[14].PowderDepth3G = 5.137617f;
    Unknown000[14].PowderDamping = 30.0f;
    Unknown000[14].Unknown28 = 2.1839056f;
    Unknown000[14].AutoBoostSpeed = 65.33835f;
    Unknown000[14].AutoBoostFactor = 2.2f;
    Unknown000[14].Unknown34 = 0.0f;
    Unknown000[14].Unknown38 = 2.0f;
    Unknown000[14].SprayMinLife = 0.4f;
    Unknown000[14].SprayMaxLife = 0.6f;
    Unknown000[14].SprayTexture = 13;
    Unknown000[14].Unknown48 = 0.7f;
    Unknown000[14].Unknown4C = 0.1f;
    Unknown000[14].SprayOpacity = 0.2f;
    Unknown000[14].Unknown54 = 3;
    Unknown000[14].Unknown58 = 0.0f;
    Unknown000[14].Unknown5C = 0.4f;
    Unknown000[14].Unknown60 = 2.0f;

    Unknown000[7].Gravity = 980.0f;
    Unknown000[7].Unknown04 = 0.02913325f;
    Unknown000[7].Unknown08 = 0.01152707f;
    Unknown000[7].Unknown0C = 0.0f;
    Unknown000[7].Dig = 0.19626781f;
    Unknown000[7].MaxLeanAngle = 58.3f;
    Unknown000[7].AirHeight = 21.372303f;
    Unknown000[7].PowderDepth1G = 13.820543f;
    Unknown000[7].PowderDepth3G = 30.27123f;
    Unknown000[7].PowderDamping = 45.211155f;
    Unknown000[7].Unknown28 = 9.692286f;
    Unknown000[7].AutoBoostSpeed = 40.78469f;
    Unknown000[7].AutoBoostFactor = 2.3915796f;
    Unknown000[7].Unknown34 = 0.0f;
    Unknown000[7].Unknown38 = 6.1382065f;
    Unknown000[7].SprayMinLife = 0.1f;
    Unknown000[7].SprayMaxLife = 1.0751205f;
    Unknown000[7].SprayTexture = 17;
    Unknown000[7].Unknown48 = 0.51357f;
    Unknown000[7].Unknown4C = 0.01591003f;
    Unknown000[7].SprayOpacity = 0.11535232f;
    Unknown000[7].Unknown54 = 3;
    Unknown000[7].Unknown58 = 0.6f;
    Unknown000[7].Unknown5C = 0.4f;
    Unknown000[7].Unknown60 = 2.0f;

    Unknown000[8].Gravity = 980.0f;
    Unknown000[8].Unknown04 = 0.00860677f;
    Unknown000[8].Unknown08 = 0.00784895f;
    Unknown000[8].Unknown0C = 0.00770932f;
    Unknown000[8].Dig = 1.5798668f;
    Unknown000[8].MaxLeanAngle = 58.3f;
    Unknown000[8].AirHeight = 20.0f;
    Unknown000[8].PowderDepth1G = 14.350908f;
    Unknown000[8].PowderDepth3G = 23.522516f;
    Unknown000[8].PowderDamping = 39.40167f;
    Unknown000[8].Unknown28 = 10.0f;
    Unknown000[8].AutoBoostSpeed = 43.2219f;
    Unknown000[8].AutoBoostFactor = 2.0080044f;
    Unknown000[8].Unknown34 = 0.0f;
    Unknown000[8].Unknown38 = 7.583787f;
    Unknown000[8].SprayMinLife = 0.17031771f;
    Unknown000[8].SprayMaxLife = 0.39384925f;
    Unknown000[8].SprayTexture = 10;
    Unknown000[8].Unknown48 = 0.8192032f;
    Unknown000[8].Unknown4C = 1.0f;
    Unknown000[8].SprayOpacity = 0.10827239f;
    Unknown000[8].Unknown54 = 3;
    Unknown000[8].Unknown58 = 0.6f;
    Unknown000[8].Unknown5C = 0.4f;
    Unknown000[8].Unknown60 = 2.0f;

    Unknown000[15].Gravity = 980.0f;
    Unknown000[15].Unknown04 = 0.00217328f;
    Unknown000[15].Unknown08 = 0.00223177f;
    Unknown000[15].Unknown0C = 0.00768053f;
    Unknown000[15].Dig = 1.0f;
    Unknown000[15].MaxLeanAngle = 58.3f;
    Unknown000[15].AirHeight = 20.0f;
    Unknown000[15].PowderDepth1G = 10.0f;
    Unknown000[15].PowderDepth3G = 20.0f;
    Unknown000[15].PowderDamping = 30.0f;
    Unknown000[15].Unknown28 = 10.0f;
    Unknown000[15].AutoBoostSpeed = 52.5f;
    Unknown000[15].AutoBoostFactor = 2.2f;
    Unknown000[15].Unknown34 = 0.0f;
    Unknown000[15].Unknown38 = 2.0f;
    Unknown000[15].SprayMinLife = 0.4f;
    Unknown000[15].SprayMaxLife = 0.6f;
    Unknown000[15].SprayTexture = 13;
    Unknown000[15].Unknown48 = 0.7f;
    Unknown000[15].Unknown4C = 0.1f;
    Unknown000[15].SprayOpacity = 0.2f;
    Unknown000[15].Unknown54 = 3;
    Unknown000[15].Unknown58 = 0.6f;
    Unknown000[15].Unknown5C = 0.4f;
    Unknown000[15].Unknown60 = 2.0f;

    Unknown000[0].Gravity = 989.8258f;
    Unknown000[0].Unknown04 = 1.0f;
    Unknown000[0].Unknown08 = 1.0f;
    Unknown000[0].Unknown0C = 1.0f;
    Unknown000[0].Dig = 1.0f;
    Unknown000[0].MaxLeanAngle = 58.3f;
    Unknown000[0].AirHeight = 7.3472257f;
    Unknown000[0].PowderDepth1G = 100.0f;
    Unknown000[0].PowderDepth3G = 117.843895f;
    Unknown000[0].PowderDamping = 11.613437f;
    Unknown000[0].Unknown28 = 1.3268946f;
    Unknown000[0].AutoBoostSpeed = 0.0f;
    Unknown000[0].AutoBoostFactor = 0.0f;
    Unknown000[0].Unknown34 = 0.0f;
    Unknown000[0].Unknown38 = 2.0f;
    Unknown000[0].SprayMinLife = 0.4f;
    Unknown000[0].SprayMaxLife = 0.6f;
    Unknown000[0].SprayTexture = 13;
    Unknown000[0].Unknown48 = 0.7f;
    Unknown000[0].Unknown4C = 0.1f;
    Unknown000[0].SprayOpacity = 0.2f;
    Unknown000[0].Unknown54 = 3;
    Unknown000[0].Unknown58 = 0.6f;
    Unknown000[0].Unknown5C = 0.4f;
    Unknown000[0].Unknown60 = 2.0f;

    Unknown000[16].Gravity = 980.0f;
    Unknown000[16].Unknown04 = 0.01f;
    Unknown000[16].Unknown08 = 0.0f;
    Unknown000[16].Unknown0C = 0.025f;
    Unknown000[16].Dig = 1.0f;
    Unknown000[16].MaxLeanAngle = 58.3f;
    Unknown000[16].AirHeight = 20.0f;
    Unknown000[16].PowderDepth1G = 10.0f;
    Unknown000[16].PowderDepth3G = 20.0f;
    Unknown000[16].PowderDamping = 30.0f;
    Unknown000[16].Unknown28 = 10.0f;
    Unknown000[16].AutoBoostSpeed = 52.5f;
    Unknown000[16].AutoBoostFactor = 2.2f;
    Unknown000[16].Unknown34 = 0.0f;
    Unknown000[16].Unknown38 = 2.0f;
    Unknown000[16].SprayMinLife = 0.4f;
    Unknown000[16].SprayMaxLife = 0.6f;
    Unknown000[16].SprayTexture = 8;
    Unknown000[16].Unknown48 = 0.7f;
    Unknown000[16].Unknown4C = 0.1f;
    Unknown000[16].SprayOpacity = 0.2f;
    Unknown000[16].Unknown54 = 3;
    Unknown000[16].Unknown58 = 0.0f;
    Unknown000[16].Unknown5C = 0.4f;
    Unknown000[16].Unknown60 = 2.0f;

    Unknown000[19].Gravity = 980.0f;
    Unknown000[19].Unknown04 = 0.01f;
    Unknown000[19].Unknown08 = 0.0f;
    Unknown000[19].Unknown0C = 0.025f;
    Unknown000[19].Dig = 1.0f;
    Unknown000[19].MaxLeanAngle = 58.3f;
    Unknown000[19].AirHeight = 20.0f;
    Unknown000[19].PowderDepth1G = 10.0f;
    Unknown000[19].PowderDepth3G = 20.0f;
    Unknown000[19].PowderDamping = 30.0f;
    Unknown000[19].Unknown28 = 10.0f;
    Unknown000[19].AutoBoostSpeed = 52.5f;
    Unknown000[19].AutoBoostFactor = 2.2f;
    Unknown000[19].Unknown34 = 1.0f;
    Unknown000[19].Unknown38 = 2.0f;
    Unknown000[19].SprayMinLife = 0.4f;
    Unknown000[19].SprayMaxLife = 0.6f;
    Unknown000[19].SprayTexture = 13;
    Unknown000[19].Unknown48 = 0.7f;
    Unknown000[19].Unknown4C = 0.1f;
    Unknown000[19].SprayOpacity = 0.2f;
    Unknown000[19].Unknown54 = 3;
    Unknown000[19].Unknown58 = 0.6f;
    Unknown000[19].Unknown5C = 0.4f;
    Unknown000[19].Unknown60 = 2.0f;

    Unknown000[18].Gravity = 1350.8608f;
    Unknown000[18].Unknown04 = 0.0f;
    Unknown000[18].Unknown08 = 0.0f;
    Unknown000[18].Unknown0C = 0.0026f;
    Unknown000[18].Dig = 1.2091496f;
    Unknown000[18].MaxLeanAngle = 58.3f;
    Unknown000[18].AirHeight = 2.5846832f;
    Unknown000[18].PowderDepth1G = 0.5015271f;
    Unknown000[18].PowderDepth3G = 5.0519357f;
    Unknown000[18].PowderDamping = 40.007523f;
    Unknown000[18].Unknown28 = 1.0809666f;
    Unknown000[18].AutoBoostSpeed = 60.043636f;
    Unknown000[18].AutoBoostFactor = 3.004783f;
    Unknown000[18].Unknown34 = 1.8540928f;
    Unknown000[18].Unknown38 = 2.5569308f;
    Unknown000[18].SprayMinLife = 0.1010619f;
    Unknown000[18].SprayMaxLife = 0.2674004f;
    Unknown000[18].SprayTexture = 15;
    Unknown000[18].Unknown48 = 0.6841774f;
    Unknown000[18].Unknown4C = 0.41006058f;
    Unknown000[18].SprayOpacity = 0.2f;
    Unknown000[18].Unknown54 = 0;
    Unknown000[18].Unknown58 = 0.0f;
    Unknown000[18].Unknown5C = 0.0f;
    Unknown000[18].Unknown60 = 0.0f;

    Unknown000[9].Gravity = 980.0f;
    Unknown000[9].Unknown04 = 0.05450137f;
    Unknown000[9].Unknown08 = 0.00501111f;
    Unknown000[9].Unknown0C = 0.0052217f;
    Unknown000[9].Dig = 0.892281f;
    Unknown000[9].MaxLeanAngle = 21.339895f;
    Unknown000[9].AirHeight = 2.0203078f;
    Unknown000[9].PowderDepth1G = 0.5f;
    Unknown000[9].PowderDepth3G = 1.5355873f;
    Unknown000[9].PowderDamping = 30.0f;
    Unknown000[9].Unknown28 = 2.0202375f;
    Unknown000[9].AutoBoostSpeed = 19.584848f;
    Unknown000[9].AutoBoostFactor = 1.677919f;
    Unknown000[9].Unknown34 = 0.03189112f;
    Unknown000[9].Unknown38 = 2.0f;
    Unknown000[9].SprayMinLife = 0.33486733f;
    Unknown000[9].SprayMaxLife = 0.5972109f;
    Unknown000[9].SprayTexture = 13;
    Unknown000[9].Unknown48 = 0.6823921f;
    Unknown000[9].Unknown4C = 0.1f;
    Unknown000[9].SprayOpacity = 0.2f;
    Unknown000[9].Unknown54 = 2;
    Unknown000[9].Unknown58 = 0.0f;
    Unknown000[9].Unknown5C = 0.4f;
    Unknown000[9].Unknown60 = 2.0f;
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

INCLUDE_ASM("_Unknown/tu_00256188", UploadProgramChainA__14cUnknown346480);
#ifdef SKIP_ASM
void cUnknown346480::UploadProgramChainA()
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

INCLUDE_ASM("_Unknown/tu_00256188", UploadProgramChainB__14cUnknown346480);
#ifdef SKIP_ASM
void cUnknown346480::UploadProgramChainB()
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

INCLUDE_ASM("_Unknown/tu_00256188", LoadBasis__14cUnknown346480PC8t4Matrix);
#ifdef SKIP_ASM
// EA hand-written VU0 code (SSX 3 has the same function).
void cUnknown346480::LoadBasis(const t4Matrix* basis)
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

INCLUDE_ASM("_Unknown/tu_00256188", ReadResults__14cUnknown346480P8t4Vector);
#ifdef SKIP_ASM
void cUnknown346480::ReadResults(t4Vector* dest)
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

INCLUDE_ASM("_Unknown/tu_00256188", GetVi1__14cUnknown346480);
#ifdef SKIP_ASM
// EA hand-written VU0 code: cfc2.i waits for the microprogram.
int cUnknown346480::GetVi1()
{
    int vi1;
    asm volatile("cfc2.i %0, $vi1" : "=r"(vi1));
    return vi1;
}
#endif

#ifdef SKIP_ASM
cUnknown346480 D_00346480;
#endif

INCLUDE_ASM("_Unknown/tu_00256188", _GLOBAL_$D$UploadProgramChainA__14cUnknown346480);

INCLUDE_ASM("_Unknown/tu_00256188", _GLOBAL_$I$UploadProgramChainA__14cUnknown346480);

INCLUDE_ASM("_Unknown/tu_00256188", _$_14cUnknown346480);
#ifdef SKIP_ASM
cUnknown346480::~cUnknown346480()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00256188", func_002577D0__FPv);
