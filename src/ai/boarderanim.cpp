#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "math/eamath.h"
#include "ai/boardersequence.h"
#include "bx/bxutil.h"
#endif
#include "ai/boarderanim.h"

#ifdef SKIP_ASM
extern int gAnimMapReady;

// The tables initAnimMap fills.
// Descriptive name: The variants of each sequence that has several.
static tRiderSequenceVariants gSequenceVariants[767];  // kind 3: its variants in gVariantAnims
// Descriptive name: The animation of each variant, for each kind of board.
static int gVariantAnims[49][3];                   // like gBoardSequenceAnims, for each variant
// Descriptive name: The animation of each sequence that has only one.
static int gSequenceAnims[767];                     // kind 2: the animation
// Descriptive name: The animation of each sequence, for each kind of board.
static int gBoardSequenceAnims[767][3];                  // kind 0: the animation for each value of cBoarder's 0x420
// Descriptive name: The animation of each rider, by sequence.
static int gRiderSequenceAnims[767][12];                 // kind 1: the animation for each rider
#endif

INCLUDE_ASM("ai/boarderanim", mapAIDToGAD__FiP8cBoarder);
#ifdef SKIP_ASM
int mapAIDToGAD(int id, cBoarder* rider)
{
    tRiderSequenceKind source = gRiderSequenceInfo[id].Kind;
    if (source == KIND_BOARD) {
        return gBoardSequenceAnims[id][rider->BoardKind];
    } else if (source == KIND_RIDER) {
        if (rider->Entry->Unknown3C < 12) {
            return gRiderSequenceAnims[id][rider->Entry->Unknown3C];
        }
        return 0x585;
    } else if (source == KIND_RANDOM) {
        tRiderSequenceVariants range = gSequenceVariants[id];
        int variant = range.First + _AIrand() % range.Count; // the match needs the name: 97.9% without
        return gVariantAnims[variant][rider->BoardKind];
    }
    return gSequenceAnims[id];
}
#endif

INCLUDE_ASM("ai/boarderanim", initAnimMap__Fv);
#ifdef SKIP_ASM
// Descriptive name: adds a variant to a sequence of kind 3. A macro, because retail computes the first variant's address at run
// time; an inline function that takes the counter by reference has it folded to a constant.
#define ADD_VARIANT(variant, id, animation0, animation1, animation2) \
    { \
        gVariantAnims[variant][0] = animation0; \
        gVariantAnims[variant][1] = animation1; \
        gVariantAnims[variant][2] = animation2; \
        if (gSequenceVariants[id].Count == 0) { \
            gRiderSequenceInfo[id].Kind = KIND_RANDOM; \
            gSequenceVariants[id].First = variant; \
        } \
        gSequenceVariants[id].Count++; \
        variant++; \
    }

void initAnimMap()
{
    gSequenceAnims[0] = 796;
    gRiderSequenceInfo[0].Kind = KIND_SINGLE;
    gSequenceAnims[751] = 797;
    gRiderSequenceInfo[751].Kind = KIND_SINGLE;
    gSequenceAnims[1] = 905;
    gRiderSequenceInfo[1].Kind = KIND_SINGLE;
    gSequenceAnims[2] = 906;
    gRiderSequenceInfo[2].Kind = KIND_SINGLE;
    gSequenceAnims[3] = 907;
    gRiderSequenceInfo[3].Kind = KIND_SINGLE;
    gSequenceAnims[4] = 908;
    gRiderSequenceInfo[4].Kind = KIND_SINGLE;
    gSequenceAnims[5] = 909;
    gRiderSequenceInfo[5].Kind = KIND_SINGLE;
    gSequenceAnims[6] = 910;
    gRiderSequenceInfo[6].Kind = KIND_SINGLE;
    gSequenceAnims[7] = 911;
    gRiderSequenceInfo[7].Kind = KIND_SINGLE;
    gSequenceAnims[8] = 912;
    gRiderSequenceInfo[8].Kind = KIND_SINGLE;
    gSequenceAnims[9] = 913;
    gRiderSequenceInfo[9].Kind = KIND_SINGLE;
    gSequenceAnims[10] = 914;
    gRiderSequenceInfo[10].Kind = KIND_SINGLE;
    gSequenceAnims[11] = 915;
    gRiderSequenceInfo[11].Kind = KIND_SINGLE;
    gSequenceAnims[12] = 916;
    gRiderSequenceInfo[12].Kind = KIND_SINGLE;
    gSequenceAnims[13] = 917;
    gRiderSequenceInfo[13].Kind = KIND_SINGLE;
    gSequenceAnims[14] = 918;
    gRiderSequenceInfo[14].Kind = KIND_SINGLE;
    gSequenceAnims[15] = 919;
    gRiderSequenceInfo[15].Kind = KIND_SINGLE;
    gSequenceAnims[16] = 920;
    gRiderSequenceInfo[16].Kind = KIND_SINGLE;
    gSequenceAnims[17] = 921;
    gRiderSequenceInfo[17].Kind = KIND_SINGLE;
    gSequenceAnims[18] = 922;
    gRiderSequenceInfo[18].Kind = KIND_SINGLE;
    gSequenceAnims[19] = 923;
    gRiderSequenceInfo[19].Kind = KIND_SINGLE;
    gSequenceAnims[20] = 924;
    gRiderSequenceInfo[20].Kind = KIND_SINGLE;
    gSequenceAnims[21] = 925;
    gRiderSequenceInfo[21].Kind = KIND_SINGLE;
    gSequenceAnims[22] = 926;
    gRiderSequenceInfo[22].Kind = KIND_SINGLE;
    gSequenceAnims[23] = 927;
    gRiderSequenceInfo[23].Kind = KIND_SINGLE;
    gSequenceAnims[24] = 928;
    gRiderSequenceInfo[24].Kind = KIND_SINGLE;
    gSequenceAnims[25] = 929;
    gRiderSequenceInfo[25].Kind = KIND_SINGLE;
    gSequenceAnims[26] = 930;
    gRiderSequenceInfo[26].Kind = KIND_SINGLE;
    gSequenceAnims[27] = 931;
    gRiderSequenceInfo[27].Kind = KIND_SINGLE;
    gSequenceAnims[28] = 932;
    gRiderSequenceInfo[28].Kind = KIND_SINGLE;
    gSequenceAnims[29] = 933;
    gRiderSequenceInfo[29].Kind = KIND_SINGLE;
    gSequenceAnims[30] = 934;
    gRiderSequenceInfo[30].Kind = KIND_SINGLE;
    gSequenceAnims[31] = 935;
    gRiderSequenceInfo[31].Kind = KIND_SINGLE;
    gSequenceAnims[32] = 936;
    gRiderSequenceInfo[32].Kind = KIND_SINGLE;
    gSequenceAnims[33] = 937;
    gRiderSequenceInfo[33].Kind = KIND_SINGLE;
    gSequenceAnims[34] = 938;
    gRiderSequenceInfo[34].Kind = KIND_SINGLE;
    gSequenceAnims[35] = 939;
    gRiderSequenceInfo[35].Kind = KIND_SINGLE;
    gSequenceAnims[36] = 940;
    gRiderSequenceInfo[36].Kind = KIND_SINGLE;
    gSequenceAnims[37] = 941;
    gRiderSequenceInfo[37].Kind = KIND_SINGLE;
    gSequenceAnims[38] = 942;
    gRiderSequenceInfo[38].Kind = KIND_SINGLE;
    gSequenceAnims[39] = 943;
    gRiderSequenceInfo[39].Kind = KIND_SINGLE;
    gSequenceAnims[40] = 944;
    gRiderSequenceInfo[40].Kind = KIND_SINGLE;
    gSequenceAnims[41] = 945;
    gRiderSequenceInfo[41].Kind = KIND_SINGLE;
    gSequenceAnims[42] = 946;
    gRiderSequenceInfo[42].Kind = KIND_SINGLE;
    gSequenceAnims[43] = 947;
    gRiderSequenceInfo[43].Kind = KIND_SINGLE;
    gSequenceAnims[44] = 948;
    gRiderSequenceInfo[44].Kind = KIND_SINGLE;
    gSequenceAnims[45] = 949;
    gRiderSequenceInfo[45].Kind = KIND_SINGLE;
    gSequenceAnims[46] = 950;
    gRiderSequenceInfo[46].Kind = KIND_SINGLE;
    gSequenceAnims[47] = 951;
    gRiderSequenceInfo[47].Kind = KIND_SINGLE;
    gSequenceAnims[48] = 952;
    gRiderSequenceInfo[48].Kind = KIND_SINGLE;
    gSequenceAnims[49] = 953;
    gRiderSequenceInfo[49].Kind = KIND_SINGLE;
    gSequenceAnims[50] = 954;
    gRiderSequenceInfo[50].Kind = KIND_SINGLE;
    gSequenceAnims[51] = 955;
    gRiderSequenceInfo[51].Kind = KIND_SINGLE;
    gSequenceAnims[52] = 956;
    gRiderSequenceInfo[52].Kind = KIND_SINGLE;
    gSequenceAnims[53] = 957;
    gRiderSequenceInfo[53].Kind = KIND_SINGLE;
    gSequenceAnims[54] = 958;
    gRiderSequenceInfo[54].Kind = KIND_SINGLE;
    gSequenceAnims[55] = 959;
    gRiderSequenceInfo[55].Kind = KIND_SINGLE;
    gSequenceAnims[56] = 960;
    gRiderSequenceInfo[56].Kind = KIND_SINGLE;
    gSequenceAnims[57] = 961;
    gRiderSequenceInfo[57].Kind = KIND_SINGLE;
    gSequenceAnims[58] = 962;
    gRiderSequenceInfo[58].Kind = KIND_SINGLE;
    gSequenceAnims[59] = 963;
    gRiderSequenceInfo[59].Kind = KIND_SINGLE;
    gSequenceAnims[60] = 964;
    gRiderSequenceInfo[60].Kind = KIND_SINGLE;
    gSequenceAnims[61] = 965;
    gRiderSequenceInfo[61].Kind = KIND_SINGLE;
    gSequenceAnims[62] = 966;
    gRiderSequenceInfo[62].Kind = KIND_SINGLE;
    gSequenceAnims[63] = 967;
    gRiderSequenceInfo[63].Kind = KIND_SINGLE;
    gSequenceAnims[64] = 968;
    gRiderSequenceInfo[64].Kind = KIND_SINGLE;
    gSequenceAnims[65] = 969;
    gRiderSequenceInfo[65].Kind = KIND_SINGLE;
    gSequenceAnims[66] = 970;
    gRiderSequenceInfo[66].Kind = KIND_SINGLE;
    gSequenceAnims[67] = 971;
    gRiderSequenceInfo[67].Kind = KIND_SINGLE;
    gSequenceAnims[68] = 972;
    gRiderSequenceInfo[68].Kind = KIND_SINGLE;
    gSequenceAnims[69] = 973;
    gRiderSequenceInfo[69].Kind = KIND_SINGLE;
    gSequenceAnims[70] = 974;
    gRiderSequenceInfo[70].Kind = KIND_SINGLE;
    gSequenceAnims[71] = 975;
    gRiderSequenceInfo[71].Kind = KIND_SINGLE;
    gSequenceAnims[72] = 976;
    gRiderSequenceInfo[72].Kind = KIND_SINGLE;
    gSequenceAnims[73] = 977;
    gRiderSequenceInfo[73].Kind = KIND_SINGLE;
    gSequenceAnims[74] = 978;
    gRiderSequenceInfo[74].Kind = KIND_SINGLE;
    gSequenceAnims[75] = 979;
    gRiderSequenceInfo[75].Kind = KIND_SINGLE;
    gSequenceAnims[76] = 980;
    gRiderSequenceInfo[76].Kind = KIND_SINGLE;
    gSequenceAnims[77] = 981;
    gRiderSequenceInfo[77].Kind = KIND_SINGLE;
    gSequenceAnims[78] = 982;
    gRiderSequenceInfo[78].Kind = KIND_SINGLE;
    gSequenceAnims[79] = 983;
    gRiderSequenceInfo[79].Kind = KIND_SINGLE;
    gSequenceAnims[80] = 984;
    gRiderSequenceInfo[80].Kind = KIND_SINGLE;
    gSequenceAnims[81] = 985;
    gRiderSequenceInfo[81].Kind = KIND_SINGLE;
    gSequenceAnims[82] = 986;
    gRiderSequenceInfo[82].Kind = KIND_SINGLE;
    gSequenceAnims[83] = 987;
    gRiderSequenceInfo[83].Kind = KIND_SINGLE;
    gSequenceAnims[84] = 988;
    gRiderSequenceInfo[84].Kind = KIND_SINGLE;
    gSequenceAnims[85] = 989;
    gRiderSequenceInfo[85].Kind = KIND_SINGLE;
    gSequenceAnims[86] = 990;
    gRiderSequenceInfo[86].Kind = KIND_SINGLE;
    gSequenceAnims[87] = 991;
    gRiderSequenceInfo[87].Kind = KIND_SINGLE;
    gSequenceAnims[88] = 992;
    gRiderSequenceInfo[88].Kind = KIND_SINGLE;
    gSequenceAnims[89] = 993;
    gRiderSequenceInfo[89].Kind = KIND_SINGLE;
    gSequenceAnims[90] = 994;
    gRiderSequenceInfo[90].Kind = KIND_SINGLE;
    gSequenceAnims[91] = 995;
    gRiderSequenceInfo[91].Kind = KIND_SINGLE;
    gSequenceAnims[92] = 996;
    gRiderSequenceInfo[92].Kind = KIND_SINGLE;
    gSequenceAnims[93] = 997;
    gRiderSequenceInfo[93].Kind = KIND_SINGLE;
    gSequenceAnims[94] = 998;
    gRiderSequenceInfo[94].Kind = KIND_SINGLE;
    gSequenceAnims[95] = 999;
    gRiderSequenceInfo[95].Kind = KIND_SINGLE;
    gSequenceAnims[96] = 1000;
    gRiderSequenceInfo[96].Kind = KIND_SINGLE;
    gSequenceAnims[97] = 1001;
    gRiderSequenceInfo[97].Kind = KIND_SINGLE;
    gSequenceAnims[98] = 1002;
    gRiderSequenceInfo[98].Kind = KIND_SINGLE;
    gSequenceAnims[99] = 1003;
    gRiderSequenceInfo[99].Kind = KIND_SINGLE;
    gSequenceAnims[100] = 1004;
    gRiderSequenceInfo[100].Kind = KIND_SINGLE;
    gSequenceAnims[101] = 1005;
    gRiderSequenceInfo[101].Kind = KIND_SINGLE;
    gSequenceAnims[102] = 1006;
    gRiderSequenceInfo[102].Kind = KIND_SINGLE;
    gSequenceAnims[103] = 1007;
    gRiderSequenceInfo[103].Kind = KIND_SINGLE;
    gSequenceAnims[104] = 1008;
    gRiderSequenceInfo[104].Kind = KIND_SINGLE;
    gSequenceAnims[105] = 1009;
    gRiderSequenceInfo[105].Kind = KIND_SINGLE;
    gSequenceAnims[106] = 1010;
    gRiderSequenceInfo[106].Kind = KIND_SINGLE;
    gSequenceAnims[107] = 1011;
    gRiderSequenceInfo[107].Kind = KIND_SINGLE;
    gSequenceAnims[108] = 1012;
    gRiderSequenceInfo[108].Kind = KIND_SINGLE;
    gSequenceAnims[109] = 1013;
    gRiderSequenceInfo[109].Kind = KIND_SINGLE;
    gSequenceAnims[110] = 1014;
    gRiderSequenceInfo[110].Kind = KIND_SINGLE;
    gSequenceAnims[111] = 1015;
    gRiderSequenceInfo[111].Kind = KIND_SINGLE;
    gSequenceAnims[112] = 1016;
    gRiderSequenceInfo[112].Kind = KIND_SINGLE;
    gSequenceAnims[113] = 1017;
    gRiderSequenceInfo[113].Kind = KIND_SINGLE;
    gSequenceAnims[114] = 1018;
    gRiderSequenceInfo[114].Kind = KIND_SINGLE;
    gSequenceAnims[115] = 1019;
    gRiderSequenceInfo[115].Kind = KIND_SINGLE;
    gSequenceAnims[116] = 1020;
    gRiderSequenceInfo[116].Kind = KIND_SINGLE;
    gSequenceAnims[117] = 1021;
    gRiderSequenceInfo[117].Kind = KIND_SINGLE;
    gSequenceAnims[118] = 1022;
    gRiderSequenceInfo[118].Kind = KIND_SINGLE;
    gSequenceAnims[119] = 1023;
    gRiderSequenceInfo[119].Kind = KIND_SINGLE;
    gSequenceAnims[120] = 1024;
    gRiderSequenceInfo[120].Kind = KIND_SINGLE;
    gSequenceAnims[121] = 1025;
    gRiderSequenceInfo[121].Kind = KIND_SINGLE;
    gSequenceAnims[122] = 1026;
    gRiderSequenceInfo[122].Kind = KIND_SINGLE;
    gSequenceAnims[123] = 1027;
    gRiderSequenceInfo[123].Kind = KIND_SINGLE;
    gSequenceAnims[124] = 1028;
    gRiderSequenceInfo[124].Kind = KIND_SINGLE;
    gSequenceAnims[125] = 1029;
    gRiderSequenceInfo[125].Kind = KIND_SINGLE;
    gSequenceAnims[126] = 1030;
    gRiderSequenceInfo[126].Kind = KIND_SINGLE;
    gSequenceAnims[127] = 1031;
    gRiderSequenceInfo[127].Kind = KIND_SINGLE;
    gSequenceAnims[128] = 1032;
    gRiderSequenceInfo[128].Kind = KIND_SINGLE;
    gSequenceAnims[129] = 1033;
    gRiderSequenceInfo[129].Kind = KIND_SINGLE;
    gSequenceAnims[130] = 1034;
    gRiderSequenceInfo[130].Kind = KIND_SINGLE;
    gSequenceAnims[131] = 1035;
    gRiderSequenceInfo[131].Kind = KIND_SINGLE;
    gSequenceAnims[132] = 1036;
    gRiderSequenceInfo[132].Kind = KIND_SINGLE;
    gSequenceAnims[133] = 1037;
    gRiderSequenceInfo[133].Kind = KIND_SINGLE;
    gSequenceAnims[134] = 1038;
    gRiderSequenceInfo[134].Kind = KIND_SINGLE;
    gSequenceAnims[135] = 1039;
    gRiderSequenceInfo[135].Kind = KIND_SINGLE;
    gSequenceAnims[136] = 1040;
    gRiderSequenceInfo[136].Kind = KIND_SINGLE;
    gSequenceAnims[137] = 1041;
    gRiderSequenceInfo[137].Kind = KIND_SINGLE;
    gSequenceAnims[138] = 1042;
    gRiderSequenceInfo[138].Kind = KIND_SINGLE;
    gSequenceAnims[139] = 1043;
    gRiderSequenceInfo[139].Kind = KIND_SINGLE;
    gSequenceAnims[140] = 1044;
    gRiderSequenceInfo[140].Kind = KIND_SINGLE;
    gSequenceAnims[141] = 1045;
    gRiderSequenceInfo[141].Kind = KIND_SINGLE;
    gSequenceAnims[142] = 1046;
    gRiderSequenceInfo[142].Kind = KIND_SINGLE;
    gSequenceAnims[143] = 1047;
    gRiderSequenceInfo[143].Kind = KIND_SINGLE;
    gSequenceAnims[144] = 1048;
    gRiderSequenceInfo[144].Kind = KIND_SINGLE;
    gSequenceAnims[145] = 1049;
    gRiderSequenceInfo[145].Kind = KIND_SINGLE;
    gSequenceAnims[146] = 1050;
    gRiderSequenceInfo[146].Kind = KIND_SINGLE;
    gSequenceAnims[147] = 1051;
    gRiderSequenceInfo[147].Kind = KIND_SINGLE;
    gSequenceAnims[148] = 1052;
    gRiderSequenceInfo[148].Kind = KIND_SINGLE;
    gSequenceAnims[149] = 1053;
    gRiderSequenceInfo[149].Kind = KIND_SINGLE;
    gSequenceAnims[150] = 1054;
    gRiderSequenceInfo[150].Kind = KIND_SINGLE;
    gSequenceAnims[151] = 1055;
    gRiderSequenceInfo[151].Kind = KIND_SINGLE;
    gSequenceAnims[152] = 1056;
    gRiderSequenceInfo[152].Kind = KIND_SINGLE;
    gSequenceAnims[153] = 1057;
    gRiderSequenceInfo[153].Kind = KIND_SINGLE;
    gSequenceAnims[154] = 1058;
    gRiderSequenceInfo[154].Kind = KIND_SINGLE;
    gSequenceAnims[155] = 1059;
    gRiderSequenceInfo[155].Kind = KIND_SINGLE;
    gSequenceAnims[156] = 1060;
    gRiderSequenceInfo[156].Kind = KIND_SINGLE;
    gSequenceAnims[157] = 1061;
    gRiderSequenceInfo[157].Kind = KIND_SINGLE;
    gSequenceAnims[158] = 1062;
    gRiderSequenceInfo[158].Kind = KIND_SINGLE;
    gSequenceAnims[159] = 1063;
    gRiderSequenceInfo[159].Kind = KIND_SINGLE;
    gSequenceAnims[160] = 1064;
    gRiderSequenceInfo[160].Kind = KIND_SINGLE;
    gSequenceAnims[161] = 1065;
    gRiderSequenceInfo[161].Kind = KIND_SINGLE;
    gSequenceAnims[162] = 1066;
    gRiderSequenceInfo[162].Kind = KIND_SINGLE;
    gSequenceAnims[163] = 1067;
    gRiderSequenceInfo[163].Kind = KIND_SINGLE;
    gSequenceAnims[164] = 1068;
    gRiderSequenceInfo[164].Kind = KIND_SINGLE;
    gSequenceAnims[165] = 1069;
    gRiderSequenceInfo[165].Kind = KIND_SINGLE;
    gSequenceAnims[166] = 1070;
    gRiderSequenceInfo[166].Kind = KIND_SINGLE;
    gSequenceAnims[167] = 1071;
    gRiderSequenceInfo[167].Kind = KIND_SINGLE;
    gSequenceAnims[168] = 1072;
    gRiderSequenceInfo[168].Kind = KIND_SINGLE;
    gSequenceAnims[169] = 1073;
    gRiderSequenceInfo[169].Kind = KIND_SINGLE;
    gSequenceAnims[170] = 1074;
    gRiderSequenceInfo[170].Kind = KIND_SINGLE;
    gSequenceAnims[171] = 1075;
    gRiderSequenceInfo[171].Kind = KIND_SINGLE;
    gSequenceAnims[172] = 1076;
    gRiderSequenceInfo[172].Kind = KIND_SINGLE;
    gSequenceAnims[173] = 1077;
    gRiderSequenceInfo[173].Kind = KIND_SINGLE;
    gSequenceAnims[174] = 1078;
    gRiderSequenceInfo[174].Kind = KIND_SINGLE;
    gSequenceAnims[175] = 1079;
    gRiderSequenceInfo[175].Kind = KIND_SINGLE;
    gSequenceAnims[176] = 1080;
    gRiderSequenceInfo[176].Kind = KIND_SINGLE;
    gSequenceAnims[177] = 1081;
    gRiderSequenceInfo[177].Kind = KIND_SINGLE;
    gSequenceAnims[178] = 1082;
    gRiderSequenceInfo[178].Kind = KIND_SINGLE;
    gSequenceAnims[179] = 1083;
    gRiderSequenceInfo[179].Kind = KIND_SINGLE;
    gSequenceAnims[180] = 1084;
    gRiderSequenceInfo[180].Kind = KIND_SINGLE;
    gSequenceAnims[181] = 1085;
    gRiderSequenceInfo[181].Kind = KIND_SINGLE;
    gSequenceAnims[182] = 1086;
    gRiderSequenceInfo[182].Kind = KIND_SINGLE;
    gSequenceAnims[183] = 1087;
    gRiderSequenceInfo[183].Kind = KIND_SINGLE;
    gSequenceAnims[184] = 1088;
    gRiderSequenceInfo[184].Kind = KIND_SINGLE;
    gSequenceAnims[185] = 1089;
    gRiderSequenceInfo[185].Kind = KIND_SINGLE;
    gSequenceAnims[186] = 1090;
    gRiderSequenceInfo[186].Kind = KIND_SINGLE;
    gSequenceAnims[187] = 1091;
    gRiderSequenceInfo[187].Kind = KIND_SINGLE;
    gSequenceAnims[188] = 1092;
    gRiderSequenceInfo[188].Kind = KIND_SINGLE;
    gSequenceAnims[189] = 1093;
    gRiderSequenceInfo[189].Kind = KIND_SINGLE;
    gSequenceAnims[190] = 1094;
    gRiderSequenceInfo[190].Kind = KIND_SINGLE;
    gSequenceAnims[191] = 1095;
    gRiderSequenceInfo[191].Kind = KIND_SINGLE;
    gSequenceAnims[192] = 1096;
    gRiderSequenceInfo[192].Kind = KIND_SINGLE;
    gSequenceAnims[193] = 1097;
    gRiderSequenceInfo[193].Kind = KIND_SINGLE;
    gSequenceAnims[194] = 1098;
    gRiderSequenceInfo[194].Kind = KIND_SINGLE;
    gSequenceAnims[195] = 1099;
    gRiderSequenceInfo[195].Kind = KIND_SINGLE;
    gSequenceAnims[196] = 1100;
    gRiderSequenceInfo[196].Kind = KIND_SINGLE;
    gSequenceAnims[197] = 1101;
    gRiderSequenceInfo[197].Kind = KIND_SINGLE;
    gSequenceAnims[198] = 1102;
    gRiderSequenceInfo[198].Kind = KIND_SINGLE;
    gSequenceAnims[199] = 1103;
    gRiderSequenceInfo[199].Kind = KIND_SINGLE;
    gSequenceAnims[200] = 1104;
    gRiderSequenceInfo[200].Kind = KIND_SINGLE;
    gSequenceAnims[201] = 1105;
    gRiderSequenceInfo[201].Kind = KIND_SINGLE;
    gSequenceAnims[202] = 1106;
    gRiderSequenceInfo[202].Kind = KIND_SINGLE;
    gSequenceAnims[203] = 1107;
    gRiderSequenceInfo[203].Kind = KIND_SINGLE;
    gSequenceAnims[204] = 1108;
    gRiderSequenceInfo[204].Kind = KIND_SINGLE;
    gSequenceAnims[205] = 1109;
    gRiderSequenceInfo[205].Kind = KIND_SINGLE;
    gSequenceAnims[206] = 1110;
    gRiderSequenceInfo[206].Kind = KIND_SINGLE;
    gSequenceAnims[207] = 1111;
    gRiderSequenceInfo[207].Kind = KIND_SINGLE;
    gSequenceAnims[208] = 1112;
    gRiderSequenceInfo[208].Kind = KIND_SINGLE;
    gSequenceAnims[209] = 1113;
    gRiderSequenceInfo[209].Kind = KIND_SINGLE;
    gSequenceAnims[210] = 1114;
    gRiderSequenceInfo[210].Kind = KIND_SINGLE;
    gSequenceAnims[211] = 1115;
    gRiderSequenceInfo[211].Kind = KIND_SINGLE;
    gSequenceAnims[212] = 1116;
    gRiderSequenceInfo[212].Kind = KIND_SINGLE;
    gSequenceAnims[213] = 1117;
    gRiderSequenceInfo[213].Kind = KIND_SINGLE;
    gSequenceAnims[214] = 1118;
    gRiderSequenceInfo[214].Kind = KIND_SINGLE;
    gSequenceAnims[215] = 1119;
    gRiderSequenceInfo[215].Kind = KIND_SINGLE;
    gSequenceAnims[216] = 1120;
    gRiderSequenceInfo[216].Kind = KIND_SINGLE;
    gSequenceAnims[217] = 1121;
    gRiderSequenceInfo[217].Kind = KIND_SINGLE;
    gSequenceAnims[218] = 1122;
    gRiderSequenceInfo[218].Kind = KIND_SINGLE;
    gSequenceAnims[219] = 1123;
    gRiderSequenceInfo[219].Kind = KIND_SINGLE;
    gSequenceAnims[220] = 1124;
    gRiderSequenceInfo[220].Kind = KIND_SINGLE;
    gSequenceAnims[221] = 1125;
    gRiderSequenceInfo[221].Kind = KIND_SINGLE;
    gSequenceAnims[222] = 1126;
    gRiderSequenceInfo[222].Kind = KIND_SINGLE;
    gSequenceAnims[223] = 1127;
    gRiderSequenceInfo[223].Kind = KIND_SINGLE;
    gSequenceAnims[224] = 1128;
    gRiderSequenceInfo[224].Kind = KIND_SINGLE;
    gSequenceAnims[225] = 1129;
    gRiderSequenceInfo[225].Kind = KIND_SINGLE;
    gSequenceAnims[226] = 1130;
    gRiderSequenceInfo[226].Kind = KIND_SINGLE;
    gSequenceAnims[227] = 1131;
    gRiderSequenceInfo[227].Kind = KIND_SINGLE;
    gSequenceAnims[228] = 1132;
    gRiderSequenceInfo[228].Kind = KIND_SINGLE;
    gSequenceAnims[229] = 1133;
    gRiderSequenceInfo[229].Kind = KIND_SINGLE;
    gSequenceAnims[230] = 1134;
    gRiderSequenceInfo[230].Kind = KIND_SINGLE;
    gSequenceAnims[231] = 1135;
    gRiderSequenceInfo[231].Kind = KIND_SINGLE;
    gSequenceAnims[232] = 1136;
    gRiderSequenceInfo[232].Kind = KIND_SINGLE;
    gSequenceAnims[233] = 1137;
    gRiderSequenceInfo[233].Kind = KIND_SINGLE;
    gSequenceAnims[234] = 1138;
    gRiderSequenceInfo[234].Kind = KIND_SINGLE;
    gSequenceAnims[235] = 1139;
    gRiderSequenceInfo[235].Kind = KIND_SINGLE;
    gSequenceAnims[236] = 1140;
    gRiderSequenceInfo[236].Kind = KIND_SINGLE;
    gSequenceAnims[237] = 1141;
    gRiderSequenceInfo[237].Kind = KIND_SINGLE;
    gSequenceAnims[238] = 1142;
    gRiderSequenceInfo[238].Kind = KIND_SINGLE;
    gSequenceAnims[239] = 1143;
    gRiderSequenceInfo[239].Kind = KIND_SINGLE;
    gSequenceAnims[240] = 1144;
    gRiderSequenceInfo[240].Kind = KIND_SINGLE;
    gSequenceAnims[241] = 1145;
    gRiderSequenceInfo[241].Kind = KIND_SINGLE;
    gSequenceAnims[242] = 1146;
    gRiderSequenceInfo[242].Kind = KIND_SINGLE;
    gSequenceAnims[243] = 1147;
    gRiderSequenceInfo[243].Kind = KIND_SINGLE;
    gSequenceAnims[244] = 1148;
    gRiderSequenceInfo[244].Kind = KIND_SINGLE;
    gSequenceAnims[245] = 1149;
    gRiderSequenceInfo[245].Kind = KIND_SINGLE;
    gSequenceAnims[246] = 1150;
    gRiderSequenceInfo[246].Kind = KIND_SINGLE;
    gSequenceAnims[247] = 1151;
    gRiderSequenceInfo[247].Kind = KIND_SINGLE;
    gSequenceAnims[248] = 1152;
    gRiderSequenceInfo[248].Kind = KIND_SINGLE;
    gSequenceAnims[249] = 1153;
    gRiderSequenceInfo[249].Kind = KIND_SINGLE;
    gSequenceAnims[250] = 1154;
    gRiderSequenceInfo[250].Kind = KIND_SINGLE;
    gSequenceAnims[251] = 1155;
    gRiderSequenceInfo[251].Kind = KIND_SINGLE;
    gSequenceAnims[252] = 1156;
    gRiderSequenceInfo[252].Kind = KIND_SINGLE;
    gSequenceAnims[253] = 1157;
    gRiderSequenceInfo[253].Kind = KIND_SINGLE;
    gSequenceAnims[254] = 1158;
    gRiderSequenceInfo[254].Kind = KIND_SINGLE;
    gSequenceAnims[255] = 1159;
    gRiderSequenceInfo[255].Kind = KIND_SINGLE;
    gSequenceAnims[256] = 1160;
    gRiderSequenceInfo[256].Kind = KIND_SINGLE;
    gSequenceAnims[257] = 1161;
    gRiderSequenceInfo[257].Kind = KIND_SINGLE;
    gSequenceAnims[258] = 1162;
    gRiderSequenceInfo[258].Kind = KIND_SINGLE;
    gSequenceAnims[259] = 1163;
    gRiderSequenceInfo[259].Kind = KIND_SINGLE;
    gSequenceAnims[260] = 1164;
    gRiderSequenceInfo[260].Kind = KIND_SINGLE;
    gSequenceAnims[261] = 1165;
    gRiderSequenceInfo[261].Kind = KIND_SINGLE;
    gSequenceAnims[262] = 1166;
    gRiderSequenceInfo[262].Kind = KIND_SINGLE;
    gSequenceAnims[263] = 1167;
    gRiderSequenceInfo[263].Kind = KIND_SINGLE;
    gSequenceAnims[264] = 1168;
    gRiderSequenceInfo[264].Kind = KIND_SINGLE;
    gSequenceAnims[265] = 1169;
    gRiderSequenceInfo[265].Kind = KIND_SINGLE;
    gSequenceAnims[266] = 1170;
    gRiderSequenceInfo[266].Kind = KIND_SINGLE;
    gSequenceAnims[267] = 1171;
    gRiderSequenceInfo[267].Kind = KIND_SINGLE;
    gSequenceAnims[268] = 1172;
    gRiderSequenceInfo[268].Kind = KIND_SINGLE;
    gSequenceAnims[269] = 1173;
    gRiderSequenceInfo[269].Kind = KIND_SINGLE;
    gSequenceAnims[270] = 1174;
    gRiderSequenceInfo[270].Kind = KIND_SINGLE;
    gSequenceAnims[271] = 1175;
    gRiderSequenceInfo[271].Kind = KIND_SINGLE;
    gSequenceAnims[272] = 1176;
    gRiderSequenceInfo[272].Kind = KIND_SINGLE;
    gSequenceAnims[273] = 1177;
    gRiderSequenceInfo[273].Kind = KIND_SINGLE;
    gSequenceAnims[274] = 1178;
    gRiderSequenceInfo[274].Kind = KIND_SINGLE;
    gSequenceAnims[275] = 1179;
    gRiderSequenceInfo[275].Kind = KIND_SINGLE;
    gSequenceAnims[276] = 1180;
    gRiderSequenceInfo[276].Kind = KIND_SINGLE;
    gSequenceAnims[277] = 1181;
    gRiderSequenceInfo[277].Kind = KIND_SINGLE;
    gSequenceAnims[278] = 1182;
    gRiderSequenceInfo[278].Kind = KIND_SINGLE;
    gSequenceAnims[279] = 1183;
    gRiderSequenceInfo[279].Kind = KIND_SINGLE;
    gSequenceAnims[280] = 1184;
    gRiderSequenceInfo[280].Kind = KIND_SINGLE;
    gSequenceAnims[281] = 1185;
    gRiderSequenceInfo[281].Kind = KIND_SINGLE;
    gSequenceAnims[282] = 1186;
    gRiderSequenceInfo[282].Kind = KIND_SINGLE;
    gSequenceAnims[283] = 1187;
    gRiderSequenceInfo[283].Kind = KIND_SINGLE;
    gSequenceAnims[284] = 1188;
    gRiderSequenceInfo[284].Kind = KIND_SINGLE;
    gSequenceAnims[285] = 1189;
    gRiderSequenceInfo[285].Kind = KIND_SINGLE;
    gSequenceAnims[286] = 1190;
    gRiderSequenceInfo[286].Kind = KIND_SINGLE;
    gSequenceAnims[287] = 1191;
    gRiderSequenceInfo[287].Kind = KIND_SINGLE;
    gSequenceAnims[288] = 1192;
    gRiderSequenceInfo[288].Kind = KIND_SINGLE;
    gSequenceAnims[289] = 1193;
    gRiderSequenceInfo[289].Kind = KIND_SINGLE;
    gSequenceAnims[290] = 1194;
    gRiderSequenceInfo[290].Kind = KIND_SINGLE;
    gSequenceAnims[291] = 1195;
    gRiderSequenceInfo[291].Kind = KIND_SINGLE;
    gSequenceAnims[292] = 1196;
    gRiderSequenceInfo[292].Kind = KIND_SINGLE;
    gSequenceAnims[293] = 1197;
    gRiderSequenceInfo[293].Kind = KIND_SINGLE;
    gSequenceAnims[294] = 1198;
    gRiderSequenceInfo[294].Kind = KIND_SINGLE;
    gSequenceAnims[295] = 1199;
    gRiderSequenceInfo[295].Kind = KIND_SINGLE;
    gSequenceAnims[296] = 1200;
    gRiderSequenceInfo[296].Kind = KIND_SINGLE;
    gSequenceAnims[297] = 1201;
    gRiderSequenceInfo[297].Kind = KIND_SINGLE;
    gSequenceAnims[298] = 1202;
    gRiderSequenceInfo[298].Kind = KIND_SINGLE;
    gSequenceAnims[299] = 1203;
    gRiderSequenceInfo[299].Kind = KIND_SINGLE;
    gSequenceAnims[300] = 1204;
    gRiderSequenceInfo[300].Kind = KIND_SINGLE;
    gSequenceAnims[301] = 1205;
    gRiderSequenceInfo[301].Kind = KIND_SINGLE;
    gSequenceAnims[302] = 1206;
    gRiderSequenceInfo[302].Kind = KIND_SINGLE;
    gSequenceAnims[303] = 1207;
    gRiderSequenceInfo[303].Kind = KIND_SINGLE;
    gSequenceAnims[304] = 1208;
    gRiderSequenceInfo[304].Kind = KIND_SINGLE;
    gSequenceAnims[305] = 1209;
    gRiderSequenceInfo[305].Kind = KIND_SINGLE;
    gSequenceAnims[306] = 1210;
    gRiderSequenceInfo[306].Kind = KIND_SINGLE;
    gSequenceAnims[307] = 1211;
    gRiderSequenceInfo[307].Kind = KIND_SINGLE;
    gSequenceAnims[308] = 1212;
    gRiderSequenceInfo[308].Kind = KIND_SINGLE;
    gSequenceAnims[309] = 1213;
    gRiderSequenceInfo[309].Kind = KIND_SINGLE;
    gSequenceAnims[310] = 1214;
    gRiderSequenceInfo[310].Kind = KIND_SINGLE;
    gSequenceAnims[311] = 1215;
    gRiderSequenceInfo[311].Kind = KIND_SINGLE;
    gSequenceAnims[312] = 1216;
    gRiderSequenceInfo[312].Kind = KIND_SINGLE;
    gSequenceAnims[313] = 1217;
    gRiderSequenceInfo[313].Kind = KIND_SINGLE;
    gSequenceAnims[314] = 1218;
    gRiderSequenceInfo[314].Kind = KIND_SINGLE;
    gSequenceAnims[315] = 1219;
    gRiderSequenceInfo[315].Kind = KIND_SINGLE;
    gSequenceAnims[316] = 1220;
    gRiderSequenceInfo[316].Kind = KIND_SINGLE;
    gSequenceAnims[317] = 1221;
    gRiderSequenceInfo[317].Kind = KIND_SINGLE;
    gSequenceAnims[318] = 1222;
    gRiderSequenceInfo[318].Kind = KIND_SINGLE;
    gSequenceAnims[319] = 1223;
    gRiderSequenceInfo[319].Kind = KIND_SINGLE;
    gSequenceAnims[320] = 1224;
    gRiderSequenceInfo[320].Kind = KIND_SINGLE;
    gSequenceAnims[321] = 1225;
    gRiderSequenceInfo[321].Kind = KIND_SINGLE;
    gSequenceAnims[322] = 1226;
    gRiderSequenceInfo[322].Kind = KIND_SINGLE;
    gSequenceAnims[323] = 1227;
    gRiderSequenceInfo[323].Kind = KIND_SINGLE;
    gSequenceAnims[324] = 1228;
    gRiderSequenceInfo[324].Kind = KIND_SINGLE;
    gSequenceAnims[325] = 1229;
    gRiderSequenceInfo[325].Kind = KIND_SINGLE;
    gSequenceAnims[326] = 1230;
    gRiderSequenceInfo[326].Kind = KIND_SINGLE;
    gSequenceAnims[327] = 1231;
    gRiderSequenceInfo[327].Kind = KIND_SINGLE;
    gSequenceAnims[328] = 1232;
    gRiderSequenceInfo[328].Kind = KIND_SINGLE;
    gSequenceAnims[329] = 1233;
    gRiderSequenceInfo[329].Kind = KIND_SINGLE;
    gSequenceAnims[330] = 1234;
    gRiderSequenceInfo[330].Kind = KIND_SINGLE;
    gSequenceAnims[331] = 1235;
    gRiderSequenceInfo[331].Kind = KIND_SINGLE;
    gSequenceAnims[332] = 1236;
    gRiderSequenceInfo[332].Kind = KIND_SINGLE;
    gSequenceAnims[333] = 1237;
    gRiderSequenceInfo[333].Kind = KIND_SINGLE;
    gSequenceAnims[334] = 1238;
    gRiderSequenceInfo[334].Kind = KIND_SINGLE;
    gSequenceAnims[335] = 1239;
    gRiderSequenceInfo[335].Kind = KIND_SINGLE;
    gSequenceAnims[336] = 1240;
    gRiderSequenceInfo[336].Kind = KIND_SINGLE;
    gSequenceAnims[337] = 1241;
    gRiderSequenceInfo[337].Kind = KIND_SINGLE;
    gSequenceAnims[338] = 1242;
    gRiderSequenceInfo[338].Kind = KIND_SINGLE;
    gSequenceAnims[339] = 1243;
    gRiderSequenceInfo[339].Kind = KIND_SINGLE;
    gSequenceAnims[340] = 1244;
    gRiderSequenceInfo[340].Kind = KIND_SINGLE;
    gSequenceAnims[341] = 1245;
    gRiderSequenceInfo[341].Kind = KIND_SINGLE;
    gSequenceAnims[342] = 1246;
    gRiderSequenceInfo[342].Kind = KIND_SINGLE;
    gSequenceAnims[343] = 1247;
    gRiderSequenceInfo[343].Kind = KIND_SINGLE;
    gSequenceAnims[344] = 1248;
    gRiderSequenceInfo[344].Kind = KIND_SINGLE;
    gSequenceAnims[345] = 1249;
    gRiderSequenceInfo[345].Kind = KIND_SINGLE;
    gSequenceAnims[346] = 1250;
    gRiderSequenceInfo[346].Kind = KIND_SINGLE;
    gSequenceAnims[347] = 1251;
    gRiderSequenceInfo[347].Kind = KIND_SINGLE;
    gSequenceAnims[348] = 1252;
    gRiderSequenceInfo[348].Kind = KIND_SINGLE;
    gSequenceAnims[349] = 1253;
    gRiderSequenceInfo[349].Kind = KIND_SINGLE;
    gSequenceAnims[350] = 1254;
    gRiderSequenceInfo[350].Kind = KIND_SINGLE;
    gSequenceAnims[351] = 1255;
    gRiderSequenceInfo[351].Kind = KIND_SINGLE;
    gSequenceAnims[352] = 1256;
    gRiderSequenceInfo[352].Kind = KIND_SINGLE;
    gSequenceAnims[353] = 1257;
    gRiderSequenceInfo[353].Kind = KIND_SINGLE;
    gSequenceAnims[354] = 1258;
    gRiderSequenceInfo[354].Kind = KIND_SINGLE;
    gSequenceAnims[355] = 1259;
    gRiderSequenceInfo[355].Kind = KIND_SINGLE;
    gSequenceAnims[356] = 1260;
    gRiderSequenceInfo[356].Kind = KIND_SINGLE;
    gSequenceAnims[357] = 1261;
    gRiderSequenceInfo[357].Kind = KIND_SINGLE;
    gSequenceAnims[358] = 1262;
    gRiderSequenceInfo[358].Kind = KIND_SINGLE;
    gSequenceAnims[359] = 1263;
    gRiderSequenceInfo[359].Kind = KIND_SINGLE;
    gSequenceAnims[360] = 1264;
    gRiderSequenceInfo[360].Kind = KIND_SINGLE;
    gSequenceAnims[361] = 1265;
    gRiderSequenceInfo[361].Kind = KIND_SINGLE;
    gSequenceAnims[362] = 1266;
    gRiderSequenceInfo[362].Kind = KIND_SINGLE;
    gSequenceAnims[363] = 1267;
    gRiderSequenceInfo[363].Kind = KIND_SINGLE;
    gSequenceAnims[364] = 1268;
    gRiderSequenceInfo[364].Kind = KIND_SINGLE;
    gSequenceAnims[365] = 1269;
    gRiderSequenceInfo[365].Kind = KIND_SINGLE;
    gSequenceAnims[366] = 1270;
    gRiderSequenceInfo[366].Kind = KIND_SINGLE;
    gSequenceAnims[367] = 1271;
    gRiderSequenceInfo[367].Kind = KIND_SINGLE;
    gSequenceAnims[368] = 1272;
    gRiderSequenceInfo[368].Kind = KIND_SINGLE;
    gSequenceAnims[369] = 1273;
    gRiderSequenceInfo[369].Kind = KIND_SINGLE;
    gSequenceAnims[370] = 1274;
    gRiderSequenceInfo[370].Kind = KIND_SINGLE;
    gSequenceAnims[371] = 1275;
    gRiderSequenceInfo[371].Kind = KIND_SINGLE;
    gSequenceAnims[372] = 1276;
    gRiderSequenceInfo[372].Kind = KIND_SINGLE;
    gSequenceAnims[373] = 1277;
    gRiderSequenceInfo[373].Kind = KIND_SINGLE;
    gSequenceAnims[374] = 1278;
    gRiderSequenceInfo[374].Kind = KIND_SINGLE;
    gSequenceAnims[375] = 1279;
    gRiderSequenceInfo[375].Kind = KIND_SINGLE;
    gSequenceAnims[376] = 1280;
    gRiderSequenceInfo[376].Kind = KIND_SINGLE;
    gSequenceAnims[377] = 1281;
    gRiderSequenceInfo[377].Kind = KIND_SINGLE;
    gSequenceAnims[378] = 1282;
    gRiderSequenceInfo[378].Kind = KIND_SINGLE;
    gSequenceAnims[379] = 1283;
    gRiderSequenceInfo[379].Kind = KIND_SINGLE;
    gSequenceAnims[380] = 1284;
    gRiderSequenceInfo[380].Kind = KIND_SINGLE;
    gSequenceAnims[381] = 1285;
    gRiderSequenceInfo[381].Kind = KIND_SINGLE;
    gSequenceAnims[382] = 1286;
    gRiderSequenceInfo[382].Kind = KIND_SINGLE;
    gSequenceAnims[383] = 1287;
    gRiderSequenceInfo[383].Kind = KIND_SINGLE;
    gSequenceAnims[384] = 1288;
    gRiderSequenceInfo[384].Kind = KIND_SINGLE;
    gSequenceAnims[385] = 1289;
    gRiderSequenceInfo[385].Kind = KIND_SINGLE;
    gSequenceAnims[386] = 1290;
    gRiderSequenceInfo[386].Kind = KIND_SINGLE;
    gSequenceAnims[387] = 1291;
    gRiderSequenceInfo[387].Kind = KIND_SINGLE;
    gSequenceAnims[388] = 1292;
    gRiderSequenceInfo[388].Kind = KIND_SINGLE;
    gSequenceAnims[389] = 1293;
    gRiderSequenceInfo[389].Kind = KIND_SINGLE;
    gSequenceAnims[390] = 1294;
    gRiderSequenceInfo[390].Kind = KIND_SINGLE;
    gSequenceAnims[391] = 1295;
    gRiderSequenceInfo[391].Kind = KIND_SINGLE;
    gSequenceAnims[392] = 1296;
    gRiderSequenceInfo[392].Kind = KIND_SINGLE;
    gSequenceAnims[393] = 1297;
    gRiderSequenceInfo[393].Kind = KIND_SINGLE;
    gSequenceAnims[394] = 1298;
    gRiderSequenceInfo[394].Kind = KIND_SINGLE;
    gSequenceAnims[395] = 1299;
    gRiderSequenceInfo[395].Kind = KIND_SINGLE;
    gSequenceAnims[396] = 1300;
    gRiderSequenceInfo[396].Kind = KIND_SINGLE;
    gSequenceAnims[397] = 1301;
    gRiderSequenceInfo[397].Kind = KIND_SINGLE;
    gSequenceAnims[398] = 1302;
    gRiderSequenceInfo[398].Kind = KIND_SINGLE;
    gSequenceAnims[399] = 1303;
    gRiderSequenceInfo[399].Kind = KIND_SINGLE;
    gSequenceAnims[400] = 1304;
    gRiderSequenceInfo[400].Kind = KIND_SINGLE;
    gSequenceAnims[401] = 1305;
    gRiderSequenceInfo[401].Kind = KIND_SINGLE;
    gSequenceAnims[402] = 1306;
    gRiderSequenceInfo[402].Kind = KIND_SINGLE;
    gSequenceAnims[403] = 1307;
    gRiderSequenceInfo[403].Kind = KIND_SINGLE;
    gSequenceAnims[404] = 1308;
    gRiderSequenceInfo[404].Kind = KIND_SINGLE;
    gSequenceAnims[405] = 1309;
    gRiderSequenceInfo[405].Kind = KIND_SINGLE;
    gSequenceAnims[406] = 1310;
    gRiderSequenceInfo[406].Kind = KIND_SINGLE;
    gSequenceAnims[407] = 1311;
    gRiderSequenceInfo[407].Kind = KIND_SINGLE;
    gSequenceAnims[408] = 1312;
    gRiderSequenceInfo[408].Kind = KIND_SINGLE;
    gSequenceAnims[409] = 1313;
    gRiderSequenceInfo[409].Kind = KIND_SINGLE;
    gSequenceAnims[410] = 1314;
    gRiderSequenceInfo[410].Kind = KIND_SINGLE;
    gSequenceAnims[411] = 1315;
    gRiderSequenceInfo[411].Kind = KIND_SINGLE;
    gSequenceAnims[412] = 1316;
    gRiderSequenceInfo[412].Kind = KIND_SINGLE;
    gSequenceAnims[413] = 1317;
    gRiderSequenceInfo[413].Kind = KIND_SINGLE;
    gSequenceAnims[414] = 1318;
    gRiderSequenceInfo[414].Kind = KIND_SINGLE;
    gSequenceAnims[415] = 1319;
    gRiderSequenceInfo[415].Kind = KIND_SINGLE;
    gSequenceAnims[416] = 1320;
    gRiderSequenceInfo[416].Kind = KIND_SINGLE;
    gSequenceAnims[417] = 1321;
    gRiderSequenceInfo[417].Kind = KIND_SINGLE;
    gSequenceAnims[418] = 1322;
    gRiderSequenceInfo[418].Kind = KIND_SINGLE;
    gSequenceAnims[419] = 1323;
    gRiderSequenceInfo[419].Kind = KIND_SINGLE;
    gSequenceAnims[420] = 1324;
    gRiderSequenceInfo[420].Kind = KIND_SINGLE;
    gSequenceAnims[421] = 1325;
    gRiderSequenceInfo[421].Kind = KIND_SINGLE;
    gSequenceAnims[422] = 1326;
    gRiderSequenceInfo[422].Kind = KIND_SINGLE;
    gSequenceAnims[423] = 1327;
    gRiderSequenceInfo[423].Kind = KIND_SINGLE;
    gSequenceAnims[424] = 1328;
    gRiderSequenceInfo[424].Kind = KIND_SINGLE;
    gSequenceAnims[425] = 1329;
    gRiderSequenceInfo[425].Kind = KIND_SINGLE;
    gSequenceAnims[426] = 1330;
    gRiderSequenceInfo[426].Kind = KIND_SINGLE;
    gSequenceAnims[427] = 1331;
    gRiderSequenceInfo[427].Kind = KIND_SINGLE;
    gSequenceAnims[428] = 1332;
    gRiderSequenceInfo[428].Kind = KIND_SINGLE;
    gSequenceAnims[429] = 1333;
    gRiderSequenceInfo[429].Kind = KIND_SINGLE;
    gSequenceAnims[430] = 1334;
    gRiderSequenceInfo[430].Kind = KIND_SINGLE;
    gSequenceAnims[431] = 1335;
    gRiderSequenceInfo[431].Kind = KIND_SINGLE;
    gSequenceAnims[432] = 1336;
    gRiderSequenceInfo[432].Kind = KIND_SINGLE;
    gSequenceAnims[433] = 1337;
    gRiderSequenceInfo[433].Kind = KIND_SINGLE;
    gSequenceAnims[434] = 1338;
    gRiderSequenceInfo[434].Kind = KIND_SINGLE;
    gSequenceAnims[435] = 1339;
    gRiderSequenceInfo[435].Kind = KIND_SINGLE;
    gSequenceAnims[436] = 1340;
    gRiderSequenceInfo[436].Kind = KIND_SINGLE;
    gSequenceAnims[437] = 1341;
    gRiderSequenceInfo[437].Kind = KIND_SINGLE;
    gSequenceAnims[438] = 1342;
    gRiderSequenceInfo[438].Kind = KIND_SINGLE;
    gSequenceAnims[439] = 1343;
    gRiderSequenceInfo[439].Kind = KIND_SINGLE;
    gSequenceAnims[440] = 1344;
    gRiderSequenceInfo[440].Kind = KIND_SINGLE;
    gSequenceAnims[441] = 1345;
    gRiderSequenceInfo[441].Kind = KIND_SINGLE;
    gSequenceAnims[442] = 1346;
    gRiderSequenceInfo[442].Kind = KIND_SINGLE;
    gSequenceAnims[443] = 1347;
    gRiderSequenceInfo[443].Kind = KIND_SINGLE;
    gSequenceAnims[444] = 1348;
    gRiderSequenceInfo[444].Kind = KIND_SINGLE;
    gSequenceAnims[445] = 1349;
    gRiderSequenceInfo[445].Kind = KIND_SINGLE;
    gSequenceAnims[446] = 1350;
    gRiderSequenceInfo[446].Kind = KIND_SINGLE;
    gSequenceAnims[447] = 1351;
    gRiderSequenceInfo[447].Kind = KIND_SINGLE;
    gSequenceAnims[448] = 1352;
    gRiderSequenceInfo[448].Kind = KIND_SINGLE;
    gSequenceAnims[449] = 1353;
    gRiderSequenceInfo[449].Kind = KIND_SINGLE;
    gSequenceAnims[450] = 1354;
    gRiderSequenceInfo[450].Kind = KIND_SINGLE;
    gSequenceAnims[451] = 1355;
    gRiderSequenceInfo[451].Kind = KIND_SINGLE;
    gSequenceAnims[452] = 1356;
    gRiderSequenceInfo[452].Kind = KIND_SINGLE;
    gSequenceAnims[453] = 1357;
    gRiderSequenceInfo[453].Kind = KIND_SINGLE;
    gSequenceAnims[454] = 1358;
    gRiderSequenceInfo[454].Kind = KIND_SINGLE;
    gSequenceAnims[455] = 1359;
    gRiderSequenceInfo[455].Kind = KIND_SINGLE;
    gSequenceAnims[456] = 1360;
    gRiderSequenceInfo[456].Kind = KIND_SINGLE;
    gSequenceAnims[457] = 1361;
    gRiderSequenceInfo[457].Kind = KIND_SINGLE;
    gSequenceAnims[458] = 1362;
    gRiderSequenceInfo[458].Kind = KIND_SINGLE;
    gSequenceAnims[459] = 1363;
    gRiderSequenceInfo[459].Kind = KIND_SINGLE;
    gSequenceAnims[460] = 1364;
    gRiderSequenceInfo[460].Kind = KIND_SINGLE;
    gSequenceAnims[461] = 1365;
    gRiderSequenceInfo[461].Kind = KIND_SINGLE;
    gSequenceAnims[462] = 1366;
    gRiderSequenceInfo[462].Kind = KIND_SINGLE;
    gSequenceAnims[463] = 1367;
    gRiderSequenceInfo[463].Kind = KIND_SINGLE;
    gSequenceAnims[464] = 1368;
    gRiderSequenceInfo[464].Kind = KIND_SINGLE;
    gSequenceAnims[465] = 1369;
    gRiderSequenceInfo[465].Kind = KIND_SINGLE;
    gSequenceAnims[466] = 1370;
    gRiderSequenceInfo[466].Kind = KIND_SINGLE;
    gSequenceAnims[467] = 1371;
    gRiderSequenceInfo[467].Kind = KIND_SINGLE;
    gSequenceAnims[468] = 1372;
    gRiderSequenceInfo[468].Kind = KIND_SINGLE;
    gSequenceAnims[469] = 1373;
    gRiderSequenceInfo[469].Kind = KIND_SINGLE;
    gSequenceAnims[470] = 1374;
    gRiderSequenceInfo[470].Kind = KIND_SINGLE;
    gSequenceAnims[471] = 1375;
    gRiderSequenceInfo[471].Kind = KIND_SINGLE;
    gSequenceAnims[472] = 1376;
    gRiderSequenceInfo[472].Kind = KIND_SINGLE;
    gSequenceAnims[473] = 1377;
    gRiderSequenceInfo[473].Kind = KIND_SINGLE;
    gSequenceAnims[474] = 1378;
    gRiderSequenceInfo[474].Kind = KIND_SINGLE;
    gSequenceAnims[475] = 1379;
    gRiderSequenceInfo[475].Kind = KIND_SINGLE;
    gSequenceAnims[476] = 1380;
    gRiderSequenceInfo[476].Kind = KIND_SINGLE;
    gSequenceAnims[477] = 1381;
    gRiderSequenceInfo[477].Kind = KIND_SINGLE;
    gSequenceAnims[478] = 1382;
    gRiderSequenceInfo[478].Kind = KIND_SINGLE;
    gSequenceAnims[479] = 1383;
    gRiderSequenceInfo[479].Kind = KIND_SINGLE;
    gSequenceAnims[480] = 1384;
    gRiderSequenceInfo[480].Kind = KIND_SINGLE;
    gSequenceAnims[481] = 1385;
    gRiderSequenceInfo[481].Kind = KIND_SINGLE;
    gSequenceAnims[482] = 1386;
    gRiderSequenceInfo[482].Kind = KIND_SINGLE;
    gSequenceAnims[483] = 1387;
    gRiderSequenceInfo[483].Kind = KIND_SINGLE;
    gSequenceAnims[484] = 1388;
    gRiderSequenceInfo[484].Kind = KIND_SINGLE;
    gSequenceAnims[485] = 1389;
    gRiderSequenceInfo[485].Kind = KIND_SINGLE;
    gSequenceAnims[486] = 1390;
    gRiderSequenceInfo[486].Kind = KIND_SINGLE;
    gSequenceAnims[487] = 1391;
    gRiderSequenceInfo[487].Kind = KIND_SINGLE;
    gSequenceAnims[488] = 1392;
    gRiderSequenceInfo[488].Kind = KIND_SINGLE;
    gSequenceAnims[489] = 1393;
    gRiderSequenceInfo[489].Kind = KIND_SINGLE;
    gSequenceAnims[490] = 1394;
    gRiderSequenceInfo[490].Kind = KIND_SINGLE;
    gSequenceAnims[491] = 1395;
    gRiderSequenceInfo[491].Kind = KIND_SINGLE;
    gSequenceAnims[492] = 1396;
    gRiderSequenceInfo[492].Kind = KIND_SINGLE;
    gSequenceAnims[493] = 1397;
    gRiderSequenceInfo[493].Kind = KIND_SINGLE;
    gSequenceAnims[494] = 1398;
    gRiderSequenceInfo[494].Kind = KIND_SINGLE;
    gSequenceAnims[495] = 1399;
    gRiderSequenceInfo[495].Kind = KIND_SINGLE;
    gSequenceAnims[496] = 1400;
    gRiderSequenceInfo[496].Kind = KIND_SINGLE;
    gSequenceAnims[497] = 1401;
    gRiderSequenceInfo[497].Kind = KIND_SINGLE;
    gSequenceAnims[498] = 1402;
    gRiderSequenceInfo[498].Kind = KIND_SINGLE;
    gSequenceAnims[499] = 1403;
    gRiderSequenceInfo[499].Kind = KIND_SINGLE;
    gSequenceAnims[500] = 1404;
    gRiderSequenceInfo[500].Kind = KIND_SINGLE;
    gSequenceAnims[501] = 1405;
    gRiderSequenceInfo[501].Kind = KIND_SINGLE;
    gSequenceAnims[502] = 1406;
    gRiderSequenceInfo[502].Kind = KIND_SINGLE;
    gSequenceAnims[503] = 1407;
    gRiderSequenceInfo[503].Kind = KIND_SINGLE;
    gSequenceAnims[504] = 1408;
    gRiderSequenceInfo[504].Kind = KIND_SINGLE;
    gSequenceAnims[505] = 1409;
    gRiderSequenceInfo[505].Kind = KIND_SINGLE;
    gSequenceAnims[506] = 1410;
    gRiderSequenceInfo[506].Kind = KIND_SINGLE;
    gSequenceAnims[507] = 1411;
    gRiderSequenceInfo[507].Kind = KIND_SINGLE;
    gSequenceAnims[732] = 779;
    gRiderSequenceInfo[732].Kind = KIND_SINGLE;
    gSequenceAnims[733] = 781;
    gRiderSequenceInfo[733].Kind = KIND_SINGLE;
    gSequenceAnims[734] = 782;
    gRiderSequenceInfo[734].Kind = KIND_SINGLE;
    gSequenceAnims[735] = 780;
    gRiderSequenceInfo[735].Kind = KIND_SINGLE;
    gSequenceAnims[736] = 783;
    gRiderSequenceInfo[736].Kind = KIND_SINGLE;
    gSequenceAnims[737] = 784;
    gRiderSequenceInfo[737].Kind = KIND_SINGLE;
    gSequenceAnims[738] = 785;
    gRiderSequenceInfo[738].Kind = KIND_SINGLE;
    gSequenceAnims[739] = 786;
    gRiderSequenceInfo[739].Kind = KIND_SINGLE;
    gSequenceAnims[740] = 787;
    gRiderSequenceInfo[740].Kind = KIND_SINGLE;
    gSequenceAnims[741] = 788;
    gRiderSequenceInfo[741].Kind = KIND_SINGLE;
    gSequenceAnims[742] = 789;
    gRiderSequenceInfo[742].Kind = KIND_SINGLE;
    gSequenceAnims[744] = 790;
    gRiderSequenceInfo[744].Kind = KIND_SINGLE;
    gSequenceAnims[745] = 791;
    gRiderSequenceInfo[745].Kind = KIND_SINGLE;
    gSequenceAnims[746] = 792;
    gRiderSequenceInfo[746].Kind = KIND_SINGLE;
    gSequenceAnims[747] = 793;
    gRiderSequenceInfo[747].Kind = KIND_SINGLE;
    gSequenceAnims[748] = 794;
    gRiderSequenceInfo[748].Kind = KIND_SINGLE;
    gSequenceAnims[749] = 795;
    gRiderSequenceInfo[749].Kind = KIND_SINGLE;
    gSequenceAnims[720] = 522;
    gRiderSequenceInfo[720].Kind = KIND_SINGLE;
    gSequenceAnims[721] = 524;
    gRiderSequenceInfo[721].Kind = KIND_SINGLE;
    gSequenceAnims[722] = 259;
    gRiderSequenceInfo[722].Kind = KIND_SINGLE;
    gSequenceAnims[723] = 525;
    gRiderSequenceInfo[723].Kind = KIND_SINGLE;
    gSequenceAnims[724] = 260;
    gRiderSequenceInfo[724].Kind = KIND_SINGLE;
    gSequenceAnims[725] = 262;
    gRiderSequenceInfo[725].Kind = KIND_SINGLE;
    gSequenceAnims[726] = 523;
    gRiderSequenceInfo[726].Kind = KIND_SINGLE;
    gSequenceAnims[727] = 258;
    gRiderSequenceInfo[727].Kind = KIND_SINGLE;
    gSequenceAnims[728] = 261;
    gRiderSequenceInfo[728].Kind = KIND_SINGLE;
    gSequenceAnims[729] = 526;
    gRiderSequenceInfo[729].Kind = KIND_SINGLE;
    gSequenceAnims[730] = 777;
    gRiderSequenceInfo[730].Kind = KIND_SINGLE;
    gSequenceAnims[731] = 778;
    gRiderSequenceInfo[731].Kind = KIND_SINGLE;
    gSequenceAnims[684] = 510;
    gRiderSequenceInfo[684].Kind = KIND_SINGLE;
    gSequenceAnims[685] = 511;
    gRiderSequenceInfo[685].Kind = KIND_SINGLE;
    gSequenceAnims[686] = 512;
    gRiderSequenceInfo[686].Kind = KIND_SINGLE;
    gSequenceAnims[687] = 513;
    gRiderSequenceInfo[687].Kind = KIND_SINGLE;
    gSequenceAnims[688] = 514;
    gRiderSequenceInfo[688].Kind = KIND_SINGLE;
    gSequenceAnims[689] = 515;
    gRiderSequenceInfo[689].Kind = KIND_SINGLE;
    gSequenceAnims[690] = 516;
    gRiderSequenceInfo[690].Kind = KIND_SINGLE;
    gSequenceAnims[691] = 517;
    gRiderSequenceInfo[691].Kind = KIND_SINGLE;
    gSequenceAnims[692] = 518;
    gRiderSequenceInfo[692].Kind = KIND_SINGLE;
    gSequenceAnims[693] = 519;
    gRiderSequenceInfo[693].Kind = KIND_SINGLE;
    gSequenceAnims[694] = 520;
    gRiderSequenceInfo[694].Kind = KIND_SINGLE;
    gSequenceAnims[695] = 521;
    gRiderSequenceInfo[695].Kind = KIND_SINGLE;
    gSequenceAnims[696] = 246;
    gRiderSequenceInfo[696].Kind = KIND_SINGLE;
    gSequenceAnims[697] = 247;
    gRiderSequenceInfo[697].Kind = KIND_SINGLE;
    gSequenceAnims[698] = 248;
    gRiderSequenceInfo[698].Kind = KIND_SINGLE;
    gSequenceAnims[699] = 249;
    gRiderSequenceInfo[699].Kind = KIND_SINGLE;
    gSequenceAnims[700] = 250;
    gRiderSequenceInfo[700].Kind = KIND_SINGLE;
    gSequenceAnims[701] = 251;
    gRiderSequenceInfo[701].Kind = KIND_SINGLE;
    gSequenceAnims[702] = 252;
    gRiderSequenceInfo[702].Kind = KIND_SINGLE;
    gSequenceAnims[703] = 253;
    gRiderSequenceInfo[703].Kind = KIND_SINGLE;
    gSequenceAnims[704] = 254;
    gRiderSequenceInfo[704].Kind = KIND_SINGLE;
    gSequenceAnims[705] = 255;
    gRiderSequenceInfo[705].Kind = KIND_SINGLE;
    gSequenceAnims[706] = 256;
    gRiderSequenceInfo[706].Kind = KIND_SINGLE;
    gSequenceAnims[707] = 257;
    gRiderSequenceInfo[707].Kind = KIND_SINGLE;
    gSequenceAnims[708] = 765;
    gRiderSequenceInfo[708].Kind = KIND_SINGLE;
    gSequenceAnims[709] = 766;
    gRiderSequenceInfo[709].Kind = KIND_SINGLE;
    gSequenceAnims[710] = 767;
    gRiderSequenceInfo[710].Kind = KIND_SINGLE;
    gSequenceAnims[711] = 768;
    gRiderSequenceInfo[711].Kind = KIND_SINGLE;
    gSequenceAnims[712] = 769;
    gRiderSequenceInfo[712].Kind = KIND_SINGLE;
    gSequenceAnims[713] = 770;
    gRiderSequenceInfo[713].Kind = KIND_SINGLE;
    gSequenceAnims[714] = 771;
    gRiderSequenceInfo[714].Kind = KIND_SINGLE;
    gSequenceAnims[715] = 772;
    gRiderSequenceInfo[715].Kind = KIND_SINGLE;
    gSequenceAnims[716] = 773;
    gRiderSequenceInfo[716].Kind = KIND_SINGLE;
    gSequenceAnims[717] = 774;
    gRiderSequenceInfo[717].Kind = KIND_SINGLE;
    gSequenceAnims[718] = 775;
    gRiderSequenceInfo[718].Kind = KIND_SINGLE;
    gSequenceAnims[719] = 776;
    gRiderSequenceInfo[719].Kind = KIND_SINGLE;

    gBoardSequenceAnims[508][0] = 75;
    gBoardSequenceAnims[508][1] = 339;
    gBoardSequenceAnims[508][2] = 601;
    gRiderSequenceInfo[508].Kind = KIND_BOARD;
    gBoardSequenceAnims[509][0] = 74;
    gBoardSequenceAnims[509][1] = 338;
    gBoardSequenceAnims[509][2] = 600;
    gRiderSequenceInfo[509].Kind = KIND_BOARD;
    gBoardSequenceAnims[510][0] = 197;
    gBoardSequenceAnims[510][1] = 461;
    gBoardSequenceAnims[510][2] = 730;
    gRiderSequenceInfo[510].Kind = KIND_BOARD;
    gBoardSequenceAnims[511][0] = 114;
    gBoardSequenceAnims[511][1] = 378;
    gBoardSequenceAnims[511][2] = 647;
    gRiderSequenceInfo[511].Kind = KIND_BOARD;
    gBoardSequenceAnims[512][0] = 112;
    gBoardSequenceAnims[512][1] = 376;
    gBoardSequenceAnims[512][2] = 645;
    gRiderSequenceInfo[512].Kind = KIND_BOARD;
    gBoardSequenceAnims[513][0] = 1413;
    gBoardSequenceAnims[513][1] = 1413;
    gBoardSequenceAnims[513][2] = 640;
    gRiderSequenceInfo[513].Kind = KIND_BOARD;
    gBoardSequenceAnims[514][0] = 1413;
    gBoardSequenceAnims[514][1] = 1413;
    gBoardSequenceAnims[514][2] = 637;
    gRiderSequenceInfo[514].Kind = KIND_BOARD;
    gBoardSequenceAnims[515][0] = 1413;
    gBoardSequenceAnims[515][1] = 1413;
    gBoardSequenceAnims[515][2] = 641;
    gRiderSequenceInfo[515].Kind = KIND_BOARD;
    gBoardSequenceAnims[516][0] = 1413;
    gBoardSequenceAnims[516][1] = 1413;
    gBoardSequenceAnims[516][2] = 642;
    gRiderSequenceInfo[516].Kind = KIND_BOARD;
    gBoardSequenceAnims[523][0] = 124;
    gBoardSequenceAnims[523][1] = 388;
    gBoardSequenceAnims[523][2] = 657;
    gRiderSequenceInfo[523].Kind = KIND_BOARD;
    gBoardSequenceAnims[524][0] = 107;
    gBoardSequenceAnims[524][1] = 371;
    gBoardSequenceAnims[524][2] = 633;
    gRiderSequenceInfo[524].Kind = KIND_BOARD;
    gBoardSequenceAnims[525][0] = 109;
    gBoardSequenceAnims[525][1] = 373;
    gBoardSequenceAnims[525][2] = 635;
    gRiderSequenceInfo[525].Kind = KIND_BOARD;
    gBoardSequenceAnims[526][0] = 108;
    gBoardSequenceAnims[526][1] = 372;
    gBoardSequenceAnims[526][2] = 634;
    gRiderSequenceInfo[526].Kind = KIND_BOARD;
    gBoardSequenceAnims[527][0] = 129;
    gBoardSequenceAnims[527][1] = 393;
    gBoardSequenceAnims[527][2] = 662;
    gRiderSequenceInfo[527].Kind = KIND_BOARD;
    gBoardSequenceAnims[528][0] = 130;
    gBoardSequenceAnims[528][1] = 394;
    gBoardSequenceAnims[528][2] = 663;
    gRiderSequenceInfo[528].Kind = KIND_BOARD;
    gBoardSequenceAnims[534][0] = 26;
    gBoardSequenceAnims[534][1] = 289;
    gBoardSequenceAnims[534][2] = 552;
    gRiderSequenceInfo[534].Kind = KIND_BOARD;
    gBoardSequenceAnims[535][0] = 83;
    gBoardSequenceAnims[535][1] = 347;
    gBoardSequenceAnims[535][2] = 611;
    gRiderSequenceInfo[535].Kind = KIND_BOARD;
    gBoardSequenceAnims[536][0] = 90;
    gBoardSequenceAnims[536][1] = 354;
    gBoardSequenceAnims[536][2] = 618;
    gRiderSequenceInfo[536].Kind = KIND_BOARD;
    gBoardSequenceAnims[537][0] = 91;
    gBoardSequenceAnims[537][1] = 355;
    gBoardSequenceAnims[537][2] = 619;
    gRiderSequenceInfo[537].Kind = KIND_BOARD;
    gBoardSequenceAnims[538][0] = 92;
    gBoardSequenceAnims[538][1] = 356;
    gBoardSequenceAnims[538][2] = 620;
    gRiderSequenceInfo[538].Kind = KIND_BOARD;
    gBoardSequenceAnims[539][0] = 93;
    gBoardSequenceAnims[539][1] = 357;
    gBoardSequenceAnims[539][2] = 621;
    gRiderSequenceInfo[539].Kind = KIND_BOARD;
    gBoardSequenceAnims[540][0] = 94;
    gBoardSequenceAnims[540][1] = 358;
    gBoardSequenceAnims[540][2] = 622;
    gRiderSequenceInfo[540].Kind = KIND_BOARD;
    gBoardSequenceAnims[541][0] = 95;
    gBoardSequenceAnims[541][1] = 359;
    gBoardSequenceAnims[541][2] = 623;
    gRiderSequenceInfo[541].Kind = KIND_BOARD;
    gBoardSequenceAnims[542][0] = 96;
    gBoardSequenceAnims[542][1] = 360;
    gBoardSequenceAnims[542][2] = 624;
    gRiderSequenceInfo[542].Kind = KIND_BOARD;
    gBoardSequenceAnims[543][0] = 98;
    gBoardSequenceAnims[543][1] = 362;
    gBoardSequenceAnims[543][2] = 626;
    gRiderSequenceInfo[543].Kind = KIND_BOARD;
    gBoardSequenceAnims[544][0] = 97;
    gBoardSequenceAnims[544][1] = 361;
    gBoardSequenceAnims[544][2] = 625;
    gRiderSequenceInfo[544].Kind = KIND_BOARD;
    gBoardSequenceAnims[545][0] = 99;
    gBoardSequenceAnims[545][1] = 363;
    gBoardSequenceAnims[545][2] = 627;
    gRiderSequenceInfo[545].Kind = KIND_BOARD;
    gBoardSequenceAnims[546][0] = 27;
    gBoardSequenceAnims[546][1] = 290;
    gBoardSequenceAnims[546][2] = 553;
    gRiderSequenceInfo[546].Kind = KIND_BOARD;
    gBoardSequenceAnims[547][0] = 81;
    gBoardSequenceAnims[547][1] = 345;
    gBoardSequenceAnims[547][2] = 609;
    gRiderSequenceInfo[547].Kind = KIND_BOARD;
    gBoardSequenceAnims[548][0] = 0;
    gBoardSequenceAnims[548][1] = 263;
    gBoardSequenceAnims[548][2] = 527;
    gRiderSequenceInfo[548].Kind = KIND_BOARD;
    gBoardSequenceAnims[549][0] = 25;
    gBoardSequenceAnims[549][1] = 288;
    gBoardSequenceAnims[549][2] = 1413;
    gRiderSequenceInfo[549].Kind = KIND_BOARD;
    gBoardSequenceAnims[550][0] = 9;
    gBoardSequenceAnims[550][1] = 272;
    gBoardSequenceAnims[550][2] = 536;
    gRiderSequenceInfo[550].Kind = KIND_BOARD;
    gBoardSequenceAnims[551][0] = 10;
    gBoardSequenceAnims[551][1] = 273;
    gBoardSequenceAnims[551][2] = 537;
    gRiderSequenceInfo[551].Kind = KIND_BOARD;
    gBoardSequenceAnims[552][0] = 11;
    gBoardSequenceAnims[552][1] = 274;
    gBoardSequenceAnims[552][2] = 538;
    gRiderSequenceInfo[552].Kind = KIND_BOARD;
    gBoardSequenceAnims[553][0] = 12;
    gBoardSequenceAnims[553][1] = 275;
    gBoardSequenceAnims[553][2] = 539;
    gRiderSequenceInfo[553].Kind = KIND_BOARD;
    gBoardSequenceAnims[554][0] = 13;
    gBoardSequenceAnims[554][1] = 276;
    gBoardSequenceAnims[554][2] = 540;
    gRiderSequenceInfo[554].Kind = KIND_BOARD;
    gBoardSequenceAnims[555][0] = 14;
    gBoardSequenceAnims[555][1] = 277;
    gBoardSequenceAnims[555][2] = 541;
    gRiderSequenceInfo[555].Kind = KIND_BOARD;
    gBoardSequenceAnims[556][0] = 15;
    gBoardSequenceAnims[556][1] = 278;
    gBoardSequenceAnims[556][2] = 542;
    gRiderSequenceInfo[556].Kind = KIND_BOARD;
    gBoardSequenceAnims[557][0] = 16;
    gBoardSequenceAnims[557][1] = 279;
    gBoardSequenceAnims[557][2] = 543;
    gRiderSequenceInfo[557].Kind = KIND_BOARD;
    gBoardSequenceAnims[558][0] = 1;
    gBoardSequenceAnims[558][1] = 264;
    gBoardSequenceAnims[558][2] = 528;
    gRiderSequenceInfo[558].Kind = KIND_BOARD;
    gBoardSequenceAnims[559][0] = 2;
    gBoardSequenceAnims[559][1] = 265;
    gBoardSequenceAnims[559][2] = 529;
    gRiderSequenceInfo[559].Kind = KIND_BOARD;
    gBoardSequenceAnims[560][0] = 3;
    gBoardSequenceAnims[560][1] = 266;
    gBoardSequenceAnims[560][2] = 530;
    gRiderSequenceInfo[560].Kind = KIND_BOARD;
    gBoardSequenceAnims[561][0] = 4;
    gBoardSequenceAnims[561][1] = 267;
    gBoardSequenceAnims[561][2] = 531;
    gRiderSequenceInfo[561].Kind = KIND_BOARD;
    gBoardSequenceAnims[562][0] = 5;
    gBoardSequenceAnims[562][1] = 268;
    gBoardSequenceAnims[562][2] = 532;
    gRiderSequenceInfo[562].Kind = KIND_BOARD;
    gBoardSequenceAnims[563][0] = 6;
    gBoardSequenceAnims[563][1] = 269;
    gBoardSequenceAnims[563][2] = 533;
    gRiderSequenceInfo[563].Kind = KIND_BOARD;
    gBoardSequenceAnims[564][0] = 7;
    gBoardSequenceAnims[564][1] = 270;
    gBoardSequenceAnims[564][2] = 534;
    gRiderSequenceInfo[564].Kind = KIND_BOARD;
    gBoardSequenceAnims[565][0] = 8;
    gBoardSequenceAnims[565][1] = 271;
    gBoardSequenceAnims[565][2] = 535;
    gRiderSequenceInfo[565].Kind = KIND_BOARD;
    gBoardSequenceAnims[566][0] = 17;
    gBoardSequenceAnims[566][1] = 280;
    gBoardSequenceAnims[566][2] = 544;
    gRiderSequenceInfo[566].Kind = KIND_BOARD;
    gBoardSequenceAnims[567][0] = 18;
    gBoardSequenceAnims[567][1] = 281;
    gBoardSequenceAnims[567][2] = 545;
    gRiderSequenceInfo[567].Kind = KIND_BOARD;
    gBoardSequenceAnims[568][0] = 19;
    gBoardSequenceAnims[568][1] = 282;
    gBoardSequenceAnims[568][2] = 546;
    gRiderSequenceInfo[568].Kind = KIND_BOARD;
    gBoardSequenceAnims[569][0] = 20;
    gBoardSequenceAnims[569][1] = 283;
    gBoardSequenceAnims[569][2] = 547;
    gRiderSequenceInfo[569].Kind = KIND_BOARD;
    gBoardSequenceAnims[570][0] = 21;
    gBoardSequenceAnims[570][1] = 284;
    gBoardSequenceAnims[570][2] = 548;
    gRiderSequenceInfo[570].Kind = KIND_BOARD;
    gBoardSequenceAnims[571][0] = 22;
    gBoardSequenceAnims[571][1] = 285;
    gBoardSequenceAnims[571][2] = 549;
    gRiderSequenceInfo[571].Kind = KIND_BOARD;
    gBoardSequenceAnims[572][0] = 23;
    gBoardSequenceAnims[572][1] = 286;
    gBoardSequenceAnims[572][2] = 550;
    gRiderSequenceInfo[572].Kind = KIND_BOARD;
    gBoardSequenceAnims[573][0] = 24;
    gBoardSequenceAnims[573][1] = 287;
    gBoardSequenceAnims[573][2] = 551;
    gRiderSequenceInfo[573].Kind = KIND_BOARD;
    gBoardSequenceAnims[577][0] = 105;
    gBoardSequenceAnims[577][1] = 369;
    gBoardSequenceAnims[577][2] = 631;
    gRiderSequenceInfo[577].Kind = KIND_BOARD;
    gBoardSequenceAnims[578][0] = 106;
    gBoardSequenceAnims[578][1] = 370;
    gBoardSequenceAnims[578][2] = 632;
    gRiderSequenceInfo[578].Kind = KIND_BOARD;
    gBoardSequenceAnims[575][0] = 100;
    gBoardSequenceAnims[575][1] = 364;
    gBoardSequenceAnims[575][2] = 1413;
    gRiderSequenceInfo[575].Kind = KIND_BOARD;
    gBoardSequenceAnims[579][0] = 101;
    gBoardSequenceAnims[579][1] = 365;
    gBoardSequenceAnims[579][2] = 1413;
    gRiderSequenceInfo[579].Kind = KIND_BOARD;
    gBoardSequenceAnims[576][0] = 1413;
    gBoardSequenceAnims[576][1] = 1413;
    gBoardSequenceAnims[576][2] = 636;
    gRiderSequenceInfo[576].Kind = KIND_BOARD;
    gBoardSequenceAnims[580][0] = 36;
    gBoardSequenceAnims[580][1] = 299;
    gBoardSequenceAnims[580][2] = 562;
    gRiderSequenceInfo[580].Kind = KIND_BOARD;
    gBoardSequenceAnims[581][0] = 35;
    gBoardSequenceAnims[581][1] = 298;
    gBoardSequenceAnims[581][2] = 561;
    gRiderSequenceInfo[581].Kind = KIND_BOARD;
    gBoardSequenceAnims[582][0] = 31;
    gBoardSequenceAnims[582][1] = 294;
    gBoardSequenceAnims[582][2] = 557;
    gRiderSequenceInfo[582].Kind = KIND_BOARD;
    gBoardSequenceAnims[583][0] = 32;
    gBoardSequenceAnims[583][1] = 295;
    gBoardSequenceAnims[583][2] = 558;
    gRiderSequenceInfo[583].Kind = KIND_BOARD;
    gBoardSequenceAnims[584][0] = 33;
    gBoardSequenceAnims[584][1] = 296;
    gBoardSequenceAnims[584][2] = 559;
    gRiderSequenceInfo[584].Kind = KIND_BOARD;
    gBoardSequenceAnims[585][0] = 34;
    gBoardSequenceAnims[585][1] = 297;
    gBoardSequenceAnims[585][2] = 560;
    gRiderSequenceInfo[585].Kind = KIND_BOARD;
    gBoardSequenceAnims[586][0] = 71;
    gBoardSequenceAnims[586][1] = 335;
    gBoardSequenceAnims[586][2] = 597;
    gRiderSequenceInfo[586].Kind = KIND_BOARD;
    gBoardSequenceAnims[587][0] = 76;
    gBoardSequenceAnims[587][1] = 340;
    gBoardSequenceAnims[587][2] = 602;
    gRiderSequenceInfo[587].Kind = KIND_BOARD;
    gBoardSequenceAnims[588][0] = 77;
    gBoardSequenceAnims[588][1] = 341;
    gBoardSequenceAnims[588][2] = 603;
    gRiderSequenceInfo[588].Kind = KIND_BOARD;
    gBoardSequenceAnims[589][0] = 78;
    gBoardSequenceAnims[589][1] = 342;
    gBoardSequenceAnims[589][2] = 604;
    gRiderSequenceInfo[589].Kind = KIND_BOARD;
    gBoardSequenceAnims[590][0] = 79;
    gBoardSequenceAnims[590][1] = 343;
    gBoardSequenceAnims[590][2] = 605;
    gRiderSequenceInfo[590].Kind = KIND_BOARD;
    gBoardSequenceAnims[591][0] = 80;
    gBoardSequenceAnims[591][1] = 344;
    gBoardSequenceAnims[591][2] = 606;
    gRiderSequenceInfo[591].Kind = KIND_BOARD;
    gBoardSequenceAnims[592][0] = 72;
    gBoardSequenceAnims[592][1] = 336;
    gBoardSequenceAnims[592][2] = 598;
    gRiderSequenceInfo[592].Kind = KIND_BOARD;
    gBoardSequenceAnims[593][0] = 73;
    gBoardSequenceAnims[593][1] = 337;
    gBoardSequenceAnims[593][2] = 599;
    gRiderSequenceInfo[593].Kind = KIND_BOARD;
    gBoardSequenceAnims[594][0] = 1413;
    gBoardSequenceAnims[594][1] = 1413;
    gBoardSequenceAnims[594][2] = 607;
    gRiderSequenceInfo[594].Kind = KIND_BOARD;
    gBoardSequenceAnims[595][0] = 1413;
    gBoardSequenceAnims[595][1] = 1413;
    gBoardSequenceAnims[595][2] = 608;
    gRiderSequenceInfo[595].Kind = KIND_BOARD;
    gBoardSequenceAnims[596][0] = 143;
    gBoardSequenceAnims[596][1] = 407;
    gBoardSequenceAnims[596][2] = 676;
    gRiderSequenceInfo[596].Kind = KIND_BOARD;
    gBoardSequenceAnims[597][0] = 143;
    gBoardSequenceAnims[597][1] = 407;
    gBoardSequenceAnims[597][2] = 669;
    gRiderSequenceInfo[597].Kind = KIND_BOARD;
    gBoardSequenceAnims[598][0] = 140;
    gBoardSequenceAnims[598][1] = 404;
    gBoardSequenceAnims[598][2] = 673;
    gRiderSequenceInfo[598].Kind = KIND_BOARD;
    gBoardSequenceAnims[599][0] = 137;
    gBoardSequenceAnims[599][1] = 401;
    gBoardSequenceAnims[599][2] = 670;
    gRiderSequenceInfo[599].Kind = KIND_BOARD;
    gBoardSequenceAnims[600][0] = 189;
    gBoardSequenceAnims[600][1] = 453;
    gBoardSequenceAnims[600][2] = 722;
    gRiderSequenceInfo[600].Kind = KIND_BOARD;
    gBoardSequenceAnims[601][0] = 190;
    gBoardSequenceAnims[601][1] = 454;
    gBoardSequenceAnims[601][2] = 723;
    gRiderSequenceInfo[601].Kind = KIND_BOARD;
    gBoardSequenceAnims[602][0] = 191;
    gBoardSequenceAnims[602][1] = 455;
    gBoardSequenceAnims[602][2] = 724;
    gRiderSequenceInfo[602].Kind = KIND_BOARD;
    gBoardSequenceAnims[603][0] = 192;
    gBoardSequenceAnims[603][1] = 456;
    gBoardSequenceAnims[603][2] = 725;
    gRiderSequenceInfo[603].Kind = KIND_BOARD;
    gBoardSequenceAnims[604][0] = 193;
    gBoardSequenceAnims[604][1] = 457;
    gBoardSequenceAnims[604][2] = 726;
    gRiderSequenceInfo[604].Kind = KIND_BOARD;
    gBoardSequenceAnims[605][0] = 194;
    gBoardSequenceAnims[605][1] = 458;
    gBoardSequenceAnims[605][2] = 727;
    gRiderSequenceInfo[605].Kind = KIND_BOARD;
    gBoardSequenceAnims[606][0] = 195;
    gBoardSequenceAnims[606][1] = 459;
    gBoardSequenceAnims[606][2] = 728;
    gRiderSequenceInfo[606].Kind = KIND_BOARD;
    gBoardSequenceAnims[607][0] = 196;
    gBoardSequenceAnims[607][1] = 460;
    gBoardSequenceAnims[607][2] = 729;
    gRiderSequenceInfo[607].Kind = KIND_BOARD;
    gBoardSequenceAnims[608][0] = 174;
    gBoardSequenceAnims[608][1] = 438;
    gBoardSequenceAnims[608][2] = 707;
    gRiderSequenceInfo[608].Kind = KIND_BOARD;
    gBoardSequenceAnims[609][0] = 169;
    gBoardSequenceAnims[609][1] = 433;
    gBoardSequenceAnims[609][2] = 702;
    gRiderSequenceInfo[609].Kind = KIND_BOARD;
    gBoardSequenceAnims[610][0] = 157;
    gBoardSequenceAnims[610][1] = 421;
    gBoardSequenceAnims[610][2] = 690;
    gRiderSequenceInfo[610].Kind = KIND_BOARD;
    gBoardSequenceAnims[611][0] = 158;
    gBoardSequenceAnims[611][1] = 422;
    gBoardSequenceAnims[611][2] = 691;
    gRiderSequenceInfo[611].Kind = KIND_BOARD;
    gBoardSequenceAnims[612][0] = 159;
    gBoardSequenceAnims[612][1] = 423;
    gBoardSequenceAnims[612][2] = 692;
    gRiderSequenceInfo[612].Kind = KIND_BOARD;
    gBoardSequenceAnims[613][0] = 160;
    gBoardSequenceAnims[613][1] = 424;
    gBoardSequenceAnims[613][2] = 693;
    gRiderSequenceInfo[613].Kind = KIND_BOARD;
    gBoardSequenceAnims[614][0] = 170;
    gBoardSequenceAnims[614][1] = 434;
    gBoardSequenceAnims[614][2] = 703;
    gRiderSequenceInfo[614].Kind = KIND_BOARD;
    gBoardSequenceAnims[615][0] = 171;
    gBoardSequenceAnims[615][1] = 435;
    gBoardSequenceAnims[615][2] = 704;
    gRiderSequenceInfo[615].Kind = KIND_BOARD;
    gBoardSequenceAnims[616][0] = 172;
    gBoardSequenceAnims[616][1] = 436;
    gBoardSequenceAnims[616][2] = 705;
    gRiderSequenceInfo[616].Kind = KIND_BOARD;
    gBoardSequenceAnims[617][0] = 173;
    gBoardSequenceAnims[617][1] = 437;
    gBoardSequenceAnims[617][2] = 706;
    gRiderSequenceInfo[617].Kind = KIND_BOARD;
    gBoardSequenceAnims[618][0] = 175;
    gBoardSequenceAnims[618][1] = 439;
    gBoardSequenceAnims[618][2] = 708;
    gRiderSequenceInfo[618].Kind = KIND_BOARD;
    gBoardSequenceAnims[619][0] = 176;
    gBoardSequenceAnims[619][1] = 440;
    gBoardSequenceAnims[619][2] = 709;
    gRiderSequenceInfo[619].Kind = KIND_BOARD;
    gBoardSequenceAnims[620][0] = 177;
    gBoardSequenceAnims[620][1] = 441;
    gBoardSequenceAnims[620][2] = 710;
    gRiderSequenceInfo[620].Kind = KIND_BOARD;
    gBoardSequenceAnims[621][0] = 178;
    gBoardSequenceAnims[621][1] = 442;
    gBoardSequenceAnims[621][2] = 711;
    gRiderSequenceInfo[621].Kind = KIND_BOARD;
    gBoardSequenceAnims[622][0] = 188;
    gBoardSequenceAnims[622][1] = 452;
    gBoardSequenceAnims[622][2] = 721;
    gRiderSequenceInfo[622].Kind = KIND_BOARD;
    gBoardSequenceAnims[623][0] = 187;
    gBoardSequenceAnims[623][1] = 451;
    gBoardSequenceAnims[623][2] = 720;
    gRiderSequenceInfo[623].Kind = KIND_BOARD;
    gBoardSequenceAnims[624][0] = 179;
    gBoardSequenceAnims[624][1] = 443;
    gBoardSequenceAnims[624][2] = 712;
    gRiderSequenceInfo[624].Kind = KIND_BOARD;
    gBoardSequenceAnims[625][0] = 180;
    gBoardSequenceAnims[625][1] = 444;
    gBoardSequenceAnims[625][2] = 713;
    gRiderSequenceInfo[625].Kind = KIND_BOARD;
    gBoardSequenceAnims[626][0] = 181;
    gBoardSequenceAnims[626][1] = 445;
    gBoardSequenceAnims[626][2] = 714;
    gRiderSequenceInfo[626].Kind = KIND_BOARD;
    gBoardSequenceAnims[627][0] = 182;
    gBoardSequenceAnims[627][1] = 446;
    gBoardSequenceAnims[627][2] = 715;
    gRiderSequenceInfo[627].Kind = KIND_BOARD;
    gBoardSequenceAnims[628][0] = 183;
    gBoardSequenceAnims[628][1] = 447;
    gBoardSequenceAnims[628][2] = 716;
    gRiderSequenceInfo[628].Kind = KIND_BOARD;
    gBoardSequenceAnims[629][0] = 184;
    gBoardSequenceAnims[629][1] = 448;
    gBoardSequenceAnims[629][2] = 717;
    gRiderSequenceInfo[629].Kind = KIND_BOARD;
    gBoardSequenceAnims[630][0] = 185;
    gBoardSequenceAnims[630][1] = 449;
    gBoardSequenceAnims[630][2] = 718;
    gRiderSequenceInfo[630].Kind = KIND_BOARD;
    gBoardSequenceAnims[631][0] = 186;
    gBoardSequenceAnims[631][1] = 450;
    gBoardSequenceAnims[631][2] = 719;
    gRiderSequenceInfo[631].Kind = KIND_BOARD;
    gBoardSequenceAnims[632][0] = 198;
    gBoardSequenceAnims[632][1] = 462;
    gBoardSequenceAnims[632][2] = 1413;
    gRiderSequenceInfo[632].Kind = KIND_BOARD;
    gBoardSequenceAnims[633][0] = 199;
    gBoardSequenceAnims[633][1] = 463;
    gBoardSequenceAnims[633][2] = 1413;
    gRiderSequenceInfo[633].Kind = KIND_BOARD;
    gBoardSequenceAnims[641][0] = 200;
    gBoardSequenceAnims[641][1] = 464;
    gBoardSequenceAnims[641][2] = 1413;
    gRiderSequenceInfo[641].Kind = KIND_BOARD;
    gBoardSequenceAnims[646][0] = 201;
    gBoardSequenceAnims[646][1] = 465;
    gBoardSequenceAnims[646][2] = 1413;
    gRiderSequenceInfo[646].Kind = KIND_BOARD;
    gBoardSequenceAnims[648][0] = 202;
    gBoardSequenceAnims[648][1] = 466;
    gBoardSequenceAnims[648][2] = 1413;
    gRiderSequenceInfo[648].Kind = KIND_BOARD;
    gBoardSequenceAnims[650][0] = 203;
    gBoardSequenceAnims[650][1] = 467;
    gBoardSequenceAnims[650][2] = 1413;
    gRiderSequenceInfo[650].Kind = KIND_BOARD;
    gBoardSequenceAnims[651][0] = 204;
    gBoardSequenceAnims[651][1] = 468;
    gBoardSequenceAnims[651][2] = 1413;
    gRiderSequenceInfo[651].Kind = KIND_BOARD;
    gBoardSequenceAnims[653][0] = 205;
    gBoardSequenceAnims[653][1] = 469;
    gBoardSequenceAnims[653][2] = 1413;
    gRiderSequenceInfo[653].Kind = KIND_BOARD;
    gBoardSequenceAnims[655][0] = 206;
    gBoardSequenceAnims[655][1] = 470;
    gBoardSequenceAnims[655][2] = 1413;
    gRiderSequenceInfo[655].Kind = KIND_BOARD;
    gBoardSequenceAnims[634][0] = 207;
    gBoardSequenceAnims[634][1] = 471;
    gBoardSequenceAnims[634][2] = 733;
    gRiderSequenceInfo[634].Kind = KIND_BOARD;
    gBoardSequenceAnims[636][0] = 208;
    gBoardSequenceAnims[636][1] = 472;
    gBoardSequenceAnims[636][2] = 734;
    gRiderSequenceInfo[636].Kind = KIND_BOARD;
    gBoardSequenceAnims[637][0] = 209;
    gBoardSequenceAnims[637][1] = 473;
    gBoardSequenceAnims[637][2] = 735;
    gRiderSequenceInfo[637].Kind = KIND_BOARD;
    gBoardSequenceAnims[638][0] = 210;
    gBoardSequenceAnims[638][1] = 474;
    gBoardSequenceAnims[638][2] = 736;
    gRiderSequenceInfo[638].Kind = KIND_BOARD;
    gBoardSequenceAnims[639][0] = 211;
    gBoardSequenceAnims[639][1] = 475;
    gBoardSequenceAnims[639][2] = 737;
    gRiderSequenceInfo[639].Kind = KIND_BOARD;
    gBoardSequenceAnims[640][0] = 212;
    gBoardSequenceAnims[640][1] = 476;
    gBoardSequenceAnims[640][2] = 738;
    gRiderSequenceInfo[640].Kind = KIND_BOARD;
    gBoardSequenceAnims[642][0] = 213;
    gBoardSequenceAnims[642][1] = 477;
    gBoardSequenceAnims[642][2] = 739;
    gRiderSequenceInfo[642].Kind = KIND_BOARD;
    gBoardSequenceAnims[643][0] = 215;
    gBoardSequenceAnims[643][1] = 479;
    gBoardSequenceAnims[643][2] = 741;
    gRiderSequenceInfo[643].Kind = KIND_BOARD;
    gBoardSequenceAnims[644][0] = 216;
    gBoardSequenceAnims[644][1] = 480;
    gBoardSequenceAnims[644][2] = 742;
    gRiderSequenceInfo[644].Kind = KIND_BOARD;
    gBoardSequenceAnims[645][0] = 214;
    gBoardSequenceAnims[645][1] = 478;
    gBoardSequenceAnims[645][2] = 740;
    gRiderSequenceInfo[645].Kind = KIND_BOARD;
    gBoardSequenceAnims[647][0] = 217;
    gBoardSequenceAnims[647][1] = 481;
    gBoardSequenceAnims[647][2] = 743;
    gRiderSequenceInfo[647].Kind = KIND_BOARD;
    gBoardSequenceAnims[652][0] = 218;
    gBoardSequenceAnims[652][1] = 482;
    gBoardSequenceAnims[652][2] = 744;
    gRiderSequenceInfo[652].Kind = KIND_BOARD;
    gBoardSequenceAnims[654][0] = 219;
    gBoardSequenceAnims[654][1] = 483;
    gBoardSequenceAnims[654][2] = 745;
    gRiderSequenceInfo[654].Kind = KIND_BOARD;
    gBoardSequenceAnims[656][0] = 220;
    gBoardSequenceAnims[656][1] = 484;
    gBoardSequenceAnims[656][2] = 746;
    gRiderSequenceInfo[656].Kind = KIND_BOARD;
    gBoardSequenceAnims[657][0] = 221;
    gBoardSequenceAnims[657][1] = 485;
    gBoardSequenceAnims[657][2] = 747;
    gRiderSequenceInfo[657].Kind = KIND_BOARD;
    gBoardSequenceAnims[635][0] = 1413;
    gBoardSequenceAnims[635][1] = 1413;
    gBoardSequenceAnims[635][2] = 731;
    gRiderSequenceInfo[635].Kind = KIND_BOARD;
    gBoardSequenceAnims[649][0] = 1413;
    gBoardSequenceAnims[649][1] = 1413;
    gBoardSequenceAnims[649][2] = 732;
    gRiderSequenceInfo[649].Kind = KIND_BOARD;
    gBoardSequenceAnims[658][0] = 222;
    gBoardSequenceAnims[658][1] = 486;
    gBoardSequenceAnims[658][2] = 1413;
    gRiderSequenceInfo[658].Kind = KIND_BOARD;
    gBoardSequenceAnims[659][0] = 223;
    gBoardSequenceAnims[659][1] = 487;
    gBoardSequenceAnims[659][2] = 1413;
    gRiderSequenceInfo[659].Kind = KIND_BOARD;
    gBoardSequenceAnims[667][0] = 224;
    gBoardSequenceAnims[667][1] = 488;
    gBoardSequenceAnims[667][2] = 1413;
    gRiderSequenceInfo[667].Kind = KIND_BOARD;
    gBoardSequenceAnims[672][0] = 225;
    gBoardSequenceAnims[672][1] = 489;
    gBoardSequenceAnims[672][2] = 1413;
    gRiderSequenceInfo[672].Kind = KIND_BOARD;
    gBoardSequenceAnims[674][0] = 226;
    gBoardSequenceAnims[674][1] = 490;
    gBoardSequenceAnims[674][2] = 1413;
    gRiderSequenceInfo[674].Kind = KIND_BOARD;
    gBoardSequenceAnims[676][0] = 227;
    gBoardSequenceAnims[676][1] = 491;
    gBoardSequenceAnims[676][2] = 1413;
    gRiderSequenceInfo[676].Kind = KIND_BOARD;
    gBoardSequenceAnims[677][0] = 228;
    gBoardSequenceAnims[677][1] = 492;
    gBoardSequenceAnims[677][2] = 1413;
    gRiderSequenceInfo[677].Kind = KIND_BOARD;
    gBoardSequenceAnims[679][0] = 229;
    gBoardSequenceAnims[679][1] = 493;
    gBoardSequenceAnims[679][2] = 1413;
    gRiderSequenceInfo[679].Kind = KIND_BOARD;
    gBoardSequenceAnims[681][0] = 230;
    gBoardSequenceAnims[681][1] = 494;
    gBoardSequenceAnims[681][2] = 1413;
    gRiderSequenceInfo[681].Kind = KIND_BOARD;
    gBoardSequenceAnims[660][0] = 231;
    gBoardSequenceAnims[660][1] = 495;
    gBoardSequenceAnims[660][2] = 750;
    gRiderSequenceInfo[660].Kind = KIND_BOARD;
    gBoardSequenceAnims[662][0] = 232;
    gBoardSequenceAnims[662][1] = 496;
    gBoardSequenceAnims[662][2] = 751;
    gRiderSequenceInfo[662].Kind = KIND_BOARD;
    gBoardSequenceAnims[663][0] = 233;
    gBoardSequenceAnims[663][1] = 497;
    gBoardSequenceAnims[663][2] = 752;
    gRiderSequenceInfo[663].Kind = KIND_BOARD;
    gBoardSequenceAnims[664][0] = 234;
    gBoardSequenceAnims[664][1] = 498;
    gBoardSequenceAnims[664][2] = 753;
    gRiderSequenceInfo[664].Kind = KIND_BOARD;
    gBoardSequenceAnims[665][0] = 235;
    gBoardSequenceAnims[665][1] = 499;
    gBoardSequenceAnims[665][2] = 754;
    gRiderSequenceInfo[665].Kind = KIND_BOARD;
    gBoardSequenceAnims[666][0] = 236;
    gBoardSequenceAnims[666][1] = 500;
    gBoardSequenceAnims[666][2] = 755;
    gRiderSequenceInfo[666].Kind = KIND_BOARD;
    gBoardSequenceAnims[668][0] = 237;
    gBoardSequenceAnims[668][1] = 501;
    gBoardSequenceAnims[668][2] = 756;
    gRiderSequenceInfo[668].Kind = KIND_BOARD;
    gBoardSequenceAnims[669][0] = 239;
    gBoardSequenceAnims[669][1] = 503;
    gBoardSequenceAnims[669][2] = 758;
    gRiderSequenceInfo[669].Kind = KIND_BOARD;
    gBoardSequenceAnims[670][0] = 240;
    gBoardSequenceAnims[670][1] = 504;
    gBoardSequenceAnims[670][2] = 759;
    gRiderSequenceInfo[670].Kind = KIND_BOARD;
    gBoardSequenceAnims[671][0] = 238;
    gBoardSequenceAnims[671][1] = 502;
    gBoardSequenceAnims[671][2] = 757;
    gRiderSequenceInfo[671].Kind = KIND_BOARD;
    gBoardSequenceAnims[673][0] = 241;
    gBoardSequenceAnims[673][1] = 505;
    gBoardSequenceAnims[673][2] = 760;
    gRiderSequenceInfo[673].Kind = KIND_BOARD;
    gBoardSequenceAnims[678][0] = 242;
    gBoardSequenceAnims[678][1] = 506;
    gBoardSequenceAnims[678][2] = 761;
    gRiderSequenceInfo[678].Kind = KIND_BOARD;
    gBoardSequenceAnims[680][0] = 243;
    gBoardSequenceAnims[680][1] = 507;
    gBoardSequenceAnims[680][2] = 762;
    gRiderSequenceInfo[680].Kind = KIND_BOARD;
    gBoardSequenceAnims[682][0] = 244;
    gBoardSequenceAnims[682][1] = 508;
    gBoardSequenceAnims[682][2] = 763;
    gRiderSequenceInfo[682].Kind = KIND_BOARD;
    gBoardSequenceAnims[683][0] = 245;
    gBoardSequenceAnims[683][1] = 509;
    gBoardSequenceAnims[683][2] = 764;
    gRiderSequenceInfo[683].Kind = KIND_BOARD;
    gBoardSequenceAnims[661][0] = 1413;
    gBoardSequenceAnims[661][1] = 1413;
    gBoardSequenceAnims[661][2] = 748;
    gRiderSequenceInfo[661].Kind = KIND_BOARD;
    gBoardSequenceAnims[675][0] = 1413;
    gBoardSequenceAnims[675][1] = 1413;
    gBoardSequenceAnims[675][2] = 749;
    gRiderSequenceInfo[675].Kind = KIND_BOARD;
    gBoardSequenceAnims[750][0] = 131;
    gBoardSequenceAnims[750][1] = 395;
    gBoardSequenceAnims[750][2] = 664;
    gRiderSequenceInfo[750].Kind = KIND_BOARD;
    gBoardSequenceAnims[743][0] = 300;
    gBoardSequenceAnims[743][1] = 300;
    gBoardSequenceAnims[743][2] = 300;
    gRiderSequenceInfo[743].Kind = KIND_BOARD;

    gRiderSequenceAnims[752][0] = 814;
    gRiderSequenceAnims[752][1] = 798;
    gRiderSequenceAnims[752][2] = 807;
    gRiderSequenceAnims[752][3] = 1413;
    gRiderSequenceAnims[752][4] = 1413;
    gRiderSequenceAnims[752][5] = 1413;
    gRiderSequenceAnims[752][6] = 1413;
    gRiderSequenceAnims[752][7] = 1413;
    gRiderSequenceAnims[752][8] = 1413;
    gRiderSequenceAnims[752][9] = 1413;
    gRiderSequenceAnims[752][10] = 1413;
    gRiderSequenceAnims[752][11] = 823;
    gRiderSequenceInfo[752].Kind = KIND_RIDER;
    gRiderSequenceAnims[753][0] = 815;
    gRiderSequenceAnims[753][1] = 799;
    gRiderSequenceAnims[753][2] = 808;
    gRiderSequenceAnims[753][3] = 1413;
    gRiderSequenceAnims[753][4] = 1413;
    gRiderSequenceAnims[753][5] = 1413;
    gRiderSequenceAnims[753][6] = 832;
    gRiderSequenceAnims[753][7] = 1413;
    gRiderSequenceAnims[753][8] = 830;
    gRiderSequenceAnims[753][9] = 1413;
    gRiderSequenceAnims[753][10] = 831;
    gRiderSequenceAnims[753][11] = 824;
    gRiderSequenceInfo[753].Kind = KIND_RIDER;
    gRiderSequenceAnims[754][0] = 816;
    gRiderSequenceAnims[754][1] = 800;
    gRiderSequenceAnims[754][2] = 808;
    gRiderSequenceAnims[754][3] = 1413;
    gRiderSequenceAnims[754][4] = 1413;
    gRiderSequenceAnims[754][5] = 1413;
    gRiderSequenceAnims[754][6] = 832;
    gRiderSequenceAnims[754][7] = 1413;
    gRiderSequenceAnims[754][8] = 830;
    gRiderSequenceAnims[754][9] = 1413;
    gRiderSequenceAnims[754][10] = 831;
    gRiderSequenceAnims[754][11] = 824;
    gRiderSequenceInfo[754].Kind = KIND_RIDER;
    gRiderSequenceAnims[755][0] = 817;
    gRiderSequenceAnims[755][1] = 801;
    gRiderSequenceAnims[755][2] = 809;
    gRiderSequenceAnims[755][3] = 1413;
    gRiderSequenceAnims[755][4] = 1413;
    gRiderSequenceAnims[755][5] = 1413;
    gRiderSequenceAnims[755][6] = 832;
    gRiderSequenceAnims[755][7] = 1413;
    gRiderSequenceAnims[755][8] = 830;
    gRiderSequenceAnims[755][9] = 1413;
    gRiderSequenceAnims[755][10] = 831;
    gRiderSequenceAnims[755][11] = 825;
    gRiderSequenceInfo[755].Kind = KIND_RIDER;
    gRiderSequenceAnims[756][0] = 818;
    gRiderSequenceAnims[756][1] = 802;
    gRiderSequenceAnims[756][2] = 811;
    gRiderSequenceAnims[756][3] = 1413;
    gRiderSequenceAnims[756][4] = 1413;
    gRiderSequenceAnims[756][5] = 1413;
    gRiderSequenceAnims[756][6] = 832;
    gRiderSequenceAnims[756][7] = 1413;
    gRiderSequenceAnims[756][8] = 830;
    gRiderSequenceAnims[756][9] = 1413;
    gRiderSequenceAnims[756][10] = 831;
    gRiderSequenceAnims[756][11] = 827;
    gRiderSequenceInfo[756].Kind = KIND_RIDER;
    gRiderSequenceAnims[757][0] = 819;
    gRiderSequenceAnims[757][1] = 803;
    gRiderSequenceAnims[757][2] = 811;
    gRiderSequenceAnims[757][3] = 1413;
    gRiderSequenceAnims[757][4] = 1413;
    gRiderSequenceAnims[757][5] = 1413;
    gRiderSequenceAnims[757][6] = 832;
    gRiderSequenceAnims[757][7] = 1413;
    gRiderSequenceAnims[757][8] = 830;
    gRiderSequenceAnims[757][9] = 1413;
    gRiderSequenceAnims[757][10] = 831;
    gRiderSequenceAnims[757][11] = 827;
    gRiderSequenceInfo[757].Kind = KIND_RIDER;
    gRiderSequenceAnims[758][0] = 820;
    gRiderSequenceAnims[758][1] = 804;
    gRiderSequenceAnims[758][2] = 808;
    gRiderSequenceAnims[758][3] = 1413;
    gRiderSequenceAnims[758][4] = 1413;
    gRiderSequenceAnims[758][5] = 1413;
    gRiderSequenceAnims[758][6] = 832;
    gRiderSequenceAnims[758][7] = 1413;
    gRiderSequenceAnims[758][8] = 830;
    gRiderSequenceAnims[758][9] = 1413;
    gRiderSequenceAnims[758][10] = 831;
    gRiderSequenceAnims[758][11] = 824;
    gRiderSequenceInfo[758].Kind = KIND_RIDER;
    gRiderSequenceAnims[759][0] = 821;
    gRiderSequenceAnims[759][1] = 805;
    gRiderSequenceAnims[759][2] = 812;
    gRiderSequenceAnims[759][3] = 1413;
    gRiderSequenceAnims[759][4] = 1413;
    gRiderSequenceAnims[759][5] = 1413;
    gRiderSequenceAnims[759][6] = 832;
    gRiderSequenceAnims[759][7] = 1413;
    gRiderSequenceAnims[759][8] = 830;
    gRiderSequenceAnims[759][9] = 1413;
    gRiderSequenceAnims[759][10] = 831;
    gRiderSequenceAnims[759][11] = 828;
    gRiderSequenceInfo[759].Kind = KIND_RIDER;
    gRiderSequenceAnims[760][0] = 822;
    gRiderSequenceAnims[760][1] = 806;
    gRiderSequenceAnims[760][2] = 813;
    gRiderSequenceAnims[760][3] = 1413;
    gRiderSequenceAnims[760][4] = 1413;
    gRiderSequenceAnims[760][5] = 1413;
    gRiderSequenceAnims[760][6] = 832;
    gRiderSequenceAnims[760][7] = 1413;
    gRiderSequenceAnims[760][8] = 830;
    gRiderSequenceAnims[760][9] = 1413;
    gRiderSequenceAnims[760][10] = 831;
    gRiderSequenceAnims[760][11] = 829;
    gRiderSequenceInfo[760].Kind = KIND_RIDER;
    gRiderSequenceAnims[761][0] = 833;
    gRiderSequenceAnims[761][1] = 834;
    gRiderSequenceAnims[761][2] = 835;
    gRiderSequenceAnims[761][3] = 836;
    gRiderSequenceAnims[761][4] = 837;
    gRiderSequenceAnims[761][5] = 838;
    gRiderSequenceAnims[761][6] = 839;
    gRiderSequenceAnims[761][7] = 840;
    gRiderSequenceAnims[761][8] = 841;
    gRiderSequenceAnims[761][9] = 842;
    gRiderSequenceAnims[761][10] = 843;
    gRiderSequenceAnims[761][11] = 844;
    gRiderSequenceInfo[761].Kind = KIND_RIDER;
    gRiderSequenceAnims[762][0] = 857;
    gRiderSequenceAnims[762][1] = 858;
    gRiderSequenceAnims[762][2] = 859;
    gRiderSequenceAnims[762][3] = 860;
    gRiderSequenceAnims[762][4] = 861;
    gRiderSequenceAnims[762][5] = 862;
    gRiderSequenceAnims[762][6] = 863;
    gRiderSequenceAnims[762][7] = 864;
    gRiderSequenceAnims[762][8] = 865;
    gRiderSequenceAnims[762][9] = 866;
    gRiderSequenceAnims[762][10] = 867;
    gRiderSequenceAnims[762][11] = 868;
    gRiderSequenceInfo[762].Kind = KIND_RIDER;
    gRiderSequenceAnims[763][0] = 869;
    gRiderSequenceAnims[763][1] = 870;
    gRiderSequenceAnims[763][2] = 871;
    gRiderSequenceAnims[763][3] = 872;
    gRiderSequenceAnims[763][4] = 873;
    gRiderSequenceAnims[763][5] = 874;
    gRiderSequenceAnims[763][6] = 875;
    gRiderSequenceAnims[763][7] = 876;
    gRiderSequenceAnims[763][8] = 877;
    gRiderSequenceAnims[763][9] = 878;
    gRiderSequenceAnims[763][10] = 879;
    gRiderSequenceAnims[763][11] = 880;
    gRiderSequenceInfo[763].Kind = KIND_RIDER;
    gRiderSequenceAnims[764][0] = 881;
    gRiderSequenceAnims[764][1] = 882;
    gRiderSequenceAnims[764][2] = 883;
    gRiderSequenceAnims[764][3] = 884;
    gRiderSequenceAnims[764][4] = 885;
    gRiderSequenceAnims[764][5] = 886;
    gRiderSequenceAnims[764][6] = 887;
    gRiderSequenceAnims[764][7] = 888;
    gRiderSequenceAnims[764][8] = 889;
    gRiderSequenceAnims[764][9] = 890;
    gRiderSequenceAnims[764][10] = 891;
    gRiderSequenceAnims[764][11] = 892;
    gRiderSequenceInfo[764].Kind = KIND_RIDER;
    gRiderSequenceAnims[765][0] = 893;
    gRiderSequenceAnims[765][1] = 894;
    gRiderSequenceAnims[765][2] = 895;
    gRiderSequenceAnims[765][3] = 896;
    gRiderSequenceAnims[765][4] = 897;
    gRiderSequenceAnims[765][5] = 898;
    gRiderSequenceAnims[765][6] = 899;
    gRiderSequenceAnims[765][7] = 900;
    gRiderSequenceAnims[765][8] = 901;
    gRiderSequenceAnims[765][9] = 902;
    gRiderSequenceAnims[765][10] = 903;
    gRiderSequenceAnims[765][11] = 904;
    gRiderSequenceInfo[765].Kind = KIND_RIDER;
    gRiderSequenceAnims[766][0] = 845;
    gRiderSequenceAnims[766][1] = 846;
    gRiderSequenceAnims[766][2] = 847;
    gRiderSequenceAnims[766][3] = 848;
    gRiderSequenceAnims[766][4] = 849;
    gRiderSequenceAnims[766][5] = 850;
    gRiderSequenceAnims[766][6] = 851;
    gRiderSequenceAnims[766][7] = 852;
    gRiderSequenceAnims[766][8] = 853;
    gRiderSequenceAnims[766][9] = 854;
    gRiderSequenceAnims[766][10] = 855;
    gRiderSequenceAnims[766][11] = 856;
    gRiderSequenceInfo[766].Kind = KIND_RIDER;

    int variant = 0;
    for (int i = 0; i < 767; i++) {
        gSequenceVariants[i].Count = 0;
    }
    ADD_VARIANT(variant, 517, 116, 380, 649);
    ADD_VARIANT(variant, 517, 117, 381, 650);
    ADD_VARIANT(variant, 517, 118, 382, 651);
    ADD_VARIANT(variant, 518, 119, 383, 652);
    ADD_VARIANT(variant, 518, 120, 384, 653);
    ADD_VARIANT(variant, 518, 121, 385, 654);
    ADD_VARIANT(variant, 519, 122, 386, 655);
    ADD_VARIANT(variant, 520, 123, 387, 656);
    ADD_VARIANT(variant, 521, 127, 391, 660);
    ADD_VARIANT(variant, 521, 128, 392, 661);
    ADD_VARIANT(variant, 522, 125, 389, 658);
    ADD_VARIANT(variant, 522, 126, 390, 659);
    ADD_VARIANT(variant, 574, 102, 366, 628);
    ADD_VARIANT(variant, 574, 103, 367, 629);
    ADD_VARIANT(variant, 574, 104, 368, 630);
    ADD_VARIANT(variant, 532, 46, 310, 572);
    ADD_VARIANT(variant, 532, 47, 311, 573);
    ADD_VARIANT(variant, 532, 48, 312, 574);
    ADD_VARIANT(variant, 532, 49, 313, 575);
    ADD_VARIANT(variant, 532, 50, 314, 576);
    ADD_VARIANT(variant, 532, 51, 315, 577);
    ADD_VARIANT(variant, 532, 52, 316, 578);
    ADD_VARIANT(variant, 532, 53, 317, 579);
    ADD_VARIANT(variant, 532, 54, 318, 580);
    ADD_VARIANT(variant, 532, 55, 319, 581);
    ADD_VARIANT(variant, 533, 37, 301, 563);
    ADD_VARIANT(variant, 533, 38, 302, 564);
    ADD_VARIANT(variant, 533, 39, 303, 565);
    ADD_VARIANT(variant, 533, 40, 304, 566);
    ADD_VARIANT(variant, 533, 41, 305, 567);
    ADD_VARIANT(variant, 533, 42, 306, 568);
    ADD_VARIANT(variant, 533, 43, 307, 569);
    ADD_VARIANT(variant, 533, 44, 308, 570);
    ADD_VARIANT(variant, 533, 45, 309, 571);
    ADD_VARIANT(variant, 529, 56, 320, 582);
    ADD_VARIANT(variant, 529, 57, 321, 583);
    ADD_VARIANT(variant, 529, 58, 322, 584);
    ADD_VARIANT(variant, 529, 59, 323, 585);
    ADD_VARIANT(variant, 529, 60, 324, 586);
    ADD_VARIANT(variant, 531, 61, 325, 587);
    ADD_VARIANT(variant, 531, 62, 326, 588);
    ADD_VARIANT(variant, 531, 63, 327, 589);
    ADD_VARIANT(variant, 531, 64, 328, 590);
    ADD_VARIANT(variant, 531, 65, 329, 591);
    ADD_VARIANT(variant, 530, 66, 330, 592);
    ADD_VARIANT(variant, 530, 67, 331, 593);
    ADD_VARIANT(variant, 530, 68, 332, 594);
    ADD_VARIANT(variant, 530, 69, 333, 595);
    ADD_VARIANT(variant, 530, 70, 334, 596);
}
#undef ADD_VARIANT
#endif

INCLUDE_ASM("ai/boarderanim", __14cAIUnknown46C0);
#ifdef SKIP_ASM
cAIUnknown46C0::cAIUnknown46C0()
{
    if (gAnimMapReady == 0) {
        initAnimMap();
        gAnimMapReady = 1;
    }
    reset();
}
#endif

INCLUDE_ASM("ai/boarderanim", reset__14cAIUnknown46C0);
#ifdef SKIP_ASM
void cAIUnknown46C0::reset()
{
    for (int i = 0; i < 3; i++) {
        Layers[i].clear();
        SequenceIds[i] = 0x300;
    }
    HeadingOffset = 0.0f;
    GraftingMask = 0xFFFFFFFF;
    FrameRateFactor = 1.0f;
    Unknown014 = 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", getCurrentAnimCategory__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::getCurrentAnimCategory(int layer)
{
    if (SequenceIds[layer] == 0x300) {
        return 8;
    }
    return gRiderSequenceInfo[SequenceIds[layer]].Unknown00;
}
#endif

INCLUDE_ASM("ai/boarderanim", changeHeadingOffset__14cAIUnknown46C0f);
#ifdef SKIP_ASM
void cAIUnknown46C0::changeHeadingOffset(float delta)
{
    for (int i = 0; i < 3; i++) {
        Layers[i].changeHeadingOffset(delta);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", changeIsFlipped__14cAIUnknown46C0b);
#ifdef SKIP_ASM
void cAIUnknown46C0::changeIsFlipped(bool value)
{
    for (int i = 0; i < 3; i++) {
        Layers[i].setIsFlipped(value);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", stopKind__14cAIUnknown46C0i);
#ifdef SKIP_ASM
// Descriptive names: the first sequence of a layer, and the node that ends it. Inlined in retail, as in
// expireAnimation: written in place, stopKind drops to 90.3%.
static inline cSkelSequence* getHead(tSkelSequenceList* list) { return list->Head.Next; }
static inline cSkelSequence* getTail(tSkelSequenceList* list) { return &list->Tail; }

void cAIUnknown46C0::stopKind(int kind)
{
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = getTail(&Layers[i]);
        for (cBoarderSequence* sequence = static_cast<cBoarderSequence*>(getHead(&Layers[i])); sequence != end;
             sequence = static_cast<cBoarderSequence*>(sequence->Next)) {
            int id = sequence->Id; // read before the test, as in retail
            if (kind == 28 || gRiderSequenceInfo[id].Unknown00 == kind) {
                sequence->Unknown60 = -1;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0015F020__14cAIUnknown46C0);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F020()
{
    Layers[1].clear();
    SequenceIds[1] = 0x300;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_0015F050__14cAIUnknown46C0);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F050()
{
    Layers[1].fadeOutAll(10);
}
#endif

#ifdef SKIP_ASM
// The animations of a rider's ride style: what each number is for is unknown.
// Descriptive name: The animations of the four directions in the air, for each kind of board.
extern const int kAirDirectionAnims[][5];
// Descriptive name: The animations of turning and crouching, for each kind of board.
extern const int kTurnAnims[][10];
// Descriptive name: The animations of winding up for a jump, for each kind of board and way on a rail.
extern const int kPrewindAnims[][10][5];
// Descriptive name: The animations of leaning, for each kind of board and way on a rail.
extern const int kRailTurnAnims[][6][5];
// Descriptive name: The animation of the turn to switch in the air, for each kind of board.
extern const int kAirToSwitchAnims[];
// Descriptive name: The animations of riding switch, upright and crouched.
extern const int kSwitchAnims[][2];

// Descriptive name: used by the two functions that blend by the direction of a pair of rider values. bracket of
// math/eamath.h has other branches: with it both get worse.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
#endif

INCLUDE_RODATA("ai/boarderanim", D_00379100);

INCLUDE_ASM("ai/boarderanim", startSequence__14cAIUnknown46C0P16cBoarderSequenceP17tSkelSequenceListiii);
#ifdef SKIP_ASM
int cAIUnknown46C0::startSequence(cBoarderSequence* sequence, tSkelSequenceList* list, int id, int offset, int start)
{
    int animation = mapAIDToGAD(id, Rider);
    if (animation == 0x585) {
        sequence->unknownSlot0();
        return 0x300;
    }
    tRiderSequenceInfo* info = &gRiderSequenceInfo[id];
    sequence->Unknown68 = 1;
    sequence->Id = id;
    sequence->Unknown28 = 1;
    sequence->setAnimID(0, animation);
    sequence->Unknown64 = Unknown014;
    sequence->Unknown14 = HeadingOffset;
    sequence->Count = 1;
    sequence->Unknown18 = GraftingMask;
    int frame = 0;
    switch (start) {
    case 1:
        if (sequence->getMark(0) != 0xFFFF) {
            frame = sequence->getMark(0);
        }
        break;
    case 2:
        if (sequence->getMark(1) != 0xFFFF) {
            frame = sequence->getMark(1);
        }
        break;
    case 3:
        if (sequence->getMark(2) != 0xFFFF) {
            frame = sequence->getMark(2);
        }
        break;
    case 4:
        if (sequence->getMark(3) != 0xFFFF) {
            frame = sequence->getMark(3);
        }
        break;
    case 6:
        frame = sequence->Animations[0]->Frames->Count - 1;
        break;
    case 5:
        break;
    }
    frame += offset;
    float time = frame;
    sequence->Frames[0] = time < 0.0f ? 0.0f : time;
    sequence->Unknown10 = FrameRateFactor;
    switch (info->UpdateType) {
    case 1:
        sequence->Unknown60 = sequence->Animations[0]->Frames->Marks[1];
        break;
    case 2:
        sequence->Unknown60 = sequence->Animations[0]->Frames->Count - 1;
        break;
    case 3:
        sequence->Unknown20 = 1;
        break;
    }
    sequence->Unknown08 = 1.0f;
    sequence->setFadeOutFrame(info->Unknown18);
    int frames = info->Unknown14;
    if (frames == 0) {
        list->clear();
        func_0015F020();
    } else if (list == &Layers[1] || list->Head.Next != &list->Tail) {
        list->func_0015A760();
        list->fadeOutAll(frames);
        sequence->Unknown08 = 0.0f;
        sequence->fadeIn(frames);
    }
    list->addHead(sequence);
    return id;
}
#endif

INCLUDE_ASM("ai/boarderanim", checkForSoundEvents__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::checkForSoundEvents(cBoarderSequence* sequence)
{
    for (int i = 0; i < 4; i++) {
        if ((sequence->SoundFlags >> i) & 1) {
            gpBXAudio->PlayScriptEvent(Rider, sequence->Animations[0]->Frames->Unknown1C[i]);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", updateAnimation__14cAIUnknown46C0f);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateAnimation(float value)
{
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = &(Layers + i)->Tail;
        for (cSkelSequence* node = (Layers + i)->Head.Next; node != end; node = node->Next) {
            updateRule(static_cast<cBoarderSequence*>(node), value);
        }
    }
    setupAnimation();
}
#endif

INCLUDE_ASM("ai/boarderanim", updateRule__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateRule(cBoarderSequence* sequence, float delta)
{
    switch (gRiderSequenceInfo[sequence->Id].UpdateType) {
    case 0:
        onUpdateFWD(sequence, delta);
        break;
    case 1:
        updatePlain(sequence, delta);
        break;
    case 2:
        onUpdateHOLD_LAST(sequence, delta);
        break;
    case 3:
        onUpdateCYCLE(sequence, delta);
        break;
    case 4:
        updateTurn(sequence, delta);
        break;
    case 5:
        updateSwitch(sequence, delta);
        break;
    case 6:
        func_00161300(sequence);
        break;
    case 7:
        updateLean(sequence, delta);
        break;
    case 8:
        updateAirSwitch(sequence);
        break;
    case 9:
        updateAirTurn(sequence);
        break;
    case 10:
        func_00160B20(sequence);
        break;
    case 11:
        onUpdateASYNC_GATEROCK(sequence);
        break;
    }
    checkForSoundEvents(sequence);
    sequence->unknownSlot2();
}
#endif

INCLUDE_ASM("ai/boarderanim", expireRule__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::expireRule(cBoarderSequence* sequence)
{
    int id = sequence->Id;
    int layer = gRiderSequenceInfo[id].Layer;
    if (sequence->Unknown68) {
        switch (gRiderSequenceInfo[id].EndType) {
        case 0:
            SequenceIds[layer] = onExpireNOP(sequence, id);
            break;
        case 1:
            SequenceIds[layer] = func_001613A0(sequence);
            break;
        case 2:
            SequenceIds[layer] = func_00161528(sequence);
            break;
        case 3:
            SequenceIds[layer] = func_00161360(sequence);
            break;
        case 4:
            SequenceIds[layer] = func_00161400(sequence);
            break;
        case 5:
            SequenceIds[layer] = func_00161568(sequence);
            break;
        case 6:
            SequenceIds[layer] = func_001615A8(sequence);
            break;
        case 7:
            SequenceIds[layer] = func_001615E8(sequence);
            break;
        }
    } else {
        Layers[layer].func_00203BD8(sequence);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", expireAnimation__14cAIUnknown46C0);
#ifdef SKIP_ASM
void cAIUnknown46C0::expireAnimation()
{
    cBoarderSequence* ended[12];
    int count = 0;
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = getTail(&Layers[i]);
        for (cSkelSequence* node = getHead(&Layers[i]); node != end; node = node->Next) {
            if (node->Unknown24) {
                ended[count++] = static_cast<cBoarderSequence*>(node);
            }
        }
    }
    for (int j = 0; j < count; j++) {
        expireRule(ended[j]);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", setupAnimation__14cAIUnknown46C0);
#ifdef SKIP_ASM
void cAIUnknown46C0::setupAnimation()
{
    cBoarderSequence* sequences[12];
    cBoarderSequence* sequence;
    int count = 0;
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = getTail(&Layers[i]);
        for (sequence = static_cast<cBoarderSequence*>(getHead(&Layers[i])); sequence != end;
             sequence = static_cast<cBoarderSequence*>(sequence->Next)) {
            if (sequence->Unknown08 > 0.0f) {
                sequences[count++] = sequence;
            }
        }
    }
    for (int i = 0; i < Rider->Model.getNumSkeletons(); i++) {
        cBoarderSkeleton* skeleton = Rider->Model.getSkeleton(i);
        int id = skeleton->Unknown384;
        skeleton->reset();
        for (int j = 0; j < count; j++) {
            sequence = sequences[j];
            for (int k = 0; k < sequence->Count; k++) {
                tSequenceAnim* anim = sequence->Animations[k];
                if (sequence->Weights[k] != 0.0f) {
                    for (int m = 0; m < anim->Frames->ChildCount; m++) {
                        tSequenceAnim* child = anim->Children[m];
                        if (child->Frames->Unknown08 == id) {
                            skeleton->addAnim(child, sequence->Frames[k], sequence->Weights[k] * sequence->Unknown08,
                                                    sequence->Unknown14, sequence->Unknown64, sequence->Unknown18);
                        }
                    }
                }
            }
        }
        skeleton->mixAnimations();
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", getCurrentAnimPosition__14cAIUnknown46C0i);
#ifdef SKIP_ASM
t4Vector cAIUnknown46C0::getCurrentAnimPosition(int layer)
{
    int sequence = mapAIDToGAD(SequenceIds[layer], Rider);
    tAnimKey key = gAnimBankMan.getKey(sequence);
    t4Vector position;
    gAnimBankMan.getPosition(key, position);
    position *= Rider->Entry->Scale;
    return position;
}
#endif

INCLUDE_ASM("ai/boarderanim", getAnimMark__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::getAnimMark(int id)
{
    int sequence = mapAIDToGAD(id, Rider);
    tAnimKey key = gAnimBankMan.getKey(sequence);
    for (int i = 0; i < 4; i++) {
        int mark = gAnimBankMan.getMark(key, i);
        if (mark >= 0) {
            return mark;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("ai/boarderanim", setAnimMark__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
// Sets the first mark an animation has; -1 clears them all.
void cAIUnknown46C0::setAnimMark(int id, int mark)
{
    int sequence = mapAIDToGAD(id, Rider);
    tAnimKey key = gAnimBankMan.getKey(sequence);
    for (int i = 0; i < 4; i++) {
        if (gAnimBankMan.getMark(key, i) >= 0) {
            gAnimBankMan.setMark(key, i, mark);
            break;
        }
    }
    if (mark == -1) {
        for (int i = 0; i < 4; i++) {
            gAnimBankMan.setMark(key, i, -1);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", play__14cAIUnknown46C0iii);
#ifdef SKIP_ASM
int cAIUnknown46C0::play(int id, int arg, int frames)
{
    int layer = gRiderSequenceInfo[id].Layer;
    tSkelSequenceList* list = &Layers[layer];
    SequenceIds[layer] = startSequence(list->newSequence(), list, id, arg, frames);
    gpBXAudio->func_00235778(getCurrentAnimCategory(layer));
    return SequenceIds[layer];
}
#endif

INCLUDE_ASM("ai/boarderanim", getCurrentAnimID__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::getCurrentAnimID(int layer)
{
    return SequenceIds[layer];
}
#endif

INCLUDE_ASM("ai/boarderanim", getCurrentAnimMarkTime__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
float cAIUnknown46C0::getCurrentAnimMarkTime(int mark, int layer)
{
    int sequence = mapAIDToGAD(SequenceIds[layer], Rider);
    tAnimKey key = gAnimBankMan.getKey(sequence);
    return gAnimBankMan.getMarkTime(key, mark - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", getCurrentAnimFramePercent__14cAIUnknown46C0i);
#ifdef SKIP_ASM
float cAIUnknown46C0::getCurrentAnimFramePercent(int layer)
{
    cBoarderSequence* sequence = Layers[layer].getSequence(SequenceIds[layer]);
    if (!sequence) {
        return 1.0f;
    }
    return sequence->getProgress();
}
#endif

INCLUDE_ASM("ai/boarderanim", getCurrentAnimDuration__14cAIUnknown46C0i);
#ifdef SKIP_ASM
float cAIUnknown46C0::getCurrentAnimDuration(int layer)
{
    cBoarderSequence* sequence = Layers[layer].getSequence(SequenceIds[layer]);
    if (!sequence) {
        return 0.0f;
    }
    return sequence->Animations[0]->Frames->Count / (sequence->Unknown10 * 30.0f);
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEndFlag__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::isCurrentAnimEndFlag(int layer)
{
    cBoarderSequence* sequence = Layers[layer].getSequence(SequenceIds[layer]);
    if (sequence) {
        return sequence->hasEnded();
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEventSet__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
int cAIUnknown46C0::isCurrentAnimEventSet(int bit, int layer)
{
    cBoarderSequence* sequence = Layers[layer].getSequence(SequenceIds[layer]);
    return (sequence->Flags74 >> (bit - 1)) & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", isCurrentAnimEventJustSet__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
int cAIUnknown46C0::isCurrentAnimEventJustSet(int bit, int layer)
{
    cBoarderSequence* sequence = Layers[layer].getSequence(SequenceIds[layer]);
    return (sequence->Flags75 >> (bit - 1)) & 1;
}
#endif

INCLUDE_ASM("ai/boarderanim", writeToReplayFrame__14cAIUnknown46C0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown46C0::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateSize = 0x24;
    StateMarker = 0xDEADBEF6;
    frame->write(reinterpret_cast<const char*>(this), 0x24);
    for (int i = 0; i < 3; i++) {
        Layers[i].writeToReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", readFromReplayFrame__14cAIUnknown46C0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown46C0::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x24);
    for (int i = 0; i < 3; i++) {
        Layers[i].clear();
        Layers[i].readFromReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", updateAirSwitch__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateAirSwitch(cBoarderSequence* sequence)
{
    float progress = Rider->Unknown1F0.X;
    sequence->setAnimID(0, kAirToSwitchAnims[Rider->BoardKind]);
    sequence->Weights[0] = 1.0f;
    sequence->Count = 1;
    sequence->Frames[0] = progress * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", updateAirTurn__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateAirTurn(cBoarderSequence* sequence)
{
    float x = Rider->Unknown27C;
    int style = Rider->BoardKind;
    float y = Rider->Unknown280;
    if (x == 0.0f && y == 0.0f) {
        sequence->setAnimID(0, kAirDirectionAnims[style][4]);
        sequence->Frames[0] = 0.0f;
        sequence->Weights[0] = 1.0f;
        sequence->Count = 1;
        return;
    }
    float angle = Rider->IsRidingFakie ? EA::Math::fATan2(-y, -x) : EA::Math::fATan2(y, x);
    float rest = 0.0f; // retail loads this 0 before the first test
    if (angle >= 1.5707964f) {
        rest = angle - 1.5707964f;
        sequence->setAnimID(0, kAirDirectionAnims[style][0]);
        sequence->setAnimID(1, kAirDirectionAnims[style][2]);
    } else if (angle >= 0.0f) {
        rest = angle - 0.0f;
        sequence->setAnimID(0, kAirDirectionAnims[style][2]);
        sequence->setAnimID(1, kAirDirectionAnims[style][1]);
    } else if (angle <= -1.5707964f) {
        rest = angle - -1.5707964f;
        sequence->setAnimID(0, kAirDirectionAnims[style][0]);
        sequence->setAnimID(1, kAirDirectionAnims[style][3]);
    } else {
        rest = angle - 0.0f;
        sequence->setAnimID(0, kAirDirectionAnims[style][3]);
        sequence->setAnimID(1, kAirDirectionAnims[style][1]);
    }
    float length = EA::Math::fSqrt(y * y + x * x);
    length = clamp(length, 0.0f, 1.0f);
    float weight = EA::Math::fAbs(rest) * 0.63661977f;
    sequence->Count = 2;
    sequence->Weights[0] = weight;
    sequence->Weights[1] = 1.0f - weight;
    sequence->Frames[0] = length * (sequence->Animations[0]->Frames->Count - 1);
    sequence->Frames[1] = length * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", updateSwitch__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateSwitch(cBoarderSequence* sequence, float delta)
{
    int index = Rider->BoardKind;
    float weight = Rider->Crouch.X;
    sequence->setAnimID(0, kSwitchAnims[index][0]);
    sequence->Count = 1;
    sequence->Weights[0] = 1.0f - weight;
    sequence->updateFrames(delta);
    sequence->setAnimID(1, kSwitchAnims[index][1]);
    sequence->Weights[1] = weight;
    float progress = sequence->getProgress();
    sequence->Count = 2;
    sequence->Frames[1] = progress * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", updateTurn__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateTurn(cBoarderSequence* sequence, float delta)
{
    float x = Rider->AnimLean.X;
    float lengthX = EA::Math::fAbs(x);
    float y = Rider->Brake.X;
    float lengthY = EA::Math::fAbs(y);
    float blend = Rider->Crouch.X;
    int style = Rider->BoardKind;
    if (Rider->IsRidingFakie) {
        y = -y;
        x = -x;
    }
    if (x == 0.0f && lengthY == 0.0f && (style != 2 || blend == 1.0f || blend == 0.0f)) {
        sequence->Count = 2;
        sequence->Weights[0] = 1.0f - blend;
        sequence->Weights[1] = blend;
        sequence->setAnimID(0, kTurnAnims[style][4]);
        sequence->setAnimID(1, kTurnAnims[style][5]);
        sequence->Unknown20 = 1;
        sequence->updateFrames(delta);
        return;
    }
    if (lengthY == 0.0f) {
        if (style == 2) {
            float twice = blend * 2.0f;
            if (blend < 0.5f) {
                sequence->Weights[0] = 1.0f - twice;
                sequence->Weights[1] = twice;
                if (x > 0.0f) {
                    sequence->setAnimID(0, kTurnAnims[2][1]);
                    sequence->setAnimID(1, kTurnAnims[2][9]);
                } else {
                    sequence->setAnimID(0, kTurnAnims[2][0]);
                    sequence->setAnimID(1, kTurnAnims[2][8]);
                }
            } else {
                sequence->Weights[0] = 2.0f - twice;
                sequence->Weights[1] = twice - 1.0f;
                if (x > 0.0f) {
                    sequence->setAnimID(0, kTurnAnims[2][9]);
                    sequence->setAnimID(1, kTurnAnims[2][3]);
                } else {
                    sequence->setAnimID(0, kTurnAnims[2][8]);
                    sequence->setAnimID(1, kTurnAnims[2][2]);
                }
            }
        } else {
            sequence->Weights[0] = 1.0f - blend;
            sequence->Weights[1] = blend;
            if (x > 0.0f) {
                sequence->setAnimID(0, kTurnAnims[style][1]);
                sequence->setAnimID(1, kTurnAnims[style][3]);
            } else {
                sequence->setAnimID(0, kTurnAnims[style][0]);
                sequence->setAnimID(1, kTurnAnims[style][2]);
            }
        }
        sequence->Count = 2;
        sequence->Frames[0] = lengthX * (sequence->Animations[0]->Frames->Count - 1);
        sequence->Frames[1] = lengthX * (sequence->Animations[1]->Frames->Count - 1);
    } else {
        sequence->Count = 2;
        sequence->Weights[0] = 1.0f - lengthY;
        sequence->Weights[1] = lengthY;
        if (x > 0.0f) {
            sequence->setAnimID(0, kTurnAnims[style][1]);
        } else {
            sequence->setAnimID(0, kTurnAnims[style][0]);
        }
        if (y > 0.0f) {
            sequence->setAnimID(1, kTurnAnims[style][6]);
        } else {
            sequence->setAnimID(1, kTurnAnims[style][7]);
        }
        sequence->Frames[0] = lengthX * (sequence->Animations[0]->Frames->Count - 1);
        sequence->Frames[1] = lengthY * (sequence->Animations[1]->Frames->Count - 1);
    }
}
#endif

INCLUDE_ASM("ai/boarderanim", onUpdateASYNC_GATEROCK__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::onUpdateASYNC_GATEROCK(cBoarderSequence* sequence)
{
    sequence->Frames[0] = Rider->Unknown238.X * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00160B20__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00160B20(cBoarderSequence* sequence)
{
    float x = Rider->Unknown220.X;
    int index = Rider->RailslideMode;
    float blend = Rider->Crouch.X;
    float y = Rider->Unknown22C.X;
    int style = Rider->BoardKind;
    if (x == 0.0f && y == 0.0f) {
        sequence->setAnimID(0, kPrewindAnims[style][0][index]);
        sequence->Frames[0] = 0.0f;
        sequence->Weights[0] = 1.0f - blend;
        sequence->setAnimID(1, kPrewindAnims[style][1][index]);
        sequence->Count = 2;
        sequence->Weights[1] = blend;
        sequence->Frames[1] = blend * (sequence->Animations[1]->Frames->Count - 1);
        return;
    }
    float angle = Rider->IsRidingFakie ? EA::Math::fATan2(-y, -x) : EA::Math::fATan2(y, x);
    float rest = 0.0f; // retail loads this 0 before the first test
    if (angle >= 2.3561945f) {
        rest = angle - 2.3561945f;
        sequence->setAnimID(0, kPrewindAnims[style][2][index]);
        sequence->setAnimID(1, kPrewindAnims[style][3][index]);
    } else if (angle >= 1.5707964f) {
        rest = angle - 1.5707964f;
        sequence->setAnimID(0, kPrewindAnims[style][3][index]);
        sequence->setAnimID(1, kPrewindAnims[style][4][index]);
    } else if (angle >= 0.7853982f) {
        rest = angle - 0.7853982f;
        sequence->setAnimID(0, kPrewindAnims[style][4][index]);
        sequence->setAnimID(1, kPrewindAnims[style][5][index]);
    } else if (angle >= 0.0f) {
        rest = angle - 0.0f;
        sequence->setAnimID(0, kPrewindAnims[style][5][index]);
        sequence->setAnimID(1, kPrewindAnims[style][6][index]);
    } else if (angle <= -2.3561945f) {
        rest = angle - -2.3561945f;
        sequence->setAnimID(0, kPrewindAnims[style][2][index]);
        sequence->setAnimID(1, kPrewindAnims[style][9][index]);
    } else if (angle <= -1.5707964f) {
        rest = angle - -1.5707964f;
        sequence->setAnimID(0, kPrewindAnims[style][9][index]);
        sequence->setAnimID(1, kPrewindAnims[style][8][index]);
    } else if (angle <= -0.7853982f) {
        rest = angle - -0.7853982f;
        sequence->setAnimID(0, kPrewindAnims[style][8][index]);
        sequence->setAnimID(1, kPrewindAnims[style][7][index]);
    } else {
        rest = angle - 0.0f;
        sequence->setAnimID(0, kPrewindAnims[style][7][index]);
        sequence->setAnimID(1, kPrewindAnims[style][6][index]);
    }
    float length = EA::Math::fSqrt(y * y + x * x);
    length = clamp(length, 0.0f, 1.0f);
    float weight = EA::Math::fAbs(rest) * 1.2732395f;
    sequence->Frames[0] = length * (sequence->Animations[0]->Frames->Count - 1);
    sequence->Weights[0] = blend * weight;
    sequence->Frames[1] = length * (sequence->Animations[1]->Frames->Count - 1);
    sequence->Weights[1] = blend * (1.0f - weight);
    sequence->setAnimID(2, kPrewindAnims[style][0][index]);
    sequence->Count = 3;
    sequence->Frames[2] = 0.0f;
    sequence->Weights[2] = 1.0f - blend;
}
#endif

INCLUDE_ASM("ai/boarderanim", updateLean__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::updateLean(cBoarderSequence* sequence, float delta)
{
    float weight = Rider->Crouch.X;
    float speed = Rider->Lean.X;
    float amount = EA::Math::fAbs(speed);
    int kind = Rider->RailslideMode;
    int style = Rider->getUnknown420();
    sequence->Count = 2;
    sequence->Weights[0] = 1.0f - weight;
    sequence->Weights[1] = weight;
    if (amount == 0.0f || kind == 1 || kind == 2) {
        sequence->setAnimID(0, kRailTurnAnims[style][4][kind]);
        sequence->setAnimID(1, kRailTurnAnims[style][5][kind]);
        sequence->Unknown20 = 1;
        sequence->updateFrames(delta);
        return;
    }
    if (speed > 0.0f) {
        sequence->setAnimID(0, kRailTurnAnims[style][0][kind]);
        sequence->setAnimID(1, kRailTurnAnims[style][1][kind]);
    } else {
        sequence->setAnimID(0, kRailTurnAnims[style][2][kind]);
        sequence->setAnimID(1, kRailTurnAnims[style][3][kind]);
    }
    sequence->Frames[0] = amount * (sequence->Animations[0]->Frames->Count - 1);
    sequence->Frames[1] = amount * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00161300__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00161300(cBoarderSequence* sequence)
{
    sequence->Frames[0] = (1.0f - Rider->Crouch.X) * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("ai/boarderanim", onUpdateFWD__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::onUpdateFWD(cBoarderSequence* sequence, float delta)
{
    sequence->updateFrames(delta);
}
#endif

INCLUDE_ASM("ai/boarderanim", updatePlain__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::updatePlain(cBoarderSequence* sequence, float delta)
{
    sequence->updateFrames(delta);
}
#endif

INCLUDE_ASM("ai/boarderanim", onUpdateHOLD_LAST__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::onUpdateHOLD_LAST(cBoarderSequence* sequence, float delta)
{
    sequence->updateFrames(delta);
}
#endif

INCLUDE_ASM("ai/boarderanim", onUpdateCYCLE__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::onUpdateCYCLE(cBoarderSequence* sequence, float delta)
{
    sequence->updateFrames(delta);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00161360__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161360(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return play(kAID_R_FAKIECRUISE, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001613A0__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_001613A0(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    cBoarder* rider = Rider;
    rider->Brake.clear();
    rider->Crouch.clear();
    return play(kAID_RL_BASECYCLEFAST, 0, 5);
}
#endif

// Animations, picked by trick or style (see above).
extern const int kAirToSwitchAnims[4] = {
    0x51, 0x159, 0x261, 0,
};

// Animations by style (see above).
extern const int kAirDirectionAnims[3][5] = {
    { 0x1D, 0x1E, 0x1C, 0x1B, 0x51 },
    { 0x124, 0x125, 0x123, 0x122, 0x159 },
    { 0x22B, 0x22C, 0x22A, 0x229, 0x261 },
};

// Animations by style (see above).
extern const int kSwitchAnims[3][2] = {
    { 0x70, 0x88 },
    { 0x178, 0x190 },
    { 0x285, 0x285 },
};

// Animations by style (see above).
extern const int kTurnAnims[3][10] = {
    { 0x85, 0x84, 0x87, 0x86, 0x72, 0x73, 0x6F, 0x6E, 0x585, 0x585 },
    { 0x18D, 0x18C, 0x18F, 0x18E, 0x17A, 0x17B, 0x177, 0x176, 0x585, 0x585 },
    { 0x29A, 0x299, 0x29C, 0x29B, 0x287, 0x288, 0x284, 0x283, 0x27E, 0x27F },
};

// Animations by style (see above).
extern const int kPrewindAnims[3][10][5] = {
    {
        { 0x85, 0x85, 0x85, 0x8C, 0x89 },
        { 0x71, 0x71, 0x71, 0x8C, 0x89 },
        { 0x58, 0x58, 0x58, 0xA4, 0xA8 },
        { 0x55, 0x55, 0x55, 0xA4, 0xA8 },
        { 0x53, 0x53, 0x53, 0xA1, 0xA6 },
        { 0x54, 0x54, 0x54, 0xA3, 0xA7 },
        { 0x59, 0x59, 0x59, 0xA3, 0xA7 },
        { 0x56, 0x56, 0x56, 0xA3, 0xA7 },
        { 0x52, 0x52, 0x52, 0xA2, 0xA5 },
        { 0x57, 0x57, 0x57, 0xA4, 0xA8 },
    },
    {
        { 0x18D, 0x18D, 0x18D, 0x194, 0x191 },
        { 0x179, 0x179, 0x179, 0x194, 0x191 },
        { 0x160, 0x160, 0x160, 0x1AC, 0x1B0 },
        { 0x15D, 0x15D, 0x15D, 0x1AC, 0x1B0 },
        { 0x15B, 0x15B, 0x15B, 0x1A9, 0x1AE },
        { 0x15C, 0x15C, 0x15C, 0x1AB, 0x1AF },
        { 0x161, 0x161, 0x161, 0x1AB, 0x1AF },
        { 0x15E, 0x15E, 0x15E, 0x1AB, 0x1AF },
        { 0x15A, 0x15A, 0x15A, 0x1AA, 0x1AD },
        { 0x15F, 0x15F, 0x15F, 0x1AC, 0x1B0 },
    },
    {
        { 0x29A, 0x29A, 0x29A, 0x2A1, 0x29E },
        { 0x286, 0x286, 0x286, 0x2A1, 0x29E },
        { 0x268, 0x268, 0x268, 0x2B9, 0x2BD },
        { 0x265, 0x265, 0x265, 0x2B9, 0x2BD },
        { 0x263, 0x263, 0x263, 0x2B6, 0x2BB },
        { 0x264, 0x264, 0x264, 0x2B8, 0x2BC },
        { 0x269, 0x269, 0x269, 0x2B8, 0x2BC },
        { 0x266, 0x266, 0x266, 0x2B8, 0x2BC },
        { 0x262, 0x262, 0x262, 0x2B7, 0x2BA },
        { 0x267, 0x267, 0x267, 0x2B9, 0x2BD },
    },
};

// Animations by style (see above).
extern const int kRailTurnAnims[3][6][5] = {
    {
        { 0x84, 0x8F, 0x8F, 0x8E, 0x8B },
        { 0x86, 0x96, 0x96, 0x95, 0x93 },
        { 0x85, 0x8F, 0x8F, 0x8D, 0x8A },
        { 0x87, 0x96, 0x96, 0x94, 0x92 },
        { 0x85, 0x8F, 0x8F, 0x91, 0x90 },
        { 0x87, 0x96, 0x96, 0x98, 0x97 },
    },
    {
        { 0x18C, 0x197, 0x197, 0x196, 0x193 },
        { 0x18E, 0x19E, 0x19E, 0x19D, 0x19B },
        { 0x18D, 0x197, 0x197, 0x195, 0x192 },
        { 0x18F, 0x19E, 0x19E, 0x19C, 0x19A },
        { 0x18D, 0x197, 0x197, 0x199, 0x198 },
        { 0x18F, 0x19E, 0x19E, 0x1A0, 0x19F },
    },
    {
        { 0x299, 0x2A4, 0x2A4, 0x2A3, 0x2A0 },
        { 0x29B, 0x2AB, 0x2AB, 0x2AA, 0x2A8 },
        { 0x29A, 0x2A4, 0x2A4, 0x2A2, 0x29F },
        { 0x29C, 0x2AB, 0x2AB, 0x2A9, 0x2A7 },
        { 0x29A, 0x2A4, 0x29D, 0x2A6, 0x2A5 },
        { 0x29C, 0x2AB, 0x29D, 0x2AD, 0x2AC },
    },
};

INCLUDE_ASM("ai/boarderanim", func_00161400__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161400(cBoarderSequence* sequence)
{
    int id = sequence->Id;
    Layers[0].func_00203BD8(sequence);
    switch (id) {
    case 0x226:
        id = play(kAID_A_FLIPCYCLEBWD, 0, 5);
        break;
    case 0x228:
        id = play(kAID_A_MISTYCYCLEBS, 0, 5);
        break;
    case 0x229:
        id = play(kAID_A_MISTYCYCLEFS, 0, 5);
        break;
    case 0x22A:
        id = play(kAID_A_RODEOCYCLEBS, 0, 5);
        break;
    case 0x22B:
        id = play(kAID_A_RODEOCYCLEFS, 0, 5);
        break;
    case 0x22C:
        id = play(kAID_A_SPINCYCLEBS, 0, 5);
        break;
    case 0x22D:
        id = play(kAID_A_SPINCYCLEFS, 0, 5);
        break;
    case 0x271:
        id = play(kAID_A_SPINCYCLEBS, 0, 5);
        break;
    case 0x270:
        id = play(kAID_A_SPINCYCLEFS, 0, 5);
        break;
    case 0x273:
        id = play(kAID_A_FLIPCYCLEBWD, 0, 5);
        break;
    case 0x275:
        id = play(kAID_A_SPINCYCLEBS, 0, 5);
        break;
    case 0x274:
        id = play(kAID_A_SPINCYCLEFS, 0, 5);
        break;
    case 0x227:
    case 0x272:
    case 0x276:
        id = play(kAID_A_FLIPCYCLEFWD, 0, 5);
        break;
    case 0x277:
        id = play(kAID_A_FLIPCYCLEFWD, 0, 5);
        break;
    }
    return id;
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00161528__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161528(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return play(kAID_J_AIRT2S, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_00161568__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161568(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return play(kAID_CC_CRUNCHCYCLE, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001615A8__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_001615A8(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return play(kAID_F_FALLINGCYCLE, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", func_001615E8__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_001615E8(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    if (Rider->BoardKind == kBoard_Alpine) {
        return play(kAID_R_FAKIECRUISE, 0, 5);
    }
    return play(kAID_RL_BASECYCLEFAST, 0, 5);
}
#endif

INCLUDE_ASM("ai/boarderanim", onExpireNOP__14cAIUnknown46C0P16cBoarderSequencei);
#ifdef SKIP_ASM
// Ends a sequence; the result is the id that follows, 0x300 if it's the same one.
int cAIUnknown46C0::onExpireNOP(cBoarderSequence* sequence, int id)
{
    int next = 0x300;
    if (id != sequence->Id) {
        next = id;
    }
    Layers[gRiderSequenceInfo[id].Layer].func_00203BD8(sequence);
    return next;
}
#endif

INCLUDE_ASM("ai/boarderanim", _GLOBAL_$I$mapAIDToGAD__FiP8cBoarder);

INCLUDE_RODATA("ai/boarderanim", D_00379768);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
#include "ai/boarderanim_data.inc"
