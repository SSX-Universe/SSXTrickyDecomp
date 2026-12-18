#include "common.h"
#include "realmem.h"
#include "snd.h"
#include "stdio.h"
#include "string.h"
#include "sound/fileparser.h"
#include "sound/midisys.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/midisys", FindNextSection__10FileParser);
#ifdef SKIP_ASM
// Moves past the next "[name]" and returns the name (in mKey), or 0.
// 83.7%, see doc/problematic_functions.md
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
// 71.6%, see doc/problematic_functions.md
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
// 58%, see doc/problematic_functions.md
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
    func_002FCAA0(mKey, "%f", &value);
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
    func_002FCAA0(mKey, "%d", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/midisys", ExpectToken__10FileParserPCc);
#ifdef SKIP_ASM
// 76.8%, see doc/problematic_functions.md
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

INCLUDE_ASM("sound/midisys", __8cMidiSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMidiSys::cMidiSys(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cBankSys(MaxBanks, audioMode)
{
    func_002D4228();
    Unknown0A48 = new ("MIDIBANKS", 0) char[0x20];
    D_00343124 = this;
}
#endif

INCLUDE_ASM("sound/midisys", _$_8cMidiSys);
#ifdef SKIP_ASM
cMidiSys::~cMidiSys()
{
    if (Unknown0A48) {
        delete[] Unknown0A48;
    }
    D_00343124 = 0;
    func_002D42C8();
}
#endif

INCLUDE_ASM("sound/midisys", MIDI_Open__8cMidiSysiPc);

INCLUDE_ASM("sound/midisys", MIDI_Play__8cMidiSys);

INCLUDE_ASM("sound/midisys", func_00222798__8cMidiSysP16cMonitorInstance);
#ifdef SKIP_ASM
// 90.7%, see doc/problematic_functions.md
int cMidiSys::func_00222798(cMonitorInstance* instance)
{
    D_00343124->MIDI_Open(instance->mData1, reinterpret_cast<char*>(instance->mData2));
    D_00343124->OPTS_VolControl(static_cast<float*>(instance->mPtr));
    D_00343124->OPTS_Vol(instance->mData3);
    D_00343124->MIDI_Play();
    return 1;
}
#endif
