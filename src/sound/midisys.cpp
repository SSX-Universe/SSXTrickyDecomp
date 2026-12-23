#include "common.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "snd.h"
#include "stdio.h"
#include "string.h"
#include "sound/fileparser.h"
#include "snd2.h"
#include "sound/controller.h"
#include "sound/midisys.h"
#include "sound/sndplayopts.h"


INCLUDE_ASM("sound/midisys", __10FileParserPCci);
#ifdef SKIP_ASM
FileParser::FileParser(const char* Filename, int MemType)
{
    mStart = 0;
    mCursor = 0;
    mSize = FILE_size(Filename);
    if (mSize) {
        mStart = new (Filename, MemType) char[mSize + 1];
        FILE_loadat(Filename, mStart, mSize + 1);
        mCursor = mStart;
        mStart[mSize] = 0;
    }
}
#endif

INCLUDE_ASM("sound/midisys", _$_10FileParser);
#ifdef SKIP_ASM
FileParser::~FileParser()
{
    delete mStart;
}
#endif

INCLUDE_ASM("sound/midisys", GetChar__10FileParser);
#ifdef SKIP_ASM
char FileParser::GetChar()
{
    return *mCursor++;
}
#endif

INCLUDE_ASM("sound/midisys", SkipSpace__10FileParser);
#ifdef SKIP_ASM
// Skips spaces, line ends and comments; true at the end of the file or at a "[" (a section).
bool FileParser::SkipSpace()
{
    while (*mCursor) {
        if (SkipComment() == true) {
            return true;
        }
        char c = *mCursor;
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            bool section = false;
            if (c == '[') {
                section = true;
            }
            return section;
        }
        GetChar();
    }
    return true;
}
#endif

INCLUDE_ASM("sound/midisys", SkipComment__10FileParser);
#ifdef SKIP_ASM
// Skips a "#" or ";" comment to the end of its line; true at the end of the file.
bool FileParser::SkipComment()
{
    char c = *mCursor;
    if (c != 0) {
        if (c == '#' || c == ';') {
            if (FindEOL()) {
                return true;
            }
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("sound/midisys", SkipSectionNames__10FileParser);
#ifdef SKIP_ASM
bool FileParser::SkipSectionNames()
{
    SkipSpace();
    while (*mCursor == '[') {
        FindNextSection();
        SkipSpace();
    }
    return IsEOF();
}
#endif

INCLUDE_ASM("sound/midisys", FindEOL__10FileParser);
#ifdef SKIP_ASM
// Moves to the end of the line; true if the file ended first.
int FileParser::FindEOL()
{
    while (*mCursor) {
        char c = *mCursor;
        if (c == '\r' || c == '\n') {
            return 0;
        }
        GetChar();
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/midisys", FindNextSection__10FileParser);
#ifdef SKIP_ASM
// Moves past the next "[name]" and returns the name (in mKey), or 0.
char* FileParser::FindNextSection()
{
    while (*mCursor) {
        SkipComment();
        if (GetChar() == '[') {
            int i = 0;
            while (*mCursor != ']') {
                mKey[i++] = GetChar();
            }
            if (!ExpectToken("]")) {
                mKey[i] = 0;
                return mKey;
            }
            break;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/midisys", FindSection__10FileParserPCc);
#ifdef SKIP_ASM
bool FileParser::FindSection(const char* Section)
{
    char* section;
    while (*mCursor && (section = FindNextSection()) != 0) {
        if (stricmp_(section, Section) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/midisys", FindPartialSection__10FileParserPCc);
#ifdef SKIP_ASM
bool FileParser::FindPartialSection(const char* name)
{
    char* section;
    while (*mCursor && (section = FindNextSection()) != 0) {
        if (func_002FD7F0(name, section) == name || func_002FD7F0(section, name) == section) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/midisys", GetString__10FileParser);
#ifdef SKIP_ASM
char* FileParser::GetString()
{
    int i = 0;
    SkipSpace();
    ExpectToken("\"");
    while (*mCursor != '"') {
        mKey[i++] = GetChar();
    }
    ExpectToken("\"");
    mKey[i] = 0;
    return mKey;
}
#endif

INCLUDE_ASM("sound/midisys", GetName__10FileParser);
#ifdef SKIP_ASM
// Reads the next word (up to a space, tab or line end) into mKey.
char* FileParser::GetName()
{
    int i = 0;
    SkipSpace();
    char c = *mCursor;
    if (c != 0 && c != ' ' && c != '\t' && c != '\n' && c != '\r') {
        do {
            mKey[i++] = GetChar();
            c = *mCursor;
        } while (c != 0 && c != ' ' && c != '\t' && c != '\n' && c != '\r');
    }
    mKey[i] = 0;
    return mKey;
}
#endif

INCLUDE_ASM("sound/midisys", GetFloat__10FileParser);
#ifdef SKIP_ASM
float FileParser::GetFloat()
{
    float value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%f", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/midisys", GetInt__10FileParser);
#ifdef SKIP_ASM
int FileParser::GetInt()
{
    int value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%d", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/midisys", ExpectToken__10FileParserPCc);
#ifdef SKIP_ASM
int FileParser::ExpectToken(const char* Token)
{
    int i;
    SkipSpace();
    for (i = 0; *mCursor && Token[i]; i++) {
        if (GetChar() != Token[i]) {
            return 1;
        }
    }
    return Token[i];
}
#endif

INCLUDE_ASM("sound/midisys", IsEOF__10FileParser);
#ifdef SKIP_ASM
// At the end of the file, or (after any space) of the section.
bool FileParser::IsEOF()
{
    if (mCursor - mStart >= mSize) {
        return true;
    }
    SkipSpace();
    char c = *mCursor;
    return c == 0 || c == '[';
}
#endif

INCLUDE_ASM("sound/midisys", AssignString__10FileParserPCcPc);
#ifdef SKIP_ASM
bool FileParser::AssignString(const char* ID, char* Dest)
{
    if (stricmp_(mKey, ID) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    char* value = GetString();
    if (value) {
        libc__strcpy_newlib_(Dest, value);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/midisys", AssignFloat__10FileParserPCcPf);
#ifdef SKIP_ASM
bool FileParser::AssignFloat(const char* key, float* out)
{
    if (stricmp_(mKey, key) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    *out = GetFloat();
    return true;
}
#endif

INCLUDE_ASM("sound/midisys", AssignInt__10FileParserPCcPi);
#ifdef SKIP_ASM
bool FileParser::AssignInt(const char* ID, int* Dest)
{
    if (stricmp_(mKey, ID) != 0) {
        return false;
    }
    if (ExpectToken("=") == 0) {
        *Dest = GetInt();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/midisys", func_00222040__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL.
void func_00222040(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = offset > 0 && offset < D_00345E48.Size;
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("sound/midisys", D_0039FD58);

INCLUDE_ASM("sound/midisys", __8cMidiSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMidiSys::cMidiSys(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cBankSys(MaxBanks, audioMode)
{
    SNDmidiinit();
    mMidiBank = new ("MIDIBANKS", 0) tMidiBank[4];
    D_00343124 = this;
}
#endif

INCLUDE_ASM("sound/midisys", _$_8cMidiSys);
#ifdef SKIP_ASM
cMidiSys::~cMidiSys()
{
    if (mMidiBank) {
        delete[] mMidiBank;
    }
    D_00343124 = 0;
    SNDmidirestore();
}
#endif

INCLUDE_ASM("sound/midisys", MIDI_Open__8cMidiSysiPc);
#ifdef SKIP_ASM
void cMidiSys::MIDI_Open(int bank, char* data)
{
    OPTS_Open();
    mMidiBank[mInst].mBank = bank;
    mMidiBank[mInst].mData = data;
}
#endif

INCLUDE_ASM("sound/midisys", MIDI_Play__8cMidiSys);
#ifdef SKIP_ASM
// Plays the level's MIDI file, tracks it, and queues its echoes.
int cMidiSys::MIDI_Play()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
    }
    int inst = mInst;
    int handle = -1;
    int bank = BANK_Handle(mMidiBank[inst].mBank);
    if (OPTS_GetRadius() == 0.0f && bank >= 0) {
        char* data = static_cast<char*>(mMidiBank[inst].mData);
        SNDSYS_entercritical();
        handle = SNDMIDI_play(OPTS_Current(), data, bank, -1);
        SNDSYS_leavecritical();
    }
    cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_MIDI);
    if (monitor) {
        monitor->SetMIDI(static_cast<char*>(mMidiBank[inst].mData), bank);
    }
    cDelayOpts* delay = OPTS_GetDelay();
    if (delay->mCount > 0) {
        int delayTime = 0;
        int vol = baseVol * delay->mLevel / 100;
        while (delay->mCount > 0) {
            delay->mCount--;
            delayTime += delay->mTime;
            vol = vol * delay->mFeedback / 100;
            if (vol > 0x7F) {
                vol = 0x7F;
            }
            if (vol < 0) {
                vol = 0;
            }
            if (vol == 0) {
                break;
            }
            MONITOR_Create(delayTime, static_cast<tMonitorCallback>(&cMidiSys::func_00222798), OPTS_GetVolControl(),
                           mMidiBank[inst].mBank, reinterpret_cast<int>(mMidiBank[inst].mData), vol, 0);
        }
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/midisys", func_00222798__8cMidiSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMidiSys::func_00222798(cMonitorInstance* instance)
{
    D_00343124->MIDI_Open(instance->mData1, reinterpret_cast<char*>(instance->mData2));
    D_00343124->OPTS_VolControl(static_cast<float*>(instance->mPtr));
    D_00343124->OPTS_Vol(instance->mData3);
    D_00343124->MIDI_Play();
    return 1;
}
#endif

INCLUDE_ASM("sound/midisys", func_00222888__Fv);
#ifdef SKIP_ASM
// The static initialiser of three t3Vector globals, with the values of crowdsys's func_00221428.
extern t3Vector D_003D2A68;
extern t3Vector D_003D2A78;
extern t3Vector D_003D2A88;

void func_00222888()
{
    D_003D2A88.Vector.X = 1.0f;
    D_003D2A88.Vector.Y = 0.0758f;
    D_003D2A88.Vector.Z = 0.002f;
    D_003D2A78.Vector.X = 1.0f;
    D_003D2A78.Vector.Y = 0.4746f;
    D_003D2A78.Vector.Z = 0.0f;
    D_003D2A68.Vector.X = 1.0f;
    D_003D2A68.Vector.Y = 0.9645f;
    D_003D2A68.Vector.Z = 0.0f;
}
#endif

INCLUDE_RODATA("sound/midisys", D_0039FD80);

INCLUDE_RODATA("sound/midisys", _vt$8cMidiSys);

INCLUDE_ASM("sound/midisys", __tf8cMidiSys);

INCLUDE_ASM("sound/midisys", func_00222958__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00222958(void* block)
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
