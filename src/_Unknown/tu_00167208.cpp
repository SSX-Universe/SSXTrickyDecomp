#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "main/gamedata.h"
#include "_Unknown/tu_00167208.h"
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167208__18cAggressionManager);
#ifdef SKIP_ASM
void cAggressionManager::func_00167208()
{
    for (int i = 0; i < 12; i++) {
        for (int j = 0; j < 12; j++) {
            Relations[i][j].Unknown0 = 10;
            Relations[i][j].Unknown4 = 50;
            Relations[i][j].Unknown8 = 100;
            Relations[i][j].UnknownC = 0;
        }
    }

    Relations[0][0].Unknown0 = 66;
    Relations[0][0].Unknown4 = 50;
    Relations[0][0].Unknown8 = 100;
    Relations[0][0].UnknownC = 0;
    Relations[1][0].Unknown0 = 80;
    Relations[1][0].Unknown4 = 23;
    Relations[1][0].Unknown8 = 59;
    Relations[1][0].UnknownC = 0;
    Relations[2][0].Unknown0 = 33;
    Relations[2][0].Unknown4 = 66;
    Relations[2][0].Unknown8 = 100;
    Relations[2][0].UnknownC = 0;
    Relations[3][0].Unknown0 = 80;
    Relations[3][0].Unknown4 = 28;
    Relations[3][0].Unknown8 = 100;
    Relations[3][0].UnknownC = 0;
    Relations[4][0].Unknown0 = 66;
    Relations[4][0].Unknown4 = 65;
    Relations[4][0].Unknown8 = 100;
    Relations[4][0].UnknownC = 0;
    Relations[5][0].Unknown0 = 45;
    Relations[5][0].Unknown4 = 63;
    Relations[5][0].Unknown8 = 100;
    Relations[5][0].UnknownC = 0;
    Relations[6][0].Unknown0 = 33;
    Relations[6][0].Unknown4 = 65;
    Relations[6][0].Unknown8 = 100;
    Relations[6][0].UnknownC = 0;
    Relations[7][0].Unknown0 = 100;
    Relations[7][0].Unknown4 = 10;
    Relations[7][0].Unknown8 = 80;
    Relations[7][0].UnknownC = 1;
    Relations[8][0].Unknown0 = 50;
    Relations[8][0].Unknown4 = 70;
    Relations[8][0].Unknown8 = 100;
    Relations[8][0].UnknownC = 0;
    Relations[9][0].Unknown0 = 66;
    Relations[9][0].Unknown4 = 31;
    Relations[9][0].Unknown8 = 100;
    Relations[9][0].UnknownC = 0;
    Relations[10][0].Unknown0 = 100;
    Relations[10][0].Unknown4 = 10;
    Relations[10][0].Unknown8 = 59;
    Relations[10][0].UnknownC = 1;
    Relations[11][0].Unknown0 = 66;
    Relations[11][0].Unknown4 = 63;
    Relations[11][0].Unknown8 = 100;
    Relations[11][0].UnknownC = 0;
    Relations[0][1].Unknown0 = 80;
    Relations[0][1].Unknown4 = 34;
    Relations[0][1].Unknown8 = 100;
    Relations[0][1].UnknownC = 0;
    Relations[1][1].Unknown0 = 100;
    Relations[1][1].Unknown4 = 50;
    Relations[1][1].Unknown8 = 100;
    Relations[1][1].UnknownC = 0;
    Relations[2][1].Unknown0 = 100;
    Relations[2][1].Unknown4 = 61;
    Relations[2][1].Unknown8 = 100;
    Relations[2][1].UnknownC = 0;
    Relations[3][1].Unknown0 = 100;
    Relations[3][1].Unknown4 = 11;
    Relations[3][1].Unknown8 = 79;
    Relations[3][1].UnknownC = 1;
    Relations[4][1].Unknown0 = 66;
    Relations[4][1].Unknown4 = 65;
    Relations[4][1].Unknown8 = 100;
    Relations[4][1].UnknownC = 0;
    Relations[5][1].Unknown0 = 66;
    Relations[5][1].Unknown4 = 28;
    Relations[5][1].Unknown8 = 100;
    Relations[5][1].UnknownC = 0;
    Relations[6][1].Unknown0 = 60;
    Relations[6][1].Unknown4 = 65;
    Relations[6][1].Unknown8 = 100;
    Relations[6][1].UnknownC = 0;
    Relations[7][1].Unknown0 = 60;
    Relations[7][1].Unknown4 = 31;
    Relations[7][1].Unknown8 = 100;
    Relations[7][1].UnknownC = 0;
    Relations[8][1].Unknown0 = 36;
    Relations[8][1].Unknown4 = 82;
    Relations[8][1].Unknown8 = 100;
    Relations[8][1].UnknownC = 2;
    Relations[9][1].Unknown0 = 77;
    Relations[9][1].Unknown4 = 32;
    Relations[9][1].Unknown8 = 100;
    Relations[9][1].UnknownC = 0;
    Relations[10][1].Unknown0 = 90;
    Relations[10][1].Unknown4 = 24;
    Relations[10][1].Unknown8 = 59;
    Relations[10][1].UnknownC = 0;
    Relations[11][1].Unknown0 = 66;
    Relations[11][1].Unknown4 = 28;
    Relations[11][1].Unknown8 = 100;
    Relations[11][1].UnknownC = 0;
    Relations[0][2].Unknown0 = 33;
    Relations[0][2].Unknown4 = 62;
    Relations[0][2].Unknown8 = 100;
    Relations[0][2].UnknownC = 0;
    Relations[1][2].Unknown0 = 56;
    Relations[1][2].Unknown4 = 30;
    Relations[1][2].Unknown8 = 79;
    Relations[1][2].UnknownC = 0;
    Relations[2][2].Unknown0 = 100;
    Relations[2][2].Unknown4 = 50;
    Relations[2][2].Unknown8 = 100;
    Relations[2][2].UnknownC = 0;
    Relations[3][2].Unknown0 = 33;
    Relations[3][2].Unknown4 = 70;
    Relations[3][2].Unknown8 = 100;
    Relations[3][2].UnknownC = 0;
    Relations[4][2].Unknown0 = 33;
    Relations[4][2].Unknown4 = 70;
    Relations[4][2].Unknown8 = 100;
    Relations[4][2].UnknownC = 0;
    Relations[5][2].Unknown0 = 33;
    Relations[5][2].Unknown4 = 70;
    Relations[5][2].Unknown8 = 100;
    Relations[5][2].UnknownC = 0;
    Relations[6][2].Unknown0 = 90;
    Relations[6][2].Unknown4 = 15;
    Relations[6][2].Unknown8 = 79;
    Relations[6][2].UnknownC = 1;
    Relations[7][2].Unknown0 = 15;
    Relations[7][2].Unknown4 = 70;
    Relations[7][2].Unknown8 = 100;
    Relations[7][2].UnknownC = 0;
    Relations[8][2].Unknown0 = 50;
    Relations[8][2].Unknown4 = 70;
    Relations[8][2].Unknown8 = 100;
    Relations[8][2].UnknownC = 0;
    Relations[9][2].Unknown0 = 16;
    Relations[9][2].Unknown4 = 82;
    Relations[9][2].Unknown8 = 100;
    Relations[9][2].UnknownC = 2;
    Relations[10][2].Unknown0 = 15;
    Relations[10][2].Unknown4 = 83;
    Relations[10][2].Unknown8 = 100;
    Relations[10][2].UnknownC = 2;
    Relations[11][2].Unknown0 = 33;
    Relations[11][2].Unknown4 = 68;
    Relations[11][2].Unknown8 = 100;
    Relations[11][2].UnknownC = 0;
    Relations[0][3].Unknown0 = 85;
    Relations[0][3].Unknown4 = 30;
    Relations[0][3].Unknown8 = 100;
    Relations[0][3].UnknownC = 0;
    Relations[1][3].Unknown0 = 80;
    Relations[1][3].Unknown4 = 22;
    Relations[1][3].Unknown8 = 59;
    Relations[1][3].UnknownC = 0;
    Relations[2][3].Unknown0 = 16;
    Relations[2][3].Unknown4 = 83;
    Relations[2][3].Unknown8 = 100;
    Relations[2][3].UnknownC = 2;
    Relations[3][3].Unknown0 = 100;
    Relations[3][3].Unknown4 = 50;
    Relations[3][3].Unknown8 = 100;
    Relations[3][3].UnknownC = 0;
    Relations[4][3].Unknown0 = 44;
    Relations[4][3].Unknown4 = 65;
    Relations[4][3].Unknown8 = 100;
    Relations[4][3].UnknownC = 0;
    Relations[5][3].Unknown0 = 50;
    Relations[5][3].Unknown4 = 37;
    Relations[5][3].Unknown8 = 100;
    Relations[5][3].UnknownC = 0;
    Relations[6][3].Unknown0 = 48;
    Relations[6][3].Unknown4 = 68;
    Relations[6][3].Unknown8 = 100;
    Relations[6][3].UnknownC = 0;
    Relations[7][3].Unknown0 = 33;
    Relations[7][3].Unknown4 = 68;
    Relations[7][3].Unknown8 = 100;
    Relations[7][3].UnknownC = 0;
    Relations[8][3].Unknown0 = 50;
    Relations[8][3].Unknown4 = 70;
    Relations[8][3].Unknown8 = 100;
    Relations[8][3].UnknownC = 0;
    Relations[9][3].Unknown0 = 50;
    Relations[9][3].Unknown4 = 70;
    Relations[9][3].Unknown8 = 100;
    Relations[9][3].UnknownC = 0;
    Relations[10][3].Unknown0 = 70;
    Relations[10][3].Unknown4 = 25;
    Relations[10][3].Unknown8 = 79;
    Relations[10][3].UnknownC = 0;
    Relations[11][3].Unknown0 = 66;
    Relations[11][3].Unknown4 = 68;
    Relations[11][3].Unknown8 = 100;
    Relations[11][3].UnknownC = 0;
    Relations[0][4].Unknown0 = 16;
    Relations[0][4].Unknown4 = 82;
    Relations[0][4].Unknown8 = 100;
    Relations[0][4].UnknownC = 2;
    Relations[1][4].Unknown0 = 71;
    Relations[1][4].Unknown4 = 27;
    Relations[1][4].Unknown8 = 59;
    Relations[1][4].UnknownC = 0;
    Relations[2][4].Unknown0 = 33;
    Relations[2][4].Unknown4 = 67;
    Relations[2][4].Unknown8 = 100;
    Relations[2][4].UnknownC = 0;
    Relations[3][4].Unknown0 = 16;
    Relations[3][4].Unknown4 = 81;
    Relations[3][4].Unknown8 = 100;
    Relations[3][4].UnknownC = 2;
    Relations[4][4].Unknown0 = 66;
    Relations[4][4].Unknown4 = 60;
    Relations[4][4].Unknown8 = 100;
    Relations[4][4].UnknownC = 0;
    Relations[5][4].Unknown0 = 95;
    Relations[5][4].Unknown4 = 10;
    Relations[5][4].Unknown8 = 79;
    Relations[5][4].UnknownC = 1;
    Relations[6][4].Unknown0 = 50;
    Relations[6][4].Unknown4 = 67;
    Relations[6][4].Unknown8 = 100;
    Relations[6][4].UnknownC = 0;
    Relations[7][4].Unknown0 = 33;
    Relations[7][4].Unknown4 = 69;
    Relations[7][4].Unknown8 = 100;
    Relations[7][4].UnknownC = 0;
    Relations[8][4].Unknown0 = 50;
    Relations[8][4].Unknown4 = 70;
    Relations[8][4].Unknown8 = 100;
    Relations[8][4].UnknownC = 0;
    Relations[9][4].Unknown0 = 87;
    Relations[9][4].Unknown4 = 22;
    Relations[9][4].Unknown8 = 100;
    Relations[9][4].UnknownC = 0;
    Relations[10][4].Unknown0 = 68;
    Relations[10][4].Unknown4 = 62;
    Relations[10][4].Unknown8 = 80;
    Relations[10][4].UnknownC = 0;
    Relations[11][4].Unknown0 = 66;
    Relations[11][4].Unknown4 = 25;
    Relations[11][4].Unknown8 = 100;
    Relations[11][4].UnknownC = 0;
    Relations[0][5].Unknown0 = 66;
    Relations[0][5].Unknown4 = 63;
    Relations[0][5].Unknown8 = 100;
    Relations[0][5].UnknownC = 0;
    Relations[1][5].Unknown0 = 66;
    Relations[1][5].Unknown4 = 25;
    Relations[1][5].Unknown8 = 59;
    Relations[1][5].UnknownC = 0;
    Relations[2][5].Unknown0 = 59;
    Relations[2][5].Unknown4 = 66;
    Relations[2][5].Unknown8 = 100;
    Relations[2][5].UnknownC = 0;
    Relations[3][5].Unknown0 = 71;
    Relations[3][5].Unknown4 = 30;
    Relations[3][5].Unknown8 = 100;
    Relations[3][5].UnknownC = 0;
    Relations[4][5].Unknown0 = 99;
    Relations[4][5].Unknown4 = 10;
    Relations[4][5].Unknown8 = 79;
    Relations[4][5].UnknownC = 1;
    Relations[5][5].Unknown0 = 66;
    Relations[5][5].Unknown4 = 50;
    Relations[5][5].Unknown8 = 100;
    Relations[5][5].UnknownC = 0;
    Relations[6][5].Unknown0 = 59;
    Relations[6][5].Unknown4 = 64;
    Relations[6][5].Unknown8 = 100;
    Relations[6][5].UnknownC = 0;
    Relations[7][5].Unknown0 = 33;
    Relations[7][5].Unknown4 = 67;
    Relations[7][5].Unknown8 = 100;
    Relations[7][5].UnknownC = 0;
    Relations[8][5].Unknown0 = 66;
    Relations[8][5].Unknown4 = 19;
    Relations[8][5].Unknown8 = 79;
    Relations[8][5].UnknownC = 1;
    Relations[9][5].Unknown0 = 59;
    Relations[9][5].Unknown4 = 69;
    Relations[9][5].Unknown8 = 100;
    Relations[9][5].UnknownC = 0;
    Relations[10][5].Unknown0 = 88;
    Relations[10][5].Unknown4 = 35;
    Relations[10][5].Unknown8 = 79;
    Relations[10][5].UnknownC = 0;
    Relations[11][5].Unknown0 = 95;
    Relations[11][5].Unknown4 = 23;
    Relations[11][5].Unknown8 = 100;
    Relations[11][5].UnknownC = 0;
    Relations[0][6].Unknown0 = 33;
    Relations[0][6].Unknown4 = 62;
    Relations[0][6].Unknown8 = 100;
    Relations[0][6].UnknownC = 0;
    Relations[1][6].Unknown0 = 55;
    Relations[1][6].Unknown4 = 37;
    Relations[1][6].Unknown8 = 79;
    Relations[1][6].UnknownC = 0;
    Relations[2][6].Unknown0 = 93;
    Relations[2][6].Unknown4 = 18;
    Relations[2][6].Unknown8 = 79;
    Relations[2][6].UnknownC = 1;
    Relations[3][6].Unknown0 = 33;
    Relations[3][6].Unknown4 = 70;
    Relations[3][6].Unknown8 = 100;
    Relations[3][6].UnknownC = 0;
    Relations[4][6].Unknown0 = 16;
    Relations[4][6].Unknown4 = 83;
    Relations[4][6].Unknown8 = 100;
    Relations[4][6].UnknownC = 2;
    Relations[5][6].Unknown0 = 16;
    Relations[5][6].Unknown4 = 83;
    Relations[5][6].Unknown8 = 100;
    Relations[5][6].UnknownC = 2;
    Relations[6][6].Unknown0 = 66;
    Relations[6][6].Unknown4 = 60;
    Relations[6][6].Unknown8 = 100;
    Relations[6][6].UnknownC = 0;
    Relations[7][6].Unknown0 = 33;
    Relations[7][6].Unknown4 = 65;
    Relations[7][6].Unknown8 = 100;
    Relations[7][6].UnknownC = 0;
    Relations[8][6].Unknown0 = 50;
    Relations[8][6].Unknown4 = 70;
    Relations[8][6].Unknown8 = 100;
    Relations[8][6].UnknownC = 0;
    Relations[9][6].Unknown0 = 33;
    Relations[9][6].Unknown4 = 65;
    Relations[9][6].Unknown8 = 100;
    Relations[9][6].UnknownC = 0;
    Relations[10][6].Unknown0 = 60;
    Relations[10][6].Unknown4 = 50;
    Relations[10][6].Unknown8 = 79;
    Relations[10][6].UnknownC = 0;
    Relations[11][6].Unknown0 = 33;
    Relations[11][6].Unknown4 = 63;
    Relations[11][6].Unknown8 = 100;
    Relations[11][6].UnknownC = 0;
    Relations[0][7].Unknown0 = 100;
    Relations[0][7].Unknown4 = 10;
    Relations[0][7].Unknown8 = 80;
    Relations[0][7].UnknownC = 1;
    Relations[1][7].Unknown0 = 62;
    Relations[1][7].Unknown4 = 27;
    Relations[1][7].Unknown8 = 79;
    Relations[1][7].UnknownC = 0;
    Relations[2][7].Unknown0 = 66;
    Relations[2][7].Unknown4 = 68;
    Relations[2][7].Unknown8 = 100;
    Relations[2][7].UnknownC = 0;
    Relations[3][7].Unknown0 = 50;
    Relations[3][7].Unknown4 = 65;
    Relations[3][7].Unknown8 = 100;
    Relations[3][7].UnknownC = 0;
    Relations[4][7].Unknown0 = 50;
    Relations[4][7].Unknown4 = 65;
    Relations[4][7].Unknown8 = 100;
    Relations[4][7].UnknownC = 0;
    Relations[5][7].Unknown0 = 33;
    Relations[5][7].Unknown4 = 70;
    Relations[5][7].Unknown8 = 100;
    Relations[5][7].UnknownC = 0;
    Relations[6][7].Unknown0 = 66;
    Relations[6][7].Unknown4 = 28;
    Relations[6][7].Unknown8 = 100;
    Relations[6][7].UnknownC = 0;
    Relations[7][7].Unknown0 = 66;
    Relations[7][7].Unknown4 = 60;
    Relations[7][7].Unknown8 = 100;
    Relations[7][7].UnknownC = 0;
    Relations[8][7].Unknown0 = 50;
    Relations[8][7].Unknown4 = 70;
    Relations[8][7].Unknown8 = 100;
    Relations[8][7].UnknownC = 0;
    Relations[9][7].Unknown0 = 28;
    Relations[9][7].Unknown4 = 65;
    Relations[9][7].Unknown8 = 100;
    Relations[9][7].UnknownC = 0;
    Relations[10][7].Unknown0 = 50;
    Relations[10][7].Unknown4 = 21;
    Relations[10][7].Unknown8 = 80;
    Relations[10][7].UnknownC = 0;
    Relations[11][7].Unknown0 = 16;
    Relations[11][7].Unknown4 = 82;
    Relations[11][7].Unknown8 = 100;
    Relations[11][7].UnknownC = 2;
    Relations[0][8].Unknown0 = 35;
    Relations[0][8].Unknown4 = 63;
    Relations[0][8].Unknown8 = 100;
    Relations[0][8].UnknownC = 0;
    Relations[1][8].Unknown0 = 20;
    Relations[1][8].Unknown4 = 82;
    Relations[1][8].Unknown8 = 100;
    Relations[1][8].UnknownC = 2;
    Relations[2][8].Unknown0 = 50;
    Relations[2][8].Unknown4 = 40;
    Relations[2][8].Unknown8 = 100;
    Relations[2][8].UnknownC = 0;
    Relations[3][8].Unknown0 = 60;
    Relations[3][8].Unknown4 = 65;
    Relations[3][8].Unknown8 = 100;
    Relations[3][8].UnknownC = 0;
    Relations[4][8].Unknown0 = 66;
    Relations[4][8].Unknown4 = 68;
    Relations[4][8].Unknown8 = 100;
    Relations[4][8].UnknownC = 0;
    Relations[5][8].Unknown0 = 45;
    Relations[5][8].Unknown4 = 63;
    Relations[5][8].Unknown8 = 100;
    Relations[5][8].UnknownC = 0;
    Relations[6][8].Unknown0 = 50;
    Relations[6][8].Unknown4 = 66;
    Relations[6][8].Unknown8 = 100;
    Relations[6][8].UnknownC = 0;
    Relations[7][8].Unknown0 = 33;
    Relations[7][8].Unknown4 = 68;
    Relations[7][8].Unknown8 = 100;
    Relations[7][8].UnknownC = 0;
    Relations[8][8].Unknown0 = 66;
    Relations[8][8].Unknown4 = 60;
    Relations[8][8].Unknown8 = 100;
    Relations[8][8].UnknownC = 0;
    Relations[9][8].Unknown0 = 50;
    Relations[9][8].Unknown4 = 64;
    Relations[9][8].Unknown8 = 100;
    Relations[9][8].UnknownC = 0;
    Relations[10][8].Unknown0 = 63;
    Relations[10][8].Unknown4 = 65;
    Relations[10][8].Unknown8 = 79;
    Relations[10][8].UnknownC = 0;
    Relations[11][8].Unknown0 = 50;
    Relations[11][8].Unknown4 = 62;
    Relations[11][8].Unknown8 = 100;
    Relations[11][8].UnknownC = 0;
    Relations[0][9].Unknown0 = 70;
    Relations[0][9].Unknown4 = 33;
    Relations[0][9].Unknown8 = 100;
    Relations[0][9].UnknownC = 0;
    Relations[1][9].Unknown0 = 66;
    Relations[1][9].Unknown4 = 25;
    Relations[1][9].Unknown8 = 59;
    Relations[1][9].UnknownC = 0;
    Relations[2][9].Unknown0 = 57;
    Relations[2][9].Unknown4 = 69;
    Relations[2][9].Unknown8 = 100;
    Relations[2][9].UnknownC = 0;
    Relations[3][9].Unknown0 = 79;
    Relations[3][9].Unknown4 = 62;
    Relations[3][9].Unknown8 = 100;
    Relations[3][9].UnknownC = 0;
    Relations[4][9].Unknown0 = 87;
    Relations[4][9].Unknown4 = 24;
    Relations[4][9].Unknown8 = 100;
    Relations[4][9].UnknownC = 0;
    Relations[5][9].Unknown0 = 81;
    Relations[5][9].Unknown4 = 22;
    Relations[5][9].Unknown8 = 100;
    Relations[5][9].UnknownC = 0;
    Relations[6][9].Unknown0 = 66;
    Relations[6][9].Unknown4 = 65;
    Relations[6][9].Unknown8 = 100;
    Relations[6][9].UnknownC = 0;
    Relations[7][9].Unknown0 = 33;
    Relations[7][9].Unknown4 = 68;
    Relations[7][9].Unknown8 = 100;
    Relations[7][9].UnknownC = 0;
    Relations[8][9].Unknown0 = 50;
    Relations[8][9].Unknown4 = 70;
    Relations[8][9].Unknown8 = 100;
    Relations[8][9].UnknownC = 0;
    Relations[9][9].Unknown0 = 66;
    Relations[9][9].Unknown4 = 50;
    Relations[9][9].Unknown8 = 100;
    Relations[9][9].UnknownC = 0;
    Relations[10][9].Unknown0 = 80;
    Relations[10][9].Unknown4 = 30;
    Relations[10][9].Unknown8 = 59;
    Relations[10][9].UnknownC = 0;
    Relations[11][9].Unknown0 = 99;
    Relations[11][9].Unknown4 = 13;
    Relations[11][9].Unknown8 = 79;
    Relations[11][9].UnknownC = 1;
    Relations[0][10].Unknown0 = 66;
    Relations[0][10].Unknown4 = 35;
    Relations[0][10].Unknown8 = 100;
    Relations[0][10].UnknownC = 0;
    Relations[1][10].Unknown0 = 100;
    Relations[1][10].Unknown4 = 10;
    Relations[1][10].Unknown8 = 59;
    Relations[1][10].UnknownC = 1;
    Relations[2][10].Unknown0 = 54;
    Relations[2][10].Unknown4 = 65;
    Relations[2][10].Unknown8 = 100;
    Relations[2][10].UnknownC = 0;
    Relations[3][10].Unknown0 = 66;
    Relations[3][10].Unknown4 = 23;
    Relations[3][10].Unknown8 = 100;
    Relations[3][10].UnknownC = 0;
    Relations[4][10].Unknown0 = 50;
    Relations[4][10].Unknown4 = 64;
    Relations[4][10].Unknown8 = 100;
    Relations[4][10].UnknownC = 0;
    Relations[5][10].Unknown0 = 66;
    Relations[5][10].Unknown4 = 33;
    Relations[5][10].Unknown8 = 100;
    Relations[5][10].UnknownC = 0;
    Relations[6][10].Unknown0 = 16;
    Relations[6][10].Unknown4 = 82;
    Relations[6][10].Unknown8 = 100;
    Relations[6][10].UnknownC = 2;
    Relations[7][10].Unknown0 = 66;
    Relations[7][10].Unknown4 = 27;
    Relations[7][10].Unknown8 = 100;
    Relations[7][10].UnknownC = 0;
    Relations[8][10].Unknown0 = 50;
    Relations[8][10].Unknown4 = 67;
    Relations[8][10].Unknown8 = 100;
    Relations[8][10].UnknownC = 0;
    Relations[9][10].Unknown0 = 66;
    Relations[9][10].Unknown4 = 26;
    Relations[9][10].Unknown8 = 100;
    Relations[9][10].UnknownC = 0;
    Relations[10][10].Unknown0 = 66;
    Relations[10][10].Unknown4 = 50;
    Relations[10][10].Unknown8 = 100;
    Relations[10][10].UnknownC = 0;
    Relations[11][10].Unknown0 = 86;
    Relations[11][10].Unknown4 = 26;
    Relations[11][10].Unknown8 = 100;
    Relations[11][10].UnknownC = 0;
    Relations[0][11].Unknown0 = 66;
    Relations[0][11].Unknown4 = 62;
    Relations[0][11].Unknown8 = 100;
    Relations[0][11].UnknownC = 0;
    Relations[1][11].Unknown0 = 70;
    Relations[1][11].Unknown4 = 24;
    Relations[1][11].Unknown8 = 59;
    Relations[1][11].UnknownC = 0;
    Relations[2][11].Unknown0 = 50;
    Relations[2][11].Unknown4 = 64;
    Relations[2][11].Unknown8 = 100;
    Relations[2][11].UnknownC = 0;
    Relations[3][11].Unknown0 = 60;
    Relations[3][11].Unknown4 = 62;
    Relations[3][11].Unknown8 = 100;
    Relations[3][11].UnknownC = 0;
    Relations[4][11].Unknown0 = 83;
    Relations[4][11].Unknown4 = 27;
    Relations[4][11].Unknown8 = 100;
    Relations[4][11].UnknownC = 0;
    Relations[5][11].Unknown0 = 75;
    Relations[5][11].Unknown4 = 23;
    Relations[5][11].Unknown8 = 100;
    Relations[5][11].UnknownC = 0;
    Relations[6][11].Unknown0 = 70;
    Relations[6][11].Unknown4 = 25;
    Relations[6][11].Unknown8 = 100;
    Relations[6][11].UnknownC = 0;
    Relations[7][11].Unknown0 = 15;
    Relations[7][11].Unknown4 = 83;
    Relations[7][11].Unknown8 = 100;
    Relations[7][11].UnknownC = 2;
    Relations[8][11].Unknown0 = 50;
    Relations[8][11].Unknown4 = 70;
    Relations[8][11].Unknown8 = 100;
    Relations[8][11].UnknownC = 0;
    Relations[9][11].Unknown0 = 100;
    Relations[9][11].Unknown4 = 10;
    Relations[9][11].Unknown8 = 79;
    Relations[9][11].UnknownC = 1;
    Relations[10][11].Unknown0 = 80;
    Relations[10][11].Unknown4 = 24;
    Relations[10][11].Unknown8 = 59;
    Relations[10][11].UnknownC = 0;
    Relations[11][11].Unknown0 = 66;
    Relations[11][11].Unknown4 = 50;
    Relations[11][11].Unknown8 = 100;
    Relations[11][11].UnknownC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167D98__Fv);
#ifdef SKIP_ASM
void func_00167D98()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167DA0__18cAggressionManagerii);
#ifdef SKIP_ASM
int cAggressionManager::func_00167DA0(int first, int second)
{
    return Relations[first][second].Unknown4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167DC0__18cAggressionManagerii);
#ifdef SKIP_ASM
int cAggressionManager::func_00167DC0(int first, int second)
{
    return Relations[first][second].Unknown0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167DE0__18cAggressionManagerii);
#ifdef SKIP_ASM
int cAggressionManager::func_00167DE0(int first, int second)
{
    return Relations[first][second].Unknown8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167E00__18cAggressionManagerii);
#ifdef SKIP_ASM
int cAggressionManager::func_00167E00(int first, int second)
{
    return Relations[first][second].UnknownC;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167E20__18cAggressionManageri);
#ifdef SKIP_ASM
// The rider this one has a relation of 1 with, 12 for none.
int cAggressionManager::func_00167E20(int rider)
{
    int other = 12;
    for (int i = 0; i < 12; i++) {
        if (Relations[rider][i].UnknownC == 1) {
            other = i;
        }
    }
    return other;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167E60__18cAggressionManageri);
#ifdef SKIP_ASM
// The rider this one has a relation of 2 with, 12 for none.
int cAggressionManager::func_00167E60(int rider)
{
    int other = 12;
    for (int i = 0; i < 12; i++) {
        if (Relations[rider][i].UnknownC == 2) {
            other = i;
        }
    }
    return other;
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00167EA0__18cAggressionManageriP15tAIUnknownEntryP19tAIUnknownTableSlot);
#ifdef SKIP_ASM
// Fills in how each entry's rider gets on with the others.
void cAggressionManager::func_00167EA0(int count, tAIUnknownEntry* entries, tAIUnknownTableSlot* slots)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            int first = entries[i].Unknown38;
            int second = entries[j].Unknown38;
            if (entries[j].Unknown65 >= 0) {
                entries[i].Unknown20[j].Unknown0 = slots[D_0032B390.func_00166550(entries[j].Unknown65)].Unknown18->Values[first].Unknown04;
            } else {
                entries[i].Unknown20[j].Unknown0 = func_00167DA0(first, second);
            }
            entries[i].Unknown20[j].Unknown1 = func_00167DE0(first, second);
            entries[i].Unknown20[j].Unknown2 = func_00167DC0(first, second);
            entries[i].Unknown20[j].Unknown3 = func_00167E00(first, second);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00168028__18cAggressionManageriP15tAIUnknownEntry);
#ifdef SKIP_ASM
void cAggressionManager::func_00168028(int count, tAIUnknownEntry* entries)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            switch (entries[i].Unknown20[j].Unknown3) {
            case 1:
                entries[i].Unknown20[j].Unknown0 -= 3;
                break;
            case 2:
                entries[i].Unknown20[j].Unknown0--;
                break;
            case 0:
                entries[i].Unknown20[j].Unknown0 -= 2;
                break;
            }
            if (entries[i].Unknown20[j].Unknown0 < 0) {
                entries[i].Unknown20[j].Unknown0 = 0;
            }
            // The two riders are named, as in func_00167EA0: the match needs it (96.6% without).
            int rider = entries[i].Unknown38;
            int other = entries[j].Unknown38;
            int start = func_00167DA0(rider, other);
            if (entries[i].Unknown20[j].Unknown0 < start) {
                entries[i].Unknown20[j].Unknown0 = start;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_00168180__18cAggressionManageriP15tAIUnknownEntry);
#ifdef SKIP_ASM
void cAggressionManager::func_00168180(int count, tAIUnknownEntry* entries)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            switch (entries[i].Unknown20[j].Unknown3) {
            case 1:
                entries[i].Unknown20[j].Unknown0 -= 3;
                break;
            case 2:
                entries[i].Unknown20[j].Unknown0--;
                break;
            case 0:
                entries[i].Unknown20[j].Unknown0 -= 2;
                break;
            }
            if (entries[i].Unknown20[j].Unknown0 < 0) {
                entries[i].Unknown20[j].Unknown0 = 0;
            }
            // The two riders are named, as in func_00167EA0: the match needs it (96.6% without).
            int rider = entries[i].Unknown38;
            int other = entries[j].Unknown38;
            int start = func_00167DA0(rider, other);
            if (entries[i].Unknown20[j].Unknown0 < start) {
                entries[i].Unknown20[j].Unknown0 = start;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", func_001682D8__Fv);
#ifdef SKIP_ASM
void func_001682D8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00167208", _GLOBAL_$I$func_00167208__18cAggressionManager);
