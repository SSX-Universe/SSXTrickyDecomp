#include "common.h"
#include "sound/bxaudio.h"
#include "bx/bxutil.h"

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020DA50);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020DAD0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020DB18);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020DDB0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020DF08);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020E430);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020E730);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020EA38);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020EAF0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020ED20);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020EE58);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F160);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F430);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F500__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0020F500()
{
    func_00225448(1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F510);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F530);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F578);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F630);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F8C0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F908);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F998__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0020F998(int value)
{
    if (Unknown6E34 != value) {
        Unknown6E34 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020F9B0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020FA80);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020FB68);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020FC60);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0020FCE0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00210048);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002106C0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00210A38__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00210AD0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00210B50__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00210C38);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211098);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002116D8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211960);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211B18);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211B58);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211DB0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211F20);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211F38);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211F50);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211F68);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211F90);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00211FB8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212018);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212210);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212270__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00212270(int value)
{
    func_00212278(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212278__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00212278(int value)
{
    Unknown3844 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", SetMode__8cBXAudio14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cBXAudio::SetMode(eSOUNDDEF_MODE mode)
{
    eSOUNDMANAGER_SETMODE result = cSoundSys::SetMode(mode);
    if (result == keSOUNDMANAGER_SETMODE_SUCCESS) {
        Unknown3838 = mode;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002122C8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002122E0);

void func_002122F8()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212300__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212300()
{
    if (Unknown3714 >= 4) {
        SFX_Play2D(0, 0x32);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212348__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212348()
{
    SFX_Play2D(0, 0x30);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212378__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212378()
{
    BANKMONITOR_StopHandle(Unknown6E4C, 0.0f, MONITOR_BANK);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212388__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212388()
{
    SFX_Play2D(0, 0x31);
}
#endif

void func_002123B8()
{
}

void func_002123C0()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002123C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002123C8()
{
    SFX_Play2D(0, 0x12);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002123F8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002123F8()
{
    SFX_Play2D(0, 0x32);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212428);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212680__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002128D8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212960__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002129F8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00212E98);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002138F0__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00213B38__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00213D60__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00213F88__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002141D0__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214428);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214650);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214878__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214878()
{
    BANK_AllocMem(13, 0x28000, 0, 16);
    BANK_AsyncLoad(13, "|data\\audio\\loadingscreen.bnk", 16);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002148C8__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_002148C8()
{
    if (cBankManager::mBank[13].mBankStatus == LOADING) {
        return 0;
    }
    if (cBankManager::mBank[13].mBankStatus == EMPTY) {
        BANK_DeallocMem(13);
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214910__8cBXAudioi);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214D10__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00214D10(int flag)
{
    if (Unknown744C > 0) {
        if (flag) {
            BANKMONITOR_StopHandle(Unknown744C, 8.0f, MONITOR_BANK);
        } else {
            BANKMONITOR_StopHandle(Unknown744C, 3.0f, MONITOR_BANK);
        }
        Unknown744C = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214D78__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214D78()
{
    if (cBankManager::mBank[13].mBankStatus != EMPTY) {
        ASYNCSYS_Cancel(13);
        BANK_UnLoad(13);
        BANK_DeallocMem(13);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214DD0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214DD0()
{
    SFX_Play2D(13, 16);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214E00__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214E00()
{
    func_0020F998(4);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214E08__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214E08()
{
    if (Unknown7448) {
        STREAM_Purge(2);
        func_00229F18(2, 1000, 16, 0);
        Unknown7448 = 0;
    }
    func_0020F998(5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00214E60);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002151C8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215220);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215288__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215370);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002153F8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215458__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00215458()
{
    SFX_Play2D(0, 0x7E);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215488__8cBXAudio);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002154E0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215658);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215998);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215C28);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00215F18);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002162F0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002165C8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002168F8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00216930__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00216930()
{
    SFX_Play2D(0, 0x4E);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00216960);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00216C50);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00216D58);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002174F8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00217D50);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002181E8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218318);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218328);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218700);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218AD0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218B20);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218B68);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218B78);

void func_00218E20()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218E28);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00218EB0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002190F0);

void func_002191B8()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002191C0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00219258);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002192A8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00219760);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_002197D8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00219A48);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00219D70);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_00219FC0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A210);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A468__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021A468()
{
    for (int i = 199; i >= 0; i--) {
        Unknown6AE0[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A498);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A548);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A640);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A6A8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A6F0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A710);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A740);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A788);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021A7C8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021AE90);

void func_0021B438()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021B440);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021B508);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021B628);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021B718);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021B828);

void func_0021BC60()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021BC68__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021BC68()
{
    if (Unknown3834 == 0) {
        Unknown3834 = 5;
    } else {
        Unknown3834--;
    }
    func_0021BCA8(Unknown3834);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021BC88__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021BC88()
{
    Unknown3834++;
    if (Unknown3834 == 6) {
        Unknown3834 = 0;
    }
    func_0021BCA8(Unknown3834);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021BCA8__8cBXAudioi);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021BFD0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C010);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C078);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C0A0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C348);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C370);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C4D0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C4D0()
{
    if (Unknown6E50 > 0) {
        func_00225318(Unknown6E50 * 2);
        Unknown6E50 = 0;
        Unknown3704 = 0;
        Unknown6E54 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C510);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C5F0__8cBXAudioiii);
#ifdef SKIP_ASM
int cBXAudio::func_0021C5F0(int a, int b, int c)
{
    return a * c / b;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C610);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C6C0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C6D0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C808);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C868__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C868()
{
    Unknown7450 = SFX_Play2D(0, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C8A8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C8A8()
{
    Unknown7450 = SFX_Play2D(0, 2);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C8E8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C8E8()
{
    Unknown7450 = SFX_Play2D(0, 0x32);
}
#endif

void func_0021C928()
{
}

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C930__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C930()
{
    SFX_Play2D(0, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C960__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C960()
{
    func_00212680();
    if (Unknown3714 == 0) {
        Unknown7454 = 1;
        func_00212960();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021C9A8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021CA20);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021CE78);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021CF38);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021CFA0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D020__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021D020()
{
    STREAM_Purge(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D028__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021D028()
{
    int result = 0;
    if (func_00229F60(2) == 0) {
        result = STREAM_Playing(2) == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D078__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021D078()
{
    func_00229D40(2);
    MUSIC_FadeVolume(0x7F, 0.5f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D0B0__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021D0B0(int value)
{
    Unknown7428 = value;
    Unknown7420 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D0C0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D5C8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D610);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D680);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021D9B0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021DCE0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021DDC0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021DFE8);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E248);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E498);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E4C0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E4F0);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E520__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021E520()
{
    func_00215488();
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E528);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E598);

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E640__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E640()
{
    return Unknown6E50;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E648__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021E648(int value)
{
    Unknown6E54 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E650__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021E650(int value)
{
    Unknown6E50 = value;
    Unknown3704 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E660__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021E660()
{
    Unknown6E00 = 0;
    Unknown6E04 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E670__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021E670(int value)
{
    Unknown6E40 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E678__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E678()
{
    return Unknown6E34;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E680__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E680()
{
    return Unknown3838;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E688__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E688()
{
    return Unknown3844;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E690__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E690()
{
    return func_0021E688();
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E6B0__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::func_0021E6B0()
{
    return Unknown383C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", func_0021E6B8__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E6B8()
{
    return Unknown3834;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020DA50", SndRand__8cBXAudio);
#ifdef SKIP_ASM
unsigned int cBXAudio::SndRand()
{
    return BXrand();
}
#endif
