#include "common.h"
#include "ai/ai.h"

INCLUDE_RODATA("_Unknown/tu_00126FC0", D_00368BE0);

INCLUDE_ASM("_Unknown/tu_00126FC0", playPrewindAnim__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playPrewindAnim()
{
    switch (RiderAnim.getCurrentAnimID(0)) {
    case 0x21A:
        RiderAnim.play(0x227, 0, 5);
        break;
    case 0x219:
        RiderAnim.play(0x226, 0, 5);
        break;
    case 0x21B:
        RiderAnim.play(0x228, 0, 5);
        break;
    case 0x21C:
        RiderAnim.play(0x229, 0, 5);
        break;
    case 0x21D:
        RiderAnim.play(0x22A, 0, 5);
        break;
    case 0x21E:
        RiderAnim.play(0x22B, 0, 5);
        break;
    case 0x21F:
        RiderAnim.play(0x22C, 0, 5);
        break;
    case 0x220:
        RiderAnim.play(0x22D, 0, 5);
        break;
    case 0x268:
        RiderAnim.play(0x270, 0, 5);
        break;
    case 0x269:
        RiderAnim.play(0x271, 0, 5);
        break;
    case 0x266:
        RiderAnim.play(0x272, 0, 5);
        break;
    case 0x267:
        RiderAnim.play(0x273, 0, 5);
        break;
    case 0x26C:
        RiderAnim.play(0x274, 0, 5);
        break;
    case 0x26D:
        RiderAnim.play(0x275, 0, 5);
        break;
    case 0x26A:
        RiderAnim.play(0x276, 0, 5);
        break;
    case 0x26B:
        RiderAnim.play(0x277, 0, 5);
        break;
    case 0x262:
        RiderAnim.play(0x22D, 0, 5);
        break;
    case 0x263:
        RiderAnim.play(0x22C, 0, 5);
        break;
    case 0x264:
        RiderAnim.play(0x227, 0, 5);
        break;
    case 0x265:
        RiderAnim.play(0x226, 0, 5);
        break;
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00126FC0", D_00368D48);

