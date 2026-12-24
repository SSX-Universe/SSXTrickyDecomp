#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "math/eamath.h"
#include "bx/bxutil.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "_Unknown/tu_00169E38.h"

// Descriptive name: a board's number among all boards (12 for each rider). A type of its own: retail keeps the stores
// of the three kinds of value below apart.
enum tBoardNumber { BOARDNUMBER_NONE = -1, BOARDNUMBER_COUNT = 144 };

// descriptive name
struct tRiderOption {
    /* 0x00 */ tEntryValue Id;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
};

// Descriptive name: Each rider's seven option records.
extern tRiderOption gRiderOptions[12][7];
// Descriptive name: The board numbers of each rider.
extern tBoardNumber gRiderBoardNumbers[12][12];
extern bool D_003352A4;
extern bool D_003352A8;
extern int gCheatMallora;
extern int gCheatCharacters[1];
extern bool gRiderOptionsPending; // set until the tables above are filled

#endif

// Which of a rider's sixteen values a stat averages (unnamed). Size 0x10.
struct tAIUnknown335260 {
    /* 0x0 */ int Count;
    /* 0x4 */ int Indices[3];
};

#ifdef SKIP_ASM
extern tAIUnknown335260 kStatAttributes[4];
#endif

#include "_Unknown/tu_00169E38_data.inc"

INCLUDE_ASM("_Unknown/tu_00169E38", __14cUnknown169E38);
#ifdef SKIP_ASM
cUnknown169E38::cUnknown169E38()
{
    if (!gRiderOptionsPending) {
        return;
    }
    gRiderOptionsPending = false;
    gRiderOptions[0][0].Id = static_cast<tEntryValue>(0);
    gRiderOptions[0][0].Unknown04 = 0;
    gRiderOptions[0][0].Unknown08 = 0;
    gRiderOptions[0][0].Unknown0C = 0;
    gRiderOptions[0][1].Id = static_cast<tEntryValue>(1);
    gRiderOptions[0][1].Unknown04 = 0;
    gRiderOptions[0][1].Unknown08 = 0;
    gRiderOptions[0][1].Unknown0C = 0;
    gRiderOptions[0][2].Id = static_cast<tEntryValue>(2);
    gRiderOptions[0][2].Unknown04 = 0;
    gRiderOptions[0][2].Unknown08 = 0;
    gRiderOptions[0][2].Unknown0C = 0;
    gRiderOptions[0][3].Id = static_cast<tEntryValue>(3);
    gRiderOptions[0][3].Unknown04 = 0;
    gRiderOptions[0][3].Unknown08 = 0;
    gRiderOptions[0][3].Unknown0C = 0;
    gRiderOptions[0][4].Id = static_cast<tEntryValue>(4);
    gRiderOptions[0][4].Unknown04 = 0;
    gRiderOptions[0][4].Unknown08 = 0;
    gRiderOptions[0][4].Unknown0C = 0;
    gRiderOptions[0][5].Id = static_cast<tEntryValue>(5);
    gRiderOptions[0][5].Unknown04 = 0;
    gRiderOptions[0][5].Unknown08 = 0;
    gRiderOptions[0][5].Unknown0C = 0;
    gRiderOptions[0][6].Id = static_cast<tEntryValue>(5);
    gRiderOptions[0][6].Unknown04 = 0;
    gRiderOptions[0][6].Unknown08 = 0;
    gRiderOptions[0][6].Unknown0C = 0;
    gRiderOptions[1][0].Id = static_cast<tEntryValue>(7);
    gRiderOptions[1][0].Unknown04 = 1;
    gRiderOptions[1][0].Unknown08 = 1;
    gRiderOptions[1][0].Unknown0C = 1;
    gRiderOptions[1][1].Id = static_cast<tEntryValue>(8);
    gRiderOptions[1][1].Unknown04 = 1;
    gRiderOptions[1][1].Unknown08 = 1;
    gRiderOptions[1][1].Unknown0C = 1;
    gRiderOptions[1][2].Id = static_cast<tEntryValue>(9);
    gRiderOptions[1][2].Unknown04 = 1;
    gRiderOptions[1][2].Unknown08 = 1;
    gRiderOptions[1][2].Unknown0C = 1;
    gRiderOptions[1][3].Id = static_cast<tEntryValue>(10);
    gRiderOptions[1][3].Unknown04 = 1;
    gRiderOptions[1][3].Unknown08 = 1;
    gRiderOptions[1][3].Unknown0C = 1;
    gRiderOptions[1][4].Id = static_cast<tEntryValue>(11);
    gRiderOptions[1][4].Unknown04 = 1;
    gRiderOptions[1][4].Unknown08 = 1;
    gRiderOptions[1][4].Unknown0C = 1;
    gRiderOptions[1][5].Id = static_cast<tEntryValue>(12);
    gRiderOptions[1][5].Unknown04 = 1;
    gRiderOptions[1][5].Unknown08 = 1;
    gRiderOptions[1][5].Unknown0C = 1;
    gRiderOptions[1][6].Id = static_cast<tEntryValue>(12);
    gRiderOptions[1][6].Unknown04 = 1;
    gRiderOptions[1][6].Unknown08 = 1;
    gRiderOptions[1][6].Unknown0C = 1;
    gRiderOptions[2][0].Id = static_cast<tEntryValue>(14);
    gRiderOptions[2][0].Unknown04 = 2;
    gRiderOptions[2][0].Unknown08 = 2;
    gRiderOptions[2][0].Unknown0C = 2;
    gRiderOptions[2][1].Id = static_cast<tEntryValue>(15);
    gRiderOptions[2][1].Unknown04 = 2;
    gRiderOptions[2][1].Unknown08 = 2;
    gRiderOptions[2][1].Unknown0C = 2;
    gRiderOptions[2][2].Id = static_cast<tEntryValue>(16);
    gRiderOptions[2][2].Unknown04 = 2;
    gRiderOptions[2][2].Unknown08 = 2;
    gRiderOptions[2][2].Unknown0C = 2;
    gRiderOptions[2][3].Id = static_cast<tEntryValue>(17);
    gRiderOptions[2][3].Unknown04 = 2;
    gRiderOptions[2][3].Unknown08 = 2;
    gRiderOptions[2][3].Unknown0C = 2;
    gRiderOptions[2][4].Id = static_cast<tEntryValue>(18);
    gRiderOptions[2][4].Unknown04 = 2;
    gRiderOptions[2][4].Unknown08 = 2;
    gRiderOptions[2][4].Unknown0C = 2;
    gRiderOptions[2][5].Id = static_cast<tEntryValue>(19);
    gRiderOptions[2][5].Unknown04 = 2;
    gRiderOptions[2][5].Unknown08 = 2;
    gRiderOptions[2][5].Unknown0C = 2;
    gRiderOptions[2][6].Id = static_cast<tEntryValue>(19);
    gRiderOptions[2][6].Unknown04 = 2;
    gRiderOptions[2][6].Unknown08 = 2;
    gRiderOptions[2][6].Unknown0C = 2;
    gRiderOptions[3][0].Id = static_cast<tEntryValue>(21);
    gRiderOptions[3][0].Unknown04 = 3;
    gRiderOptions[3][0].Unknown08 = 3;
    gRiderOptions[3][0].Unknown0C = 3;
    gRiderOptions[3][1].Id = static_cast<tEntryValue>(22);
    gRiderOptions[3][1].Unknown04 = 3;
    gRiderOptions[3][1].Unknown08 = 3;
    gRiderOptions[3][1].Unknown0C = 3;
    gRiderOptions[3][2].Id = static_cast<tEntryValue>(23);
    gRiderOptions[3][2].Unknown04 = 3;
    gRiderOptions[3][2].Unknown08 = 3;
    gRiderOptions[3][2].Unknown0C = 3;
    gRiderOptions[3][3].Id = static_cast<tEntryValue>(24);
    gRiderOptions[3][3].Unknown04 = 3;
    gRiderOptions[3][3].Unknown08 = 3;
    gRiderOptions[3][3].Unknown0C = 3;
    gRiderOptions[3][4].Id = static_cast<tEntryValue>(25);
    gRiderOptions[3][4].Unknown04 = 3;
    gRiderOptions[3][4].Unknown08 = 3;
    gRiderOptions[3][4].Unknown0C = 3;
    gRiderOptions[3][5].Id = static_cast<tEntryValue>(26);
    gRiderOptions[3][5].Unknown04 = 3;
    gRiderOptions[3][5].Unknown08 = 3;
    gRiderOptions[3][5].Unknown0C = 3;
    gRiderOptions[3][6].Id = static_cast<tEntryValue>(26);
    gRiderOptions[3][6].Unknown04 = 3;
    gRiderOptions[3][6].Unknown08 = 3;
    gRiderOptions[3][6].Unknown0C = 3;
    gRiderOptions[4][0].Id = static_cast<tEntryValue>(28);
    gRiderOptions[4][0].Unknown04 = 4;
    gRiderOptions[4][0].Unknown08 = 4;
    gRiderOptions[4][0].Unknown0C = 4;
    gRiderOptions[4][1].Id = static_cast<tEntryValue>(29);
    gRiderOptions[4][1].Unknown04 = 4;
    gRiderOptions[4][1].Unknown08 = 4;
    gRiderOptions[4][1].Unknown0C = 4;
    gRiderOptions[4][2].Id = static_cast<tEntryValue>(30);
    gRiderOptions[4][2].Unknown04 = 4;
    gRiderOptions[4][2].Unknown08 = 4;
    gRiderOptions[4][2].Unknown0C = 4;
    gRiderOptions[4][3].Id = static_cast<tEntryValue>(31);
    gRiderOptions[4][3].Unknown04 = 4;
    gRiderOptions[4][3].Unknown08 = 4;
    gRiderOptions[4][3].Unknown0C = 4;
    gRiderOptions[4][4].Id = static_cast<tEntryValue>(32);
    gRiderOptions[4][4].Unknown04 = 4;
    gRiderOptions[4][4].Unknown08 = 4;
    gRiderOptions[4][4].Unknown0C = 4;
    gRiderOptions[4][5].Id = static_cast<tEntryValue>(33);
    gRiderOptions[4][5].Unknown04 = 4;
    gRiderOptions[4][5].Unknown08 = 4;
    gRiderOptions[4][5].Unknown0C = 4;
    gRiderOptions[4][6].Id = static_cast<tEntryValue>(33);
    gRiderOptions[4][6].Unknown04 = 4;
    gRiderOptions[4][6].Unknown08 = 4;
    gRiderOptions[4][6].Unknown0C = 4;
    gRiderOptions[5][0].Id = static_cast<tEntryValue>(35);
    gRiderOptions[5][0].Unknown04 = 5;
    gRiderOptions[5][0].Unknown08 = 5;
    gRiderOptions[5][0].Unknown0C = 5;
    gRiderOptions[5][1].Id = static_cast<tEntryValue>(36);
    gRiderOptions[5][1].Unknown04 = 5;
    gRiderOptions[5][1].Unknown08 = 5;
    gRiderOptions[5][1].Unknown0C = 5;
    gRiderOptions[5][2].Id = static_cast<tEntryValue>(37);
    gRiderOptions[5][2].Unknown04 = 5;
    gRiderOptions[5][2].Unknown08 = 5;
    gRiderOptions[5][2].Unknown0C = 5;
    gRiderOptions[5][3].Id = static_cast<tEntryValue>(38);
    gRiderOptions[5][3].Unknown04 = 5;
    gRiderOptions[5][3].Unknown08 = 5;
    gRiderOptions[5][3].Unknown0C = 5;
    gRiderOptions[5][4].Id = static_cast<tEntryValue>(39);
    gRiderOptions[5][4].Unknown04 = 5;
    gRiderOptions[5][4].Unknown08 = 5;
    gRiderOptions[5][4].Unknown0C = 5;
    gRiderOptions[5][5].Id = static_cast<tEntryValue>(40);
    gRiderOptions[5][5].Unknown04 = 5;
    gRiderOptions[5][5].Unknown08 = 5;
    gRiderOptions[5][5].Unknown0C = 5;
    gRiderOptions[5][6].Id = static_cast<tEntryValue>(40);
    gRiderOptions[5][6].Unknown04 = 5;
    gRiderOptions[5][6].Unknown08 = 5;
    gRiderOptions[5][6].Unknown0C = 5;
    gRiderOptions[6][0].Id = static_cast<tEntryValue>(42);
    gRiderOptions[6][0].Unknown04 = 6;
    gRiderOptions[6][0].Unknown08 = 6;
    gRiderOptions[6][0].Unknown0C = 6;
    gRiderOptions[6][1].Id = static_cast<tEntryValue>(43);
    gRiderOptions[6][1].Unknown04 = 6;
    gRiderOptions[6][1].Unknown08 = 6;
    gRiderOptions[6][1].Unknown0C = 6;
    gRiderOptions[6][2].Id = static_cast<tEntryValue>(44);
    gRiderOptions[6][2].Unknown04 = 6;
    gRiderOptions[6][2].Unknown08 = 6;
    gRiderOptions[6][2].Unknown0C = 6;
    gRiderOptions[6][3].Id = static_cast<tEntryValue>(45);
    gRiderOptions[6][3].Unknown04 = 6;
    gRiderOptions[6][3].Unknown08 = 6;
    gRiderOptions[6][3].Unknown0C = 6;
    gRiderOptions[6][4].Id = static_cast<tEntryValue>(46);
    gRiderOptions[6][4].Unknown04 = 6;
    gRiderOptions[6][4].Unknown08 = 6;
    gRiderOptions[6][4].Unknown0C = 6;
    gRiderOptions[6][5].Id = static_cast<tEntryValue>(47);
    gRiderOptions[6][5].Unknown04 = 6;
    gRiderOptions[6][5].Unknown08 = 6;
    gRiderOptions[6][5].Unknown0C = 6;
    gRiderOptions[6][6].Id = static_cast<tEntryValue>(47);
    gRiderOptions[6][6].Unknown04 = 6;
    gRiderOptions[6][6].Unknown08 = 6;
    gRiderOptions[6][6].Unknown0C = 6;
    gRiderOptions[7][0].Id = static_cast<tEntryValue>(49);
    gRiderOptions[7][0].Unknown04 = 7;
    gRiderOptions[7][0].Unknown08 = 7;
    gRiderOptions[7][0].Unknown0C = 7;
    gRiderOptions[7][1].Id = static_cast<tEntryValue>(50);
    gRiderOptions[7][1].Unknown04 = 7;
    gRiderOptions[7][1].Unknown08 = 7;
    gRiderOptions[7][1].Unknown0C = 7;
    gRiderOptions[7][2].Id = static_cast<tEntryValue>(51);
    gRiderOptions[7][2].Unknown04 = 7;
    gRiderOptions[7][2].Unknown08 = 7;
    gRiderOptions[7][2].Unknown0C = 7;
    gRiderOptions[7][3].Id = static_cast<tEntryValue>(52);
    gRiderOptions[7][3].Unknown04 = 7;
    gRiderOptions[7][3].Unknown08 = 7;
    gRiderOptions[7][3].Unknown0C = 7;
    gRiderOptions[7][4].Id = static_cast<tEntryValue>(53);
    gRiderOptions[7][4].Unknown04 = 7;
    gRiderOptions[7][4].Unknown08 = 7;
    gRiderOptions[7][4].Unknown0C = 7;
    gRiderOptions[7][5].Id = static_cast<tEntryValue>(54);
    gRiderOptions[7][5].Unknown04 = 7;
    gRiderOptions[7][5].Unknown08 = 7;
    gRiderOptions[7][5].Unknown0C = 7;
    gRiderOptions[7][6].Id = static_cast<tEntryValue>(54);
    gRiderOptions[7][6].Unknown04 = 7;
    gRiderOptions[7][6].Unknown08 = 7;
    gRiderOptions[7][6].Unknown0C = 7;
    gRiderOptions[8][0].Id = static_cast<tEntryValue>(56);
    gRiderOptions[8][0].Unknown04 = 8;
    gRiderOptions[8][0].Unknown08 = 8;
    gRiderOptions[8][0].Unknown0C = 8;
    gRiderOptions[8][1].Id = static_cast<tEntryValue>(57);
    gRiderOptions[8][1].Unknown04 = 8;
    gRiderOptions[8][1].Unknown08 = 8;
    gRiderOptions[8][1].Unknown0C = 8;
    gRiderOptions[8][2].Id = static_cast<tEntryValue>(58);
    gRiderOptions[8][2].Unknown04 = 8;
    gRiderOptions[8][2].Unknown08 = 8;
    gRiderOptions[8][2].Unknown0C = 8;
    gRiderOptions[8][3].Id = static_cast<tEntryValue>(59);
    gRiderOptions[8][3].Unknown04 = 8;
    gRiderOptions[8][3].Unknown08 = 8;
    gRiderOptions[8][3].Unknown0C = 8;
    gRiderOptions[8][4].Id = static_cast<tEntryValue>(60);
    gRiderOptions[8][4].Unknown04 = 8;
    gRiderOptions[8][4].Unknown08 = 8;
    gRiderOptions[8][4].Unknown0C = 8;
    gRiderOptions[8][5].Id = static_cast<tEntryValue>(61);
    gRiderOptions[8][5].Unknown04 = 8;
    gRiderOptions[8][5].Unknown08 = 8;
    gRiderOptions[8][5].Unknown0C = 8;
    gRiderOptions[8][6].Id = static_cast<tEntryValue>(61);
    gRiderOptions[8][6].Unknown04 = 8;
    gRiderOptions[8][6].Unknown08 = 8;
    gRiderOptions[8][6].Unknown0C = 8;
    gRiderOptions[9][0].Id = static_cast<tEntryValue>(63);
    gRiderOptions[9][0].Unknown04 = 9;
    gRiderOptions[9][0].Unknown08 = 9;
    gRiderOptions[9][0].Unknown0C = 9;
    gRiderOptions[9][1].Id = static_cast<tEntryValue>(64);
    gRiderOptions[9][1].Unknown04 = 9;
    gRiderOptions[9][1].Unknown08 = 9;
    gRiderOptions[9][1].Unknown0C = 9;
    gRiderOptions[9][2].Id = static_cast<tEntryValue>(65);
    gRiderOptions[9][2].Unknown04 = 9;
    gRiderOptions[9][2].Unknown08 = 9;
    gRiderOptions[9][2].Unknown0C = 9;
    gRiderOptions[9][3].Id = static_cast<tEntryValue>(66);
    gRiderOptions[9][3].Unknown04 = 9;
    gRiderOptions[9][3].Unknown08 = 9;
    gRiderOptions[9][3].Unknown0C = 9;
    gRiderOptions[9][4].Id = static_cast<tEntryValue>(67);
    gRiderOptions[9][4].Unknown04 = 9;
    gRiderOptions[9][4].Unknown08 = 9;
    gRiderOptions[9][4].Unknown0C = 9;
    gRiderOptions[9][5].Id = static_cast<tEntryValue>(68);
    gRiderOptions[9][5].Unknown04 = 9;
    gRiderOptions[9][5].Unknown08 = 9;
    gRiderOptions[9][5].Unknown0C = 9;
    gRiderOptions[9][6].Id = static_cast<tEntryValue>(68);
    gRiderOptions[9][6].Unknown04 = 9;
    gRiderOptions[9][6].Unknown08 = 9;
    gRiderOptions[9][6].Unknown0C = 9;
    gRiderOptions[10][0].Id = static_cast<tEntryValue>(70);
    gRiderOptions[10][0].Unknown04 = 10;
    gRiderOptions[10][0].Unknown08 = 10;
    gRiderOptions[10][0].Unknown0C = 10;
    gRiderOptions[10][1].Id = static_cast<tEntryValue>(71);
    gRiderOptions[10][1].Unknown04 = 10;
    gRiderOptions[10][1].Unknown08 = 10;
    gRiderOptions[10][1].Unknown0C = 10;
    gRiderOptions[10][2].Id = static_cast<tEntryValue>(72);
    gRiderOptions[10][2].Unknown04 = 10;
    gRiderOptions[10][2].Unknown08 = 10;
    gRiderOptions[10][2].Unknown0C = 10;
    gRiderOptions[10][3].Id = static_cast<tEntryValue>(73);
    gRiderOptions[10][3].Unknown04 = 10;
    gRiderOptions[10][3].Unknown08 = 10;
    gRiderOptions[10][3].Unknown0C = 10;
    gRiderOptions[10][4].Id = static_cast<tEntryValue>(74);
    gRiderOptions[10][4].Unknown04 = 10;
    gRiderOptions[10][4].Unknown08 = 10;
    gRiderOptions[10][4].Unknown0C = 10;
    gRiderOptions[10][5].Id = static_cast<tEntryValue>(75);
    gRiderOptions[10][5].Unknown04 = 10;
    gRiderOptions[10][5].Unknown08 = 10;
    gRiderOptions[10][5].Unknown0C = 10;
    gRiderOptions[10][6].Id = static_cast<tEntryValue>(75);
    gRiderOptions[10][6].Unknown04 = 10;
    gRiderOptions[10][6].Unknown08 = 10;
    gRiderOptions[10][6].Unknown0C = 10;
    gRiderOptions[11][0].Id = static_cast<tEntryValue>(77);
    gRiderOptions[11][0].Unknown04 = 11;
    gRiderOptions[11][0].Unknown08 = 11;
    gRiderOptions[11][0].Unknown0C = 11;
    gRiderOptions[11][1].Id = static_cast<tEntryValue>(78);
    gRiderOptions[11][1].Unknown04 = 11;
    gRiderOptions[11][1].Unknown08 = 11;
    gRiderOptions[11][1].Unknown0C = 11;
    gRiderOptions[11][2].Id = static_cast<tEntryValue>(79);
    gRiderOptions[11][2].Unknown04 = 11;
    gRiderOptions[11][2].Unknown08 = 11;
    gRiderOptions[11][2].Unknown0C = 11;
    gRiderOptions[11][3].Id = static_cast<tEntryValue>(80);
    gRiderOptions[11][3].Unknown04 = 11;
    gRiderOptions[11][3].Unknown08 = 11;
    gRiderOptions[11][3].Unknown0C = 11;
    gRiderOptions[11][4].Id = static_cast<tEntryValue>(81);
    gRiderOptions[11][4].Unknown04 = 11;
    gRiderOptions[11][4].Unknown08 = 11;
    gRiderOptions[11][4].Unknown0C = 11;
    gRiderOptions[11][5].Id = static_cast<tEntryValue>(82);
    gRiderOptions[11][5].Unknown04 = 11;
    gRiderOptions[11][5].Unknown08 = 11;
    gRiderOptions[11][5].Unknown0C = 11;
    gRiderOptions[11][6].Id = static_cast<tEntryValue>(82);
    gRiderOptions[11][6].Unknown04 = 11;
    gRiderOptions[11][6].Unknown08 = 11;
    gRiderOptions[11][6].Unknown0C = 11;
    gRiderBoardNumbers[0][0] = static_cast<tBoardNumber>(0);
    gRiderBoardNumbers[0][1] = static_cast<tBoardNumber>(1);
    gRiderBoardNumbers[0][2] = static_cast<tBoardNumber>(2);
    gRiderBoardNumbers[0][3] = static_cast<tBoardNumber>(3);
    gRiderBoardNumbers[0][4] = static_cast<tBoardNumber>(4);
    gRiderBoardNumbers[0][5] = static_cast<tBoardNumber>(5);
    gRiderBoardNumbers[0][6] = static_cast<tBoardNumber>(6);
    gRiderBoardNumbers[0][7] = static_cast<tBoardNumber>(7);
    gRiderBoardNumbers[0][8] = static_cast<tBoardNumber>(8);
    gRiderBoardNumbers[0][9] = static_cast<tBoardNumber>(9);
    gRiderBoardNumbers[0][10] = static_cast<tBoardNumber>(10);
    gRiderBoardNumbers[0][11] = static_cast<tBoardNumber>(11);
    gRiderBoardNumbers[1][0] = static_cast<tBoardNumber>(12);
    gRiderBoardNumbers[1][1] = static_cast<tBoardNumber>(13);
    gRiderBoardNumbers[1][2] = static_cast<tBoardNumber>(14);
    gRiderBoardNumbers[1][3] = static_cast<tBoardNumber>(15);
    gRiderBoardNumbers[1][4] = static_cast<tBoardNumber>(16);
    gRiderBoardNumbers[1][5] = static_cast<tBoardNumber>(17);
    gRiderBoardNumbers[1][6] = static_cast<tBoardNumber>(18);
    gRiderBoardNumbers[1][7] = static_cast<tBoardNumber>(19);
    gRiderBoardNumbers[1][8] = static_cast<tBoardNumber>(20);
    gRiderBoardNumbers[1][9] = static_cast<tBoardNumber>(21);
    gRiderBoardNumbers[1][10] = static_cast<tBoardNumber>(22);
    gRiderBoardNumbers[1][11] = static_cast<tBoardNumber>(23);
    gRiderBoardNumbers[2][0] = static_cast<tBoardNumber>(24);
    gRiderBoardNumbers[2][1] = static_cast<tBoardNumber>(25);
    gRiderBoardNumbers[2][2] = static_cast<tBoardNumber>(26);
    gRiderBoardNumbers[2][3] = static_cast<tBoardNumber>(27);
    gRiderBoardNumbers[2][4] = static_cast<tBoardNumber>(28);
    gRiderBoardNumbers[2][5] = static_cast<tBoardNumber>(29);
    gRiderBoardNumbers[2][6] = static_cast<tBoardNumber>(30);
    gRiderBoardNumbers[2][7] = static_cast<tBoardNumber>(31);
    gRiderBoardNumbers[2][8] = static_cast<tBoardNumber>(32);
    gRiderBoardNumbers[2][9] = static_cast<tBoardNumber>(33);
    gRiderBoardNumbers[2][10] = static_cast<tBoardNumber>(34);
    gRiderBoardNumbers[2][11] = static_cast<tBoardNumber>(35);
    gRiderBoardNumbers[3][0] = static_cast<tBoardNumber>(36);
    gRiderBoardNumbers[3][1] = static_cast<tBoardNumber>(37);
    gRiderBoardNumbers[3][2] = static_cast<tBoardNumber>(38);
    gRiderBoardNumbers[3][3] = static_cast<tBoardNumber>(39);
    gRiderBoardNumbers[3][4] = static_cast<tBoardNumber>(40);
    gRiderBoardNumbers[3][5] = static_cast<tBoardNumber>(41);
    gRiderBoardNumbers[3][6] = static_cast<tBoardNumber>(42);
    gRiderBoardNumbers[3][7] = static_cast<tBoardNumber>(43);
    gRiderBoardNumbers[3][8] = static_cast<tBoardNumber>(44);
    gRiderBoardNumbers[3][9] = static_cast<tBoardNumber>(45);
    gRiderBoardNumbers[3][10] = static_cast<tBoardNumber>(46);
    gRiderBoardNumbers[3][11] = static_cast<tBoardNumber>(47);
    gRiderBoardNumbers[4][0] = static_cast<tBoardNumber>(48);
    gRiderBoardNumbers[4][1] = static_cast<tBoardNumber>(49);
    gRiderBoardNumbers[4][2] = static_cast<tBoardNumber>(50);
    gRiderBoardNumbers[4][3] = static_cast<tBoardNumber>(51);
    gRiderBoardNumbers[4][4] = static_cast<tBoardNumber>(52);
    gRiderBoardNumbers[4][5] = static_cast<tBoardNumber>(53);
    gRiderBoardNumbers[4][6] = static_cast<tBoardNumber>(54);
    gRiderBoardNumbers[4][7] = static_cast<tBoardNumber>(55);
    gRiderBoardNumbers[4][8] = static_cast<tBoardNumber>(56);
    gRiderBoardNumbers[4][9] = static_cast<tBoardNumber>(57);
    gRiderBoardNumbers[4][10] = static_cast<tBoardNumber>(58);
    gRiderBoardNumbers[4][11] = static_cast<tBoardNumber>(59);
    gRiderBoardNumbers[5][0] = static_cast<tBoardNumber>(60);
    gRiderBoardNumbers[5][1] = static_cast<tBoardNumber>(61);
    gRiderBoardNumbers[5][2] = static_cast<tBoardNumber>(62);
    gRiderBoardNumbers[5][3] = static_cast<tBoardNumber>(63);
    gRiderBoardNumbers[5][4] = static_cast<tBoardNumber>(64);
    gRiderBoardNumbers[5][5] = static_cast<tBoardNumber>(65);
    gRiderBoardNumbers[5][6] = static_cast<tBoardNumber>(66);
    gRiderBoardNumbers[5][7] = static_cast<tBoardNumber>(67);
    gRiderBoardNumbers[5][8] = static_cast<tBoardNumber>(68);
    gRiderBoardNumbers[5][9] = static_cast<tBoardNumber>(69);
    gRiderBoardNumbers[5][10] = static_cast<tBoardNumber>(70);
    gRiderBoardNumbers[5][11] = static_cast<tBoardNumber>(71);
    gRiderBoardNumbers[6][0] = static_cast<tBoardNumber>(72);
    gRiderBoardNumbers[6][1] = static_cast<tBoardNumber>(73);
    gRiderBoardNumbers[6][2] = static_cast<tBoardNumber>(74);
    gRiderBoardNumbers[6][3] = static_cast<tBoardNumber>(75);
    gRiderBoardNumbers[6][4] = static_cast<tBoardNumber>(76);
    gRiderBoardNumbers[6][5] = static_cast<tBoardNumber>(77);
    gRiderBoardNumbers[6][6] = static_cast<tBoardNumber>(78);
    gRiderBoardNumbers[6][7] = static_cast<tBoardNumber>(79);
    gRiderBoardNumbers[6][8] = static_cast<tBoardNumber>(80);
    gRiderBoardNumbers[6][9] = static_cast<tBoardNumber>(81);
    gRiderBoardNumbers[6][10] = static_cast<tBoardNumber>(82);
    gRiderBoardNumbers[6][11] = static_cast<tBoardNumber>(83);
    gRiderBoardNumbers[7][0] = static_cast<tBoardNumber>(84);
    gRiderBoardNumbers[7][1] = static_cast<tBoardNumber>(85);
    gRiderBoardNumbers[7][2] = static_cast<tBoardNumber>(86);
    gRiderBoardNumbers[7][3] = static_cast<tBoardNumber>(87);
    gRiderBoardNumbers[7][4] = static_cast<tBoardNumber>(88);
    gRiderBoardNumbers[7][5] = static_cast<tBoardNumber>(89);
    gRiderBoardNumbers[7][6] = static_cast<tBoardNumber>(90);
    gRiderBoardNumbers[7][7] = static_cast<tBoardNumber>(91);
    gRiderBoardNumbers[7][8] = static_cast<tBoardNumber>(92);
    gRiderBoardNumbers[7][9] = static_cast<tBoardNumber>(93);
    gRiderBoardNumbers[7][10] = static_cast<tBoardNumber>(94);
    gRiderBoardNumbers[7][11] = static_cast<tBoardNumber>(95);
    gRiderBoardNumbers[8][0] = static_cast<tBoardNumber>(96);
    gRiderBoardNumbers[8][1] = static_cast<tBoardNumber>(97);
    gRiderBoardNumbers[8][2] = static_cast<tBoardNumber>(98);
    gRiderBoardNumbers[8][3] = static_cast<tBoardNumber>(99);
    gRiderBoardNumbers[8][4] = static_cast<tBoardNumber>(100);
    gRiderBoardNumbers[8][5] = static_cast<tBoardNumber>(101);
    gRiderBoardNumbers[8][6] = static_cast<tBoardNumber>(102);
    gRiderBoardNumbers[8][7] = static_cast<tBoardNumber>(103);
    gRiderBoardNumbers[8][8] = static_cast<tBoardNumber>(104);
    gRiderBoardNumbers[8][9] = static_cast<tBoardNumber>(105);
    gRiderBoardNumbers[8][10] = static_cast<tBoardNumber>(106);
    gRiderBoardNumbers[8][11] = static_cast<tBoardNumber>(107);
    gRiderBoardNumbers[9][0] = static_cast<tBoardNumber>(108);
    gRiderBoardNumbers[9][1] = static_cast<tBoardNumber>(109);
    gRiderBoardNumbers[9][2] = static_cast<tBoardNumber>(110);
    gRiderBoardNumbers[9][3] = static_cast<tBoardNumber>(111);
    gRiderBoardNumbers[9][4] = static_cast<tBoardNumber>(112);
    gRiderBoardNumbers[9][5] = static_cast<tBoardNumber>(113);
    gRiderBoardNumbers[9][6] = static_cast<tBoardNumber>(114);
    gRiderBoardNumbers[9][7] = static_cast<tBoardNumber>(115);
    gRiderBoardNumbers[9][8] = static_cast<tBoardNumber>(116);
    gRiderBoardNumbers[9][9] = static_cast<tBoardNumber>(117);
    gRiderBoardNumbers[9][10] = static_cast<tBoardNumber>(118);
    gRiderBoardNumbers[9][11] = static_cast<tBoardNumber>(119);
    gRiderBoardNumbers[10][0] = static_cast<tBoardNumber>(120);
    gRiderBoardNumbers[10][1] = static_cast<tBoardNumber>(121);
    gRiderBoardNumbers[10][2] = static_cast<tBoardNumber>(122);
    gRiderBoardNumbers[10][3] = static_cast<tBoardNumber>(123);
    gRiderBoardNumbers[10][4] = static_cast<tBoardNumber>(124);
    gRiderBoardNumbers[10][5] = static_cast<tBoardNumber>(125);
    gRiderBoardNumbers[10][6] = static_cast<tBoardNumber>(126);
    gRiderBoardNumbers[10][7] = static_cast<tBoardNumber>(127);
    gRiderBoardNumbers[10][8] = static_cast<tBoardNumber>(128);
    gRiderBoardNumbers[10][9] = static_cast<tBoardNumber>(129);
    gRiderBoardNumbers[10][10] = static_cast<tBoardNumber>(130);
    gRiderBoardNumbers[10][11] = static_cast<tBoardNumber>(131);
    gRiderBoardNumbers[11][0] = static_cast<tBoardNumber>(132);
    gRiderBoardNumbers[11][1] = static_cast<tBoardNumber>(133);
    gRiderBoardNumbers[11][2] = static_cast<tBoardNumber>(134);
    gRiderBoardNumbers[11][3] = static_cast<tBoardNumber>(135);
    gRiderBoardNumbers[11][4] = static_cast<tBoardNumber>(136);
    gRiderBoardNumbers[11][5] = static_cast<tBoardNumber>(137);
    gRiderBoardNumbers[11][6] = static_cast<tBoardNumber>(138);
    gRiderBoardNumbers[11][7] = static_cast<tBoardNumber>(139);
    gRiderBoardNumbers[11][8] = static_cast<tBoardNumber>(140);
    gRiderBoardNumbers[11][9] = static_cast<tBoardNumber>(141);
    gRiderBoardNumbers[11][10] = static_cast<tBoardNumber>(142);
    gRiderBoardNumbers[11][11] = static_cast<tBoardNumber>(143);
    for (int i = 0; i < 1; i++) {
        gCheatCharacters[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", _$_14cUnknown169E38);
#ifdef SKIP_ASM
cUnknown169E38::~cUnknown169E38()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", toggleCharacterCheat__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Flips the flag at index and clears the others.
void tAIUnknownTable::toggleCharacterCheat(int index)
{
    gCheatCharacters[index] ^= 1;
    for (int i = 0; i < 1; i++) {
        if (i != index) {
            gCheatCharacters[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", setupPlayer__14cUnknown169E38P19tAIUnknownTableSlotP15tAIUnknownEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a player.
void cUnknown169E38::setupPlayer(tAIUnknownTableSlot* slot, tAIUnknownEntry* entry)
{
    tAIUnknownSlotInfo* info = slot->Unknown14;
    const tAIUnknown331EA8* record = &riderRecord(info->Unknown00);
    const tBoardInfo* board = &riderBoard(info->Unknown00, info->Unknown10);
    tAIUnknownSlotExtra* extra = slot->Unknown18;
    bool raised = false;

    libc__strcpy_newlib_(entry->Name, slot->Name);
    entry->Unknown38 = record->Unknown00;
    entry->Unknown3C = record->Unknown00;
    entry->Unknown1E = record->Unknown20;
    entry->Unknown5C = static_cast<tEntryValue>(record->Unknown2C);
    entry->Unknown60 = record->Unknown24;
    entry->Unknown64 = record->Unknown34;
    entry->Unknown40 = info->Unknown04;
    entry->Unknown65 = slot->Id;
    entry->Unknown6C = slot->Unknown04;
    entry->Slot = D_0032B390.findSlot(slot->Id);
    entry->Unknown44 = board->Unknown08;
    entry->Unknown67 = entry->Unknown66 = -1;
    if (D_0032B390.Roster.Unknown320 == 6) {
        entry->Unknown78 = false;
        entry->Unknown7C = false;
    } else {
        entry->Unknown78 = D_003352A4;
        entry->Unknown7C = D_003352A8;
    }
    entry->Unknown70 = 0.0f;
    entry->Unknown80 = static_cast<tEntryValue>(2);
    entry->Unknown74 = D_0032B390.getRank(slot->Id);
    entry->Unknown4C = func_0016B1F8(record->Unknown00, info->Unknown0C);
    entry->Unknown50 = func_0016B220(record->Unknown00, info->Unknown0C);
    entry->Unknown54 = func_0016B248(record->Unknown00, info->Unknown0C);
    entry->Unknown58 = func_0016B270(record->Unknown00, info->Unknown0C);
    entry->Unknown48 = func_0016B1D0(record->Unknown00, info->Unknown10);
    if (gCheatCharacters[0]) {
        entry->Unknown80 = static_cast<tEntryValue>(0);
        entry->Unknown50 = static_cast<tEntryValue>(12);
        entry->Unknown54 = static_cast<tEntryValue>(12);
        entry->Unknown4C = static_cast<tEntryValue>(0x54);
        entry->Unknown58 = static_cast<tEntryValue>(12);
        entry->Unknown48 = static_cast<tEntryValue>(0x91);
        if (D_0032B390.Roster.Unknown320 != 6) {
            entry->Unknown3C = static_cast<tRiderId>(1);
            entry->Unknown60 = 0.8f;
        }
    }
    if (entry->Unknown80 != 2) {
        raised = true;
        entry->Unknown64 = 12;
    }
    if (gCheatMallora && entry->Unknown38 == 7) {
        entry->Unknown4C = static_cast<tEntryValue>(0x55);
        entry->Unknown48 = static_cast<tEntryValue>(0x90);
        raised = true;
    }

    // The sixteen values: the rider's own, raised by the player's stats and the board.
    unsigned char stats[4];
    MEM_copy(entry->Unknown0E, record->Unknown0C, 16);
    averageStats(stats, record->Unknown0C);
    for (int i = 0; i < 4; i++) {
        float bonus = board->Bonuses[i] * 0.2f;
        float amount;
        if (stats[i] == 100) {
            amount = 0.0f;
        } else {
            amount = static_cast<float>(extra->ScaledStats[i] - stats[i]) / static_cast<float>(100 - stats[i]);
        }
        for (int j = 0; j < kStatAttributes[i].Count; j++) {
            int index = kStatAttributes[i].Indices[j];
            float value = record->Unknown0C[index];
            if ((gCheatMaxAttrib || raised) && D_0032B390.getRoster()->Unknown320 != 6) {
                entry->Unknown0E[index] = record->StatScale[i];
            } else {
                entry->Unknown0E[index] = EA::Math::floatToInt(bonus + (value + amount * (100.0f - value)) * 0.8f);
            }
        }
    }
    for (int k = 0; k < 16; k++) {
        entry->Unknown0E[k] = EA::Math::floatToInt(entry->Unknown0E[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", setupComputer__14cUnknown169E38P16tAIUnknown331EA8P10tSlotValueP15tAIUnknownEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a rider of the computer, with a random outfit and board.
void cUnknown169E38::setupComputer(tAIUnknown331EA8* record, tSlotValue* value, tAIUnknownEntry* entry)
{
    libc__strcpy_newlib_(entry->Name, record->Unknown04);
    int outfit = BXrand() % 5;
    int board = BXrand() % 12;
    entry->Unknown38 = record->Unknown00;
    entry->Unknown3C = record->Unknown00;
    entry->Unknown1E = record->Unknown20;
    entry->Unknown60 = record->Unknown24;
    entry->Unknown40 = record->Unknown28;
    entry->Unknown5C = static_cast<tEntryValue>(record->Unknown2C);
    entry->Unknown44 = riderBoard(entry->Unknown38, board).Unknown08;
    entry->Unknown64 = record->Unknown34;
    entry->Unknown65 = -1;
    entry->Unknown66 = -1;
    entry->Unknown67 = -1;
    entry->Unknown70 = 0.0f;
    entry->Unknown74 = 0;
    entry->Unknown78 = false;
    entry->Unknown7C = false;
    entry->Unknown6C = -1;
    entry->Slot = -1;
    entry->Unknown80 = static_cast<tEntryValue>(2);
    entry->Unknown4C = func_0016B1F8(record->Unknown00, outfit);
    entry->Unknown50 = func_0016B220(record->Unknown00, outfit);
    entry->Unknown54 = func_0016B248(record->Unknown00, outfit);
    entry->Unknown58 = func_0016B270(record->Unknown00, outfit);
    entry->Unknown48 = func_0016B1D0(record->Unknown00, board);
    MEM_copy(entry->Unknown0E, record->Unknown0C, 16);
    if (value) {
        unsigned char stats[4];
        averageStats(stats, record->Unknown0C);
        float bonus = 0.0f;
        for (int i = 0; i < 4; i++) {
            float amount;
            if (stats[i] == 100) {
                amount = 0.0f;
            } else {
                amount = value->Unknown00 * 0.25f / static_cast<float>(100 - stats[i]);
            }
            if (amount > 1.0f) {
                amount = 1.0f;
            }
            for (int j = 0; j < kStatAttributes[i].Count; j++) {
                int index = kStatAttributes[i].Indices[j];
                float start = record->Unknown0C[index];
                if (gCheatMaxAttrib) {
                    entry->Unknown0E[index] = record->StatScale[i];
                } else {
                    entry->Unknown0E[index] = EA::Math::floatToInt(bonus + start + amount * (100.0f - start));
                }
            }
        }
    }
    for (int k = 0; k < 16; k++) {
        entry->Unknown0E[k] = EA::Math::floatToInt(entry->Unknown0E[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B1D0__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B1D0(int rider, int index)
{
    return static_cast<tEntryValue>(static_cast<int>(gRiderBoardNumbers[rider][index])); // no direct cast between enums
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B1F8__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B1F8(int rider, int index)
{
    return gRiderOptions[rider][index].Id;
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B220__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B220(int rider, int index)
{
    return static_cast<tEntryValue>(gRiderOptions[rider][index].Unknown08);
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B248__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B248(int rider, int index)
{
    return static_cast<tEntryValue>(gRiderOptions[rider][index].Unknown04);
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B270__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::func_0016B270(int rider, int index)
{
    return static_cast<tEntryValue>(gRiderOptions[rider][index].Unknown0C);
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", averageStats__14cUnknown169E38PUcPCUc);
#ifdef SKIP_ASM
void cUnknown169E38::averageStats(unsigned char* out, const unsigned char* values)
{
    for (int i = 0; i < 4; i++) {
        int count = kStatAttributes[i].Count;
        int sum = 0;
        for (int j = 0; j < count; j++) {
            sum += values[kStatAttributes[i].Indices[j]];
        }
        out[i] = sum / count;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B330__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Four texts of a course (unnamed), from the text table.
const unsigned short* tAIUnknownTable::func_0016B330(int course)
{
    switch (course) {
    case 0:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xEF);
    case 1:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x20C);
    case 2:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x2B);
    case 3:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x141);
    case 4:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x13B);
    case 5:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xD);
    case 6:
    case 9:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x1F1);
    case 8:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x224);
    case 7:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x241);
    case 11:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xC96);
    case 10:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x117);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B3F8__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_0016B3F8(int course)
{
    switch (course) {
    case 0:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xF2);
    case 1:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x20F);
    case 2:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x2E);
    case 3:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x144);
    case 4:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x13E);
    case 5:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x10);
    case 6:
    case 9:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x1F4);
    case 8:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x227);
    case 7:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x244);
    case 11:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xC98);
    case 10:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x119);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B4C0__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_0016B4C0(int course)
{
    switch (course) {
    case 0:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xF3);
    case 1:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x210);
    case 2:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x2F);
    case 3:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x145);
    case 4:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x13F);
    case 5:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x11);
    case 6:
    case 9:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x1F5);
    case 8:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x228);
    case 7:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x245);
    case 11:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xC97);
    case 10:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x11A);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B588__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_0016B588(int course)
{
    switch (course) {
    case 0:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xF1);
    case 1:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x20E);
    case 2:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x2D);
    case 3:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x143);
    case 4:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x13D);
    case 5:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xF);
    case 6:
    case 9:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x1F3);
    case 8:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x226);
    case 7:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x243);
    case 11:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xC94);
    case 10:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x118);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", getTrackNameId__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Three text ids and two factors of a course (unnamed).
int tAIUnknownTable::getTrackNameId(int course)
{
    switch (course) {
    case 0:
        return 0xE1D;
    case 1:
        return 0xE68;
    case 2:
        return 0xDF8;
    case 3:
        return 0xE3E;
    case 4:
        return 0xE3D;
    case 5:
        return 0xDF5;
    case 6:
    case 9:
        return 0xE65;
    case 8:
        return 0xE69;
    case 7:
        return 0xE6C;
    case 11:
        return 0xE6D;
    case 10:
        return 0xE1A;
    }
    return 0xE1D;
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B6D8__15tAIUnknownTablei);
#ifdef SKIP_ASM
float tAIUnknownTable::func_0016B6D8(int course)
{
    switch (course) {
    case 0:
        return 0.092f;
    case 1:
    case 8:
        return 0.92f;
    case 2:
        return 0.47f;
    case 3:
        return 0.12f;
    case 4:
        return 0.22f;
    case 5:
        return 0.035f;
    case 6:
    case 9:
        return 0.46f;
    case 7:
    case 11:
        return 0.08f;
    case 10:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B7B0__15tAIUnknownTablei);
#ifdef SKIP_ASM
float tAIUnknownTable::func_0016B7B0(int course)
{
    switch (course) {
    case 0:
        return 0.25f;
    case 1:
    case 3:
    case 8:
        return 0.38f;
    case 2:
    case 6:
    case 9:
        return 0.29f;
    case 4:
        return 0.34f;
    case 5:
        return 0.37f;
    case 7:
    case 11:
        return 0.2f;
    case 10:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B860__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B860(int course)
{
    switch (course) {
    case 0:
        return 0xF0;
    case 1:
        return 0x20D;
    case 2:
        return 0x2C;
    case 3:
        return 0x142;
    case 4:
        return 0x13C;
    case 5:
        return 0xE;
    case 6:
    case 9:
        return 0x1F2;
    case 8:
        return 0x225;
    case 7:
        return 0x242;
    case 11:
        return 0xD30;
    }
    return 0x242;
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B8E0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B8E0(int course)
{
    switch (course) {
    case 0:
        return 0xCCD;
    case 1:
        return 0xCCE;
    case 2:
        return 0xCCF;
    case 3:
        return 0xCD0;
    case 4:
        return 0xCD1;
    case 5:
        return 0xCD2;
    case 6:
    case 9:
        return 0xCD3;
    case 8:
        return 0xCD4;
    case 7:
        return 0xCD6;
    case 11:
        return 0xCD5;
    }
    return 0x240;
}
#endif

INCLUDE_ASM("_Unknown/tu_00169E38", func_0016B960__FPv);

INCLUDE_RODATA("_Unknown/tu_00169E38", D_0037ECE0);

INCLUDE_RODATA("_Unknown/tu_00169E38", kNumRaceVenues);

INCLUDE_RODATA("_Unknown/tu_00169E38", kNumShowoffVenues);

INCLUDE_RODATA("_Unknown/tu_00169E38", kNumVenues);
