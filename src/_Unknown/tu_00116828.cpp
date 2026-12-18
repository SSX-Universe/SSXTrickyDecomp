#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_00116828", __8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", _$_8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_00116A18);

INCLUDE_ASM("_Unknown/tu_00116828", func_00116A68__8cBoarderiP15tAIUnknownEntry);
#ifdef SKIP_ASM
// 59.5%, see doc/problematic_functions.md
void cBoarder::func_00116A68(int count, tAIUnknownEntry* entry)
{
    Unknown1B8 = entry->Unknown40;
    Unknown460 = count;
    Unknown420 = entry->Unknown44;
    Unknown464 = entry;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00116A88__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00116A88(int flag)
{
    if (flag) {
        Unknown79C.func_00123060(0x50910, 0x1388);
    } else {
        Unknown79C.func_00123060(0x927C0, 0x4E20);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00116AB8__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_001170D0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00117170);

INCLUDE_ASM("_Unknown/tu_00116828", func_00117180__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_00117190__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_00117198__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_00117D20);

INCLUDE_ASM("_Unknown/tu_00116828", func_00117EC0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00118068__8cBoarderii);
#ifdef SKIP_ASM
// 88.6%, see doc/problematic_functions.md
void cBoarder::func_00118068(int first, int second)
{
    Unknown3A4 = -1;
    Unknown46C0.Unknown10E0 = first;
    Unknown3C4 = -1;
    Unknown46C0.Unknown10E4 = second;
    Unknown344 = 0;
    Unknown340 = 0;
    Unknown348 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00118090);

INCLUDE_ASM("_Unknown/tu_00116828", func_00118298);

INCLUDE_ASM("_Unknown/tu_00116828", func_00118610);

INCLUDE_ASM("_Unknown/tu_00116828", func_00118830);

INCLUDE_ASM("_Unknown/tu_00116828", func_00118C08);

INCLUDE_ASM("_Unknown/tu_00116828", func_00118F10);

INCLUDE_ASM("_Unknown/tu_00116828", func_00119218);

INCLUDE_ASM("_Unknown/tu_00116828", func_00119220);

INCLUDE_ASM("_Unknown/tu_00116828", func_00119BE0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00119C90);

INCLUDE_ASM("_Unknown/tu_00116828", func_00119D30);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A020);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A098);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A348__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A798__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A798()
{
    func_00136E70(Unknown46C0.Unknown1420);
}
#endif

void func_0011A7A0()
{
}

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A7A8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A7A8()
{
    func_00136EA0(Unknown46C0.Unknown1420);
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A7B0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A7B0()
{
    if (Unknown428 == 8) {
        func_0011F608(9);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A7D0__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011A7D0(int flag)
{
    D_00337C58->Unknown730->Unknown38->func_001A7848(0, -1);
    if (flag) {
        func_0011F608(8);
    } else {
        func_0011F608(0x11);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011A840__8cBoarderi);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011AFA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011AFA8()
{
    Unknown46C0.func_0015EE30();
    func_0011F608(1);
    func_0011F610(4);
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011AFE8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011AFE8()
{
    func_0011F608(0x15);
    func_0011A840(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011B018__8cBoarderf);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011B1F8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011B348);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C648__18cAIUnknown5AE0Basei);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C648(int state)
{
    if (state != Boarder->Unknown424) {
        func_0011C6B0();
        int previous = Boarder->Unknown424;
        Boarder->Unknown424 = state;
        func_0011C710(previous);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C6B0__18cAIUnknown5AE0Base);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C710__18cAIUnknown5AE0Basei);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C770);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C7D8__18cAIUnknown5AE0Basei);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C7D8(int state)
{
    if (state != Boarder->Unknown428) {
        func_0011C840();
        int previous = Boarder->Unknown428;
        Boarder->Unknown428 = state;
        func_0011C8E8(previous);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C840__18cAIUnknown5AE0Base);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C8E8__18cAIUnknown5AE0Basei);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011C9A0);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011CA88__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011CA88()
{
    if (Unknown38 != -1) {
        return func_00181470(Unknown38);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011CAC0);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011CAE8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011CFF0__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011CFF0(float value)
{
    const float kStep = 0.008446341f;
    if (value + kStep < Unknown12C) {
        value = Unknown12C - kStep;
    } else if (Unknown12C < value - kStep) {
        value = Unknown12C + kStep;
    }
    Unknown12C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D038);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D368);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D3D8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D438);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D4E8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D7B0);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D830);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D998__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D998()
{
    int result = 0;
    if (Unknown418 >= 0 && Unknown428 == 6) {
        result = Unknown46C0.Unknown1420->Unknown670.func_001065C8() != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011D9E0__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D9E0()
{
    int result = 0;
    if (Unknown418 >= 0) {
        if (Unknown428 == 1 || (Unknown428 == 6 && Unknown46C0.Unknown1420->Unknown670.func_001065F0())) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011DA40);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011DB00);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E608__8cBoarder);
#ifdef SKIP_ASM
// 90.5%, see doc/problematic_functions.md
void cBoarder::func_0011E608()
{
    switch (D_0032DE8C) {
    case 3:
    case 5:
        func_0011B018(Unknown46C0.Unknown1160.func_00155B10());
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E660__8cBoarderf);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E6F8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E8A0__8cBoarderf);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E910__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E910(float value)
{
    Unknown134 = value < Unknown134 ? Unknown134 : value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E930__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E930(float value)
{
    Unknown138 = value < Unknown138 ? Unknown138 : value;
    Unknown13C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E958__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E958(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        func_0011B018(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E988__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011E988()
{
    Unknown46C0.Unknown1160.func_00156DE0(D_0032DE8C == 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E9A0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011E9A0()
{
    Unknown46C0.Unknown1160.func_00155D98();
    func_0011B018(1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011E9D8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EA00);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EA20__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_0011EA20()
{
    return Unknown380;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EA28);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EA70);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EAF8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EBF8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011ECF8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EF00);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011EFD8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F050);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F118);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F2A0);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F350);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F3B8__8cBoarderfi);
#ifdef SKIP_ASM
void cBoarder::func_0011F3B8(float value, int flag)
{
    if (flag) {
        Unknown2C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown34 = value;
        Unknown30 = -1;
    } else {
        Unknown2C = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F3F8__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F3F8(int flag)
{
    if (flag) {
        Unknown2C = -1;
        Unknown30 = D_00337C58->Unknown730->Unknown1C->Tick;
    } else {
        Unknown30 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F430__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011F430()
{
    return Unknown46C0.Unknown1160.Unknown88 >= 6;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F440__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F440(int value)
{
    if (Unknown5AE4 != value) {
        Unknown5AE4 = value;
        if (!value) {
            Unknown5AF0 = 5;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F468__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011F468()
{
    if (Unknown5AF0 > 0) {
        return Unknown5AF0--;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F488__8cBoarder);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
bool cBoarder::func_0011F488()
{
    if (Unknown1EC > 0) {
        return true;
    }
    if (Unknown1E8 != 4) {
        return false;
    }
    return Unknown46C0.func_0015FE70(0) >= 0.5f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F4E8);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F608__8cBoarderi);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F610__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F610(int arg)
{
    Unknown46C0.Unknown1420->func_0011C648(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F618);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F620);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F628);

INCLUDE_ASM("_Unknown/tu_00116828", func_0011F770);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120998);

INCLUDE_ASM("_Unknown/tu_00116828", func_001209F0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120AD0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120B28);

INCLUDE_ASM("_Unknown/tu_00116828", __tf20cGetupFromSitControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120C60);

INCLUDE_ASM("_Unknown/tu_00116828", __tf18cSitAndWaitControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120D98);

INCLUDE_ASM("_Unknown/tu_00116828", __tf12cSpinControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120ED8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00120FB8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121018);

INCLUDE_ASM("_Unknown/tu_00116828", func_001210F8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121158);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121238);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121298);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121378);

INCLUDE_ASM("_Unknown/tu_00116828", func_001213D8);

INCLUDE_ASM("_Unknown/tu_00116828", func_001214B8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121510);

INCLUDE_ASM("_Unknown/tu_00116828", __tf12cJumpControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121648);

INCLUDE_ASM("_Unknown/tu_00116828", __tf18cGateLaunchControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121780);

INCLUDE_ASM("_Unknown/tu_00116828", __tf22cGateAnticipateControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_001218C0);

INCLUDE_ASM("_Unknown/tu_00116828", func_001219A0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121A00);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121AE0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121B38);

INCLUDE_ASM("_Unknown/tu_00116828", __tf17cResetWaitControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121C78);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121D58);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121DB8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121E98);

INCLUDE_ASM("_Unknown/tu_00116828", func_00121EF0);

INCLUDE_ASM("_Unknown/tu_00116828", __tf19cChangeFakieControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122028);

INCLUDE_ASM("_Unknown/tu_00116828", __tf14cCruiseControl);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122168);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122248);

INCLUDE_ASM("_Unknown/tu_00116828", func_001222A8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122388);

INCLUDE_ASM("_Unknown/tu_00116828", func_001223E0);

INCLUDE_ASM("_Unknown/tu_00116828", __tf21cWipeOutRecoverMotion);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122520);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122600);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122660);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122740);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122798);

INCLUDE_ASM("_Unknown/tu_00116828", __tf16cRailSlideMotion);

INCLUDE_ASM("_Unknown/tu_00116828", func_001228D8);

INCLUDE_ASM("_Unknown/tu_00116828", func_001229B8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122A18);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122AF8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122B58);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122C38);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122CE0);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D00);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D38__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D38()
{
    return Unknown5AEC;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D40__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D40(int value)
{
    Unknown5AEC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D48()
{
    return Unknown5AE8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D50__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D50(int value)
{
    Unknown5AE8 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D58__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D58()
{
    return Unknown5AE4;
}
#endif

void func_00122D60()
{
}

void func_00122D68()
{
}

void func_00122D70()
{
}

void func_00122D78()
{
}

void func_00122D80()
{
}

void func_00122D88()
{
}

void func_00122D90()
{
}

INCLUDE_ASM("_Unknown/tu_00116828", func_00122D98);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E10__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E10()
{
    return Unknown38;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E18__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122E18(int value)
{
    Unknown38 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E20);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E30__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E30()
{
    return Unknown428;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E38__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E38()
{
    return Unknown424;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E40__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E40()
{
    return Unknown420;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E48()
{
    return Unknown41C;
}
#endif

void func_00122E50()
{
}

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E58__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122E58()
{
    Unknown42C = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E68__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122E68()
{
    Unknown42C = Unknown16C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E78__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_00122E78()
{
    return Unknown42C != Unknown16C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E90__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E90()
{
    return Unknown418;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122E98__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_00122E98()
{
    return Unknown418 >= 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122EA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122EA8()
{
    Unknown418 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", __tf8cBoarder);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122F10);

INCLUDE_ASM("_Unknown/tu_00116828", func_00122FC8__Fv);
#ifdef SKIP_ASM
int func_00122FC8()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00116828", func_00122FD0__Fv);
#ifdef SKIP_ASM
int func_00122FD0()
{
    return 0;
}
#endif

void func_00122FD8()
{
}

void func_00122FE0()
{
}

void func_00122FE8()
{
}

void func_00122FF0()
{
}

INCLUDE_ASM("_Unknown/tu_00116828", func_00122FF8);

INCLUDE_ASM("_Unknown/tu_00116828", __tf13cBoarderCache);

INCLUDE_ASM("_Unknown/tu_00116828", func_00123060__13cAIUnknown79Cii);

INCLUDE_ASM("_Unknown/tu_00116828", func_00123098);

INCLUDE_ASM("_Unknown/tu_00116828", func_001230A0);

INCLUDE_ASM("_Unknown/tu_00116828", func_001230C0);

INCLUDE_ASM("_Unknown/tu_00116828", func_001230E0);

INCLUDE_ASM("_Unknown/tu_00116828", func_001230F0);

INCLUDE_ASM("_Unknown/tu_00116828", func_001231C0);

INCLUDE_ASM("_Unknown/tu_00116828", func_001231D8);

INCLUDE_ASM("_Unknown/tu_00116828", func_00123208);

INCLUDE_ASM("_Unknown/tu_00116828", func_00123238);

INCLUDE_ASM("_Unknown/tu_00116828", __tf13cBoarderState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf15cAirMotionState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf18cGroundMotionState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf21cRailSlideMotionState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf19cWipeoutMotionState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf26cWipeOutRecoverMotionState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf17cBumpControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf19cCruiseControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf23cFinishLineControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf22cResetWaitControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf23cLessonWaitControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf27cGateAnticipateControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf23cLandNormalControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf23cNaturalAirControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf20cPrewindControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf22cRailSlideControlState);

INCLUDE_ASM("_Unknown/tu_00116828", __tf17cSpinControlState);

INCLUDE_ASM("_Unknown/tu_00116828", func_00123A48);
