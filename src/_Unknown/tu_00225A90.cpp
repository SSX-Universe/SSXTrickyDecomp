#include "common.h"
#include "math/vector.h"
#include "realmem.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225A90__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225A90()
{
    if (Unknown3714 != 0) {
        func_00225318(0);
        Unknown3714 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225AC8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225AC8()
{
    if (Unknown3714 != 1) {
        func_00225318(1);
        Unknown3714 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225B10__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225B10()
{
    if (Unknown3714 != 2) {
        func_00225318(2);
        Unknown3714 = 2;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225B58__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225B58()
{
    if (Unknown3714 != 3) {
        func_00225318(3);
        Unknown3714 = 3;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225BA0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225BA0()
{
    if (Unknown3714 != 5) {
        func_00225318(5);
        Unknown3714 = 5;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225BE8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225BE8()
{
    if (Unknown3714 != 4) {
        func_00225318(4);
        Unknown3714 = 4;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225C30__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225C30()
{
    func_00225448(4.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225C40__9cMusicSysP8cBoarder);
#ifdef SKIP_ASM
void cMusicSys::func_00225C40(cBoarder* rider)
{
    if (!Unknown3708) {
        MUSIC_StopBeatMonitor(0);
        Unknown370C = rider;
        Unknown3708 = 1;
        MUSIC_StartBeatMonitor(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225CA8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225CA8()
{
    if (Unknown3708) {
        MUSIC_StopBeatMonitor(1);
        Unknown3708 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225CE0__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225CE0()
{
    int count = 0;
    for (int i = 0; i < CurrentSong; i++) {
        count += (PlayedSongMask >> i) & 1;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225D20__9cMusicSysi);
#ifdef SKIP_ASM
// The loop bank file of the played song with this index among the played ones; -1 gives the first song's.
char* cMusicSys::func_00225D20(int index)
{
    int song = 0;
    int played = -1;
    while (played != index && song < mNumSongs) {
        played += (PlayedSongMask >> song) & 1;
        if (played != index) {
            song++;
        }
    }
    return mLoopPaths[song];
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225D80__Fv);
#ifdef SKIP_ASM
// The static initialiser of three t3Vector globals, with the values of crowdsys's func_00221428.
extern t3Vector D_003D2A98;
extern t3Vector D_003D2AA8;
extern t3Vector D_003D2AB8;

void func_00225D80()
{
    D_003D2AB8.Vector.X = 1.0f;
    D_003D2AB8.Vector.Y = 0.0758f;
    D_003D2AB8.Vector.Z = 0.002f;
    D_003D2AA8.Vector.X = 1.0f;
    D_003D2AA8.Vector.Y = 0.4746f;
    D_003D2AA8.Vector.Z = 0.0f;
    D_003D2A98.Vector.X = 1.0f;
    D_003D2A98.Vector.Y = 0.9645f;
    D_003D2A98.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E00__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E00()
{
    return Unknown3714;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E08__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E08()
{
    return Unknown3700;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E10__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_00225E10(int value)
{
    Unknown3704 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E18__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E18()
{
    return Unknown3704;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E20__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225E20()
{
    Unknown3710 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E28__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E28()
{
    return Unknown3710;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E30__9cMusicSys);
#ifdef SKIP_ASM
cBoarder* cMusicSys::func_00225E30()
{
    return Unknown370C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E38__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E38()
{
    return Unknown3708;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E40__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225E40()
{
    mSongInstance->ApplyDelay(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", MUSIC_GetCurrentSongNum__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetCurrentSongNum()
{
    return CurrentSong;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E58__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::func_00225E58()
{
    return mLoopPaths[CurrentSong];
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", MUSIC_SongName__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::MUSIC_SongName()
{
    return SongNames[CurrentSong];
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225E88__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E88()
{
    return Unknown36E4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", MUSIC_GetNumSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetNumSongs()
{
    return mNumSongs;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", MUSIC_GetStreamHandle__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetStreamHandle()
{
    if (mSongInstance) {
        return mSongInstance->GetHandle();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", MUSIC_Current__9cMusicSys);
#ifdef SKIP_ASM
cMusicStream* cMusicSys::MUSIC_Current()
{
    return mSongInstance;
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", __tf9cMusicSys);

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225F20__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00225F20(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00225A90", func_00225F60__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00225F60(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
