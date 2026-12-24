#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "bx/bxutil.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "main/riderstats.h"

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
static tRiderOption gRiderOptions[12][7];
// Descriptive name: The board numbers of each rider.
static tBoardNumber gRiderBoardNumbers[12][12];
// Descriptive name: whether the riders walk without a board; nothing sets it.
extern bool gRidersWalk;
extern bool D_003352A8;
extern int gCheatMallora;
extern int gCheatCharacters[1];
extern bool gRiderOptionsPending; // set until the tables above are filled

#endif

// Which of a rider's sixteen values a stat averages. Size 0x10.
// Descriptive name: Which of a rider's sixteen abilities a stat averages.
struct tStatSources {
    /* 0x0 */ int Count;
    /* 0x4 */ int Indices[3];
};

#ifdef SKIP_ASM
extern tStatSources kStatAttributes[4];
#endif

#include "main/riderstats_data.inc"
#include "main/textids.h"

INCLUDE_ASM("main/riderstats", __14cUnknown169E38);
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

INCLUDE_ASM("main/riderstats", _$_14cUnknown169E38);
#ifdef SKIP_ASM
cUnknown169E38::~cUnknown169E38()
{
}
#endif

INCLUDE_ASM("main/riderstats", toggleCharacterCheat__9cGameDatai);
#ifdef SKIP_ASM
// Flips the flag at index and clears the others.
void cGameData::toggleCharacterCheat(int index)
{
    gCheatCharacters[index] ^= 1;
    for (int i = 0; i < 1; i++) {
        if (i != index) {
            gCheatCharacters[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("main/riderstats", setupPlayer__14cUnknown169E38P11tPlayerSlotP12tRosterEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a player.
void cUnknown169E38::setupPlayer(tPlayerSlot* slot, tRosterEntry* entry)
{
    tRiderSetup* info = slot->Info;
    const tRiderRecord* record = &riderRecord(info->Rider);
    const tBoardInfo* board = &riderBoard(info->Rider, info->Board);
    tRiderProgress* extra = slot->Progress;
    bool raised = false;

    libc__strcpy_newlib_(entry->Name, slot->Name);
    entry->Rider = record->Unknown00;
    entry->Unknown3C = record->Unknown00;
    entry->Weight = record->Unknown20;
    entry->TrickSet = static_cast<tEntryValue>(record->Unknown2C);
    entry->Scale = record->Unknown24;
    entry->Speaker = record->Unknown34;
    entry->IsGoofy = info->Unknown04;
    entry->SlotId = slot->Id;
    entry->PadConfig = slot->PadConfig;
    entry->Slot = gGameData.findSlot(slot->Id);
    entry->BoardKind = board->Unknown08;
    entry->Unknown67 = entry->Unknown66 = -1;
    if (gGameData.Roster.Mode == kGameModeLesson) {
        entry->Unknown78 = false;
        entry->Unknown7C = false;
    } else {
        entry->Unknown78 = gRidersWalk;
        entry->Unknown7C = D_003352A8;
    }
    entry->StartBoost = 0.0f;
    entry->Unknown80 = static_cast<tEntryValue>(2);
    entry->Rank = gGameData.getRank(slot->Id);
    entry->Unknown4C = getSuitTextureId(record->Unknown00, info->Outfit);
    entry->Unknown50 = getBodyModelId(record->Unknown00, info->Outfit);
    entry->Unknown54 = getHeadTextureId(record->Unknown00, info->Outfit);
    entry->Unknown58 = getHeadModelId(record->Unknown00, info->Outfit);
    entry->Unknown48 = getBoardTextureId(record->Unknown00, info->Board);
    if (gCheatCharacters[0]) {
        entry->Unknown80 = static_cast<tEntryValue>(0);
        entry->Unknown50 = static_cast<tEntryValue>(12);
        entry->Unknown54 = static_cast<tEntryValue>(12);
        entry->Unknown4C = static_cast<tEntryValue>(0x54);
        entry->Unknown58 = static_cast<tEntryValue>(12);
        entry->Unknown48 = static_cast<tEntryValue>(0x91);
        if (gGameData.Roster.Mode != kGameModeLesson) {
            entry->Unknown3C = static_cast<tRiderId>(1);
            entry->Scale = 0.8f;
        }
    }
    if (entry->Unknown80 != 2) {
        raised = true;
        entry->Speaker = 12;
    }
    if (gCheatMallora && entry->Rider == RIDER_ELISE) {
        entry->Unknown4C = static_cast<tEntryValue>(0x55);
        entry->Unknown48 = static_cast<tEntryValue>(0x90);
        raised = true;
    }

    // The sixteen values: the rider's own, raised by the player's stats and the board.
    unsigned char stats[4];
    MEM_copy(entry->Stats, record->Unknown0C, 16);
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
            if ((gCheatMaxAttrib || raised) && gGameData.getRoster()->Mode != kGameModeLesson) {
                entry->Stats[index] = record->StatScale[i];
            } else {
                entry->Stats[index] = EA::Math::floatToInt(bonus + (value + amount * (100.0f - value)) * 0.8f);
            }
        }
    }
    for (int k = 0; k < 16; k++) {
        entry->Stats[k] = EA::Math::floatToInt(entry->Stats[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("main/riderstats", setupComputer__14cUnknown169E38P12tRiderRecordP10tSlotValueP12tRosterEntry);
#ifdef SKIP_ASM
// Fills a roster entry for a rider of the computer, with a random outfit and board.
void cUnknown169E38::setupComputer(tRiderRecord* record, tSlotValue* value, tRosterEntry* entry)
{
    libc__strcpy_newlib_(entry->Name, record->Unknown04);
    int outfit = BXrand() % 5;
    int board = BXrand() % 12;
    entry->Rider = record->Unknown00;
    entry->Unknown3C = record->Unknown00;
    entry->Weight = record->Unknown20;
    entry->Scale = record->Unknown24;
    entry->IsGoofy = record->Unknown28;
    entry->TrickSet = static_cast<tEntryValue>(record->Unknown2C);
    entry->BoardKind = riderBoard(entry->Rider, board).Unknown08;
    entry->Speaker = record->Unknown34;
    entry->SlotId = -1;
    entry->Unknown66 = -1;
    entry->Unknown67 = -1;
    entry->StartBoost = 0.0f;
    entry->Rank = 0;
    entry->Unknown78 = false;
    entry->Unknown7C = false;
    entry->PadConfig = -1;
    entry->Slot = -1;
    entry->Unknown80 = static_cast<tEntryValue>(2);
    entry->Unknown4C = getSuitTextureId(record->Unknown00, outfit);
    entry->Unknown50 = getBodyModelId(record->Unknown00, outfit);
    entry->Unknown54 = getHeadTextureId(record->Unknown00, outfit);
    entry->Unknown58 = getHeadModelId(record->Unknown00, outfit);
    entry->Unknown48 = getBoardTextureId(record->Unknown00, board);
    MEM_copy(entry->Stats, record->Unknown0C, 16);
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
                    entry->Stats[index] = record->StatScale[i];
                } else {
                    entry->Stats[index] = EA::Math::floatToInt(bonus + start + amount * (100.0f - start));
                }
            }
        }
    }
    for (int k = 0; k < 16; k++) {
        entry->Stats[k] = EA::Math::floatToInt(entry->Stats[k]) * 255 / 100;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getBoardTextureId__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::getBoardTextureId(int rider, int index)
{
    return static_cast<tEntryValue>(static_cast<int>(gRiderBoardNumbers[rider][index])); // no direct cast between enums
}
#endif

INCLUDE_ASM("main/riderstats", getSuitTextureId__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::getSuitTextureId(int rider, int index)
{
    return gRiderOptions[rider][index].Id;
}
#endif

INCLUDE_ASM("main/riderstats", getBodyModelId__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::getBodyModelId(int rider, int index)
{
    return static_cast<tEntryValue>(gRiderOptions[rider][index].Unknown08);
}
#endif

INCLUDE_ASM("main/riderstats", getHeadTextureId__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::getHeadTextureId(int rider, int index)
{
    return static_cast<tEntryValue>(gRiderOptions[rider][index].Unknown04);
}
#endif

INCLUDE_ASM("main/riderstats", getHeadModelId__14cUnknown169E38ii);
#ifdef SKIP_ASM
tEntryValue cUnknown169E38::getHeadModelId(int rider, int index)
{
    return static_cast<tEntryValue>(gRiderOptions[rider][index].Unknown0C);
}
#endif

INCLUDE_ASM("main/riderstats", averageStats__14cUnknown169E38PUcPCUc);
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

INCLUDE_ASM("main/riderstats", func_0016B330__9cGameDatai);
#ifdef SKIP_ASM
// Four texts of a course (unnamed), from the text table.
const unsigned short* cGameData::func_0016B330(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kGaribaldi_difficulty);
    case kVenueSnowdream:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kSnowdream_difficulty);
    case kVenueElysiumAlps:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kElysium_difficulty);
    case kVenueMesablanca:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMesablanca_difficulty);
    case kVenueMerquryCity:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMerqueryCity_difficulty);
    case kVenueAlohaIceJam:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlohaIcejam_difficulty);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kPipedream_difficulty);
    case kVenueTokyoMegaplex:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTokyoMegaplex_difficulty);
    case kVenueUntracked:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kUntracked_difficulty);
    case kVenueAlaska:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlaska_difficulty);
    case kVenueTrickTutorial:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kInvalid_difficulty);
    }
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B3F8__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::func_0016B3F8(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kGaribaldi_location);
    case kVenueSnowdream:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kSnowdream_location);
    case kVenueElysiumAlps:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kElysium_location);
    case kVenueMesablanca:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMesablanca_location);
    case kVenueMerquryCity:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMerqueryCity_location);
    case kVenueAlohaIceJam:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlohaIcejam_location);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kPipedream_location);
    case kVenueTokyoMegaplex:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTokyoMegaplex_location);
    case kVenueUntracked:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kUntracked_location);
    case kVenueAlaska:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlaska_location);
    case kVenueTrickTutorial:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kInvalid_location);
    }
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B4C0__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::func_0016B4C0(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kGaribaldi_verticaldrop);
    case kVenueSnowdream:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kSnowdream_verticaldrop);
    case kVenueElysiumAlps:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kElysium_verticaldrop);
    case kVenueMesablanca:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMesablanca_verticaldrop);
    case kVenueMerquryCity:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMerqueryCity_verticaldrop);
    case kVenueAlohaIceJam:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlohaIcejam_verticaldrop);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kPipedream_verticaldrop);
    case kVenueTokyoMegaplex:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTokyoMegaplex_verticaldrop);
    case kVenueUntracked:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kUntracked_verticaldrop);
    case kVenueAlaska:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlaska_verticaldrop);
    case kVenueTrickTutorial:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kInvalid_verticaldrop);
    }
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B588__9cGameDatai);
#ifdef SKIP_ASM
const unsigned short* cGameData::func_0016B588(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kGaribaldi_length);
    case kVenueSnowdream:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kSnowdream_length);
    case kVenueElysiumAlps:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kElysium_length);
    case kVenueMesablanca:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMesablanca_length);
    case kVenueMerquryCity:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMerqueryCity_length);
    case kVenueAlohaIceJam:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlohaIcejam_length);
    case kVenuePipedream:
    case kVenueBigAirDome:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kPipedream_length);
    case kVenueTokyoMegaplex:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTokyoMegaplex_length);
    case kVenueUntracked:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kUntracked_length);
    case kVenueAlaska:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kAlaska_length);
    case kVenueTrickTutorial:
    default:
        return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kInvalid_length);
    }
}
#endif

INCLUDE_ASM("main/riderstats", getTrackNameId__9cGameDatai);
#ifdef SKIP_ASM
// Three text ids and two factors of a course (unnamed).
int cGameData::getTrackNameId(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return kGaribaldi_namenocaps;
    case kVenueSnowdream:
        return kSnowdream_namenocaps;
    case kVenueElysiumAlps:
        return kElysium_namenocaps;
    case kVenueMesablanca:
        return kMesablanca_namenocaps;
    case kVenueMerquryCity:
        return kMerqueryCity_namenocaps;
    case kVenueAlohaIceJam:
        return kAlohaIcejam_namenocaps;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return kPipedream_namenocaps;
    case kVenueTokyoMegaplex:
        return kTokyoMegaplex_namenocaps;
    case kVenueUntracked:
        return kUntracked_namenocaps;
    case kVenueAlaska:
        return kAlaska_namenocaps;
    case kVenueTrickTutorial:
        return kFETrickBook;
    }
    return kGaribaldi_namenocaps;
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B6D8__9cGameDatai);
#ifdef SKIP_ASM
float cGameData::func_0016B6D8(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return 0.092f;
    case kVenueSnowdream:
    case kVenueTokyoMegaplex:
        return 0.92f;
    case kVenueElysiumAlps:
        return 0.47f;
    case kVenueMesablanca:
        return 0.12f;
    case kVenueMerquryCity:
        return 0.22f;
    case kVenueAlohaIceJam:
        return 0.035f;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return 0.46f;
    case kVenueUntracked:
    case kVenueAlaska:
        return 0.08f;
    case kVenueTrickTutorial:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B7B0__9cGameDatai);
#ifdef SKIP_ASM
float cGameData::func_0016B7B0(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return 0.25f;
    case kVenueSnowdream:
    case kVenueMesablanca:
    case kVenueTokyoMegaplex:
        return 0.38f;
    case kVenueElysiumAlps:
    case kVenuePipedream:
    case kVenueBigAirDome:
        return 0.29f;
    case kVenueMerquryCity:
        return 0.34f;
    case kVenueAlohaIceJam:
        return 0.37f;
    case kVenueUntracked:
    case kVenueAlaska:
        return 0.2f;
    case kVenueTrickTutorial:
    default:
        return 0.05f;
    }
}
#endif

INCLUDE_ASM("main/riderstats", getLockedVenueTextId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getLockedVenueTextId(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return kGaribaldi_howtounlock;
    case kVenueSnowdream:
        return kSnowdream_howtounlock;
    case kVenueElysiumAlps:
        return kElysium_howtounlock;
    case kVenueMesablanca:
        return kMesablanca_howtounlock;
    case kVenueMerquryCity:
        return kMerqueryCity_howtounlock;
    case kVenueAlohaIceJam:
        return 0xE;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return kPipedream_howtounlock;
    case kVenueTokyoMegaplex:
        return kTokyoMegaplex_howtounlock;
    case kVenueUntracked:
        return kUntracked_howtounlock;
    case kVenueAlaska:
        return kAlaska_howtounlock;
    }
    return kUntracked_howtounlock;
}
#endif

INCLUDE_ASM("main/riderstats", getVenueHelpTextId__9cGameDatai);
#ifdef SKIP_ASM
int cGameData::getVenueHelpTextId(int course)
{
    switch (course) {
    case kVenueGaribaldi:
        return kFEHelp_Garibaldi;
    case kVenueSnowdream:
        return kFEHelp_Snowdream;
    case kVenueElysiumAlps:
        return kFEHelp_Elysium;
    case kVenueMesablanca:
        return kFEHelp_MesaBlanca;
    case kVenueMerquryCity:
        return kFEHelp_Merquery;
    case kVenueAlohaIceJam:
        return kFEHelp_Aloha;
    case kVenuePipedream:
    case kVenueBigAirDome:
        return kFEHelp_PipeDream;
    case kVenueTokyoMegaplex:
        return kFEHelp_Tokyo;
    case kVenueUntracked:
        return kFEHelp_Untracked;
    case kVenueAlaska:
        return kFEHelp_Alaska;
    }
    return kUntracked_description;
}
#endif

INCLUDE_ASM("main/riderstats", func_0016B960__FPv);
