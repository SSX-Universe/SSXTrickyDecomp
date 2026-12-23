#include "common.h"
#include "ai/ai.h"

class cBXAudio;
extern cBXAudio* D_00343050; // from sound/bxaudio.h, whose types would add to this object
unsigned int func_0023D4D8(); // a random number
void func_00235398(cBXAudio* audio, cBoarder* rider, int which);
extern const float D_00368540[5];

INCLUDE_ASM("_Unknown/tu_00124DD0", func_00124DD0__8cBoarderRC8t4Vectori);
#ifdef SKIP_ASM
// Shakes the rider when he touches something too softly to fall: the animation goes by the side the surface is on
// (SSX 3's cRider::doBump).
void cBoarder::func_00124DD0(const t4Vector& normal, int arg)
{
    if (Unknown428 != 2 && !arg) {
        func_0011B018(-0.02001444f);
    }
    if (Unknown428 != 3 && Unknown428 != 14) {
        return;
    }

    int spun = 0;
    float ahead = Unknown180 * normal;
    if (ahead > 0.707107f) {
        Unknown46C0.func_0015FCF8(0x244, 0, 5);
    } else if (ahead < -0.707107f) {
        Unknown46C0.func_0015FCF8(0x245, 0, 5);
    } else {
        float speed = normal * Unknown150;
        float side = Unknown190 * normal;
        if (speed < 1111.1111f && ~Unknown150 > 1388.8888f) {
            spun = 1;
        }
        if (Unknown1B4) {
            side = -side;
        }
        if (side < 0.0f) {
            if (spun) {
                Unknown5AE0->setSpin(D_00368540[func_0023D4D8() % 5], 0.0f);
                Unknown46C0.func_0015FCF8(0x249, 0, 5);
            } else {
                Unknown46C0.func_0015FCF8(0x247, 0, 5);
            }
        } else if (spun) {
            Unknown5AE0->setSpin(D_00368540[func_0023D4D8() % 5], 0.0f);
            Unknown46C0.func_0015FCF8(0x248, 0, 5);
        } else {
            Unknown46C0.func_0015FCF8(0x246, 0, 5);
        }
    }
    func_00235398(D_00343050, this, spun);
    func_0011F608(2);
}
#endif

INCLUDE_RODATA("_Unknown/tu_00124DD0", D_00368528);

INCLUDE_RODATA("_Unknown/tu_00124DD0", D_00368540);

