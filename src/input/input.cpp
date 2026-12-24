#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "input/input.h"
#include "util/menu.h"
#endif
#include "input/input.h"
#include "math/eamath.h"
#include "filesys.h"
#include "realmem.h"
#include "stdio.h"
#include "string.h"

// The pad button names a config file can use, with their masks.
struct tPadButtonName {
    const char* Name;
    int Mask;
};
// Descriptive name: The controller settings file's button names and their masks (47 entries).
extern tPadButtonName kPadButtonNames[47];

// C string functions (unnamed).
int func_002FD478(const char* a, const char* b, int length);

INCLUDE_ASM("input/input", checkExact__6cInputi);
#ifdef SKIP_ASM
// Whether the buttons held match the entry exactly.
bool cInput::checkExact(int index)
{
    return (Pad->Unknown10 & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", checkAny__6cInputi);
#ifdef SKIP_ASM
// Whether any of the entry's buttons is held.
bool cInput::checkAny(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Unknown10 & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", checkExactPressed__6cInputi);
#ifdef SKIP_ASM
// Like checkExact, for the buttons that went down since last time.
bool cInput::checkExactPressed(int index)
{
    return (Pad->Unknown10 & ~Pad->Unknown0C & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", checkAnyPressed__6cInputi);
#ifdef SKIP_ASM
// Like checkAny, for the buttons that went down since last time.
bool cInput::checkAnyPressed(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Unknown10 & ~Pad->Unknown0C & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", readAxis__6cInputi);
#ifdef SKIP_ASM
// The value of an axis entry: the first of its pad inputs that is not zero, negated, zeroed when it points the
// wrong way for the entry or is inside the dead zone.
float cInput::readAxis(int index)
{
    unsigned int flags = Axes[index].Flags;
    float value = 0.0f;

    if (flags & 0x3F000) {
        value = -((flags & 0x71C7) ? Pad->Unknown14 : Pad->Unknown18);
    }
    if (value == 0.0f && (flags & 0x3F)) {
        value = -((flags & 0x71C7) ? Pad->Unknown1C : Pad->Unknown20);
    }
    if (value == 0.0f && (flags & 0xFC0)) {
        value = -((flags & 0x71C7) ? Pad->Unknown24 : Pad->Unknown28);
    }
    if (((flags & 0x12492) && value < 0.0f) || ((flags & 0x24924) && value > 0.0f)
        || 0.38046828f > EA::Math::fAbs(value)) {
        value = 0.0f;
    } else if (Axes[index].Inverted) {
        value = -value;
    }
    return value;
}
#endif

INCLUDE_ASM("input/input", loadFile__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::loadFile(int index)
{
    char path[0x50];
    sprintf(path, "data/config/btnmap%d.dat", index);
    if (!FILE_exists(path)) {
        return 0;
    }
    char* text = static_cast<char*>(REAL__loadfileadr_(path, 0));
    if (!text) {
        return 0;
    }
    int size = func_002CD9B0(text);
    Text = text;
    Remaining = size;
    parse();
    delete[] text;
    return 1;
}
#endif

INCLUDE_ASM("input/input", parse__19cInputParserUnknown);
#ifdef SKIP_ASM
void cInputParserUnknown::parse()
{
    char first[0x50];
    char second[0x50];
    char format[] = "{%*[ \t]%*[a-zA-Z],%*[ \t](%[0-9a-zA-Z_| \t]),%*[ \t](%[0-9a-zA-Z_| \t])";
    NumA = 0;
    NumB = 0;
    NumC = 0;
    if (findEntry("IS_BOOL")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                func_00179FB0(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
    if (findEntry("IS_BOOLGRAB")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                func_0017A038(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
    if (findEntry("IS_ANALOG")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                addAnalog(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("input/input", findEntry__19cInputParserUnknownPCc);
#ifdef SKIP_ASM
// Skips ahead to the entry called name and past its '{'; whether it was found.
int cInputParserUnknown::findEntry(const char* name)
{
    do {
        if (!skipSpace()) {
            break;
        }
        if (func_002FD478(Text, name, func_002FD260(name)) == 0) {
            if (!nextLine() || !skipSpace()) {
                break;
            }
            if (func_002FD478(Text, "{", 1) == 0) {
                if (!nextLine()) {
                    break;
                }
                return 1;
            }
        }
    } while (nextLine());
    return 0;
}
#endif

INCLUDE_ASM("input/input", parseButtons__19cInputParserUnknownPCc);
#ifdef SKIP_ASM
// Turns a list of button names (separated by blanks, tabs or '|') into the mask of those buttons; stops at the
// first name it doesn't know.
int cInputParserUnknown::parseButtons(const char* names)
{
    int mask = 0;
    while (*names != 0) {
        int i = 0;
        for (; i < 47; i++) {
            int length = func_002FD260(kPadButtonNames[i].Name);
            int available = func_002FD260(names);
            const char* end = names + (length < available ? length : available);
            if (func_002FD478(names, kPadButtonNames[i].Name, length) == 0
                && (*end == 0 || *end == ' ' || *end == '|' || *end == '\t')) {
                mask |= kPadButtonNames[i].Mask;
                names += length;
                break;
            }
        }
        if (i >= 47) {
            return mask;
        }
        while (*names != 0 && (*names == ' ' || *names == '|' || *names == '\t')) {
            names++;
        }
    }
    return mask;
}
#endif

INCLUDE_ASM("input/input", func_00179FB0__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
void cInputParserUnknown::func_00179FB0(const char* first, const char* second)
{
    A[NumA].First = parseButtons(first);
    A[NumA].Second = parseButtons(second);
    NumA++;
}
#endif

INCLUDE_ASM("input/input", func_0017A018__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_0017A018(int index)
{
    return A[index].First;
}
#endif

INCLUDE_ASM("input/input", func_0017A028__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_0017A028(int index)
{
    return A[index].Second;
}
#endif

INCLUDE_ASM("input/input", func_0017A038__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
void cInputParserUnknown::func_0017A038(const char* first, const char* second)
{
    B[NumB].First = parseButtons(first);
    B[NumB].Second = parseButtons(second);
    NumB++;
}
#endif

INCLUDE_ASM("input/input", addAnalog__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
void cInputParserUnknown::addAnalog(const char* first, const char* second)
{
    C[NumC].First = parseButtons(first);
    C[NumC++].Second = parseButtons(second) != 0;
}
#endif

INCLUDE_ASM("input/input", func_0017A108__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_0017A108(int index)
{
    return C[index].First;
}
#endif

INCLUDE_ASM("input/input", func_0017A118__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_0017A118(int index)
{
    return C[index].Second;
}
#endif

INCLUDE_ASM("input/input", func_0017A128__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_0017A128(int index)
{
    return B[index].First;
}
#endif

INCLUDE_ASM("input/input", func_0017A138__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_0017A138(int index)
{
    return B[index].Second;
}
#endif

INCLUDE_ASM("input/input", skipSpace__19cInputParserUnknown);
#ifdef SKIP_ASM
// Skips the white space at the read position; whether any text is left.
int cInputParserUnknown::skipSpace()
{
    if (Remaining <= 0) {
        return 0;
    }
    while (*Text != 0 && *Text <= ' ' && Remaining > 0) {
        Remaining--;
        Text++;
    }
    return Remaining > 0;
}
#endif

INCLUDE_RODATA("input/input", D_00385488);

INCLUDE_RODATA("input/input", D_00385490);

INCLUDE_RODATA("input/input", D_00385498);

INCLUDE_RODATA("input/input", D_003854A0);

INCLUDE_RODATA("input/input", D_003854B0);

INCLUDE_RODATA("input/input", D_003854C0);

INCLUDE_RODATA("input/input", D_003854D0);

INCLUDE_RODATA("input/input", D_003854D8);

INCLUDE_RODATA("input/input", D_003854E8);

INCLUDE_RODATA("input/input", D_003854F8);

INCLUDE_RODATA("input/input", D_00385508);

INCLUDE_RODATA("input/input", D_00385510);

INCLUDE_RODATA("input/input", D_00385520);

INCLUDE_RODATA("input/input", D_00385530);

INCLUDE_RODATA("input/input", D_00385540);

INCLUDE_RODATA("input/input", D_00385548);

INCLUDE_RODATA("input/input", D_00385558);

INCLUDE_RODATA("input/input", D_00385560);

INCLUDE_RODATA("input/input", D_00385568);

INCLUDE_RODATA("input/input", D_00385570);

INCLUDE_RODATA("input/input", D_00385578);

INCLUDE_RODATA("input/input", D_00385580);

INCLUDE_RODATA("input/input", D_00385588);

INCLUDE_RODATA("input/input", D_00385590);

INCLUDE_RODATA("input/input", D_00385598);

INCLUDE_RODATA("input/input", D_003855A0);

INCLUDE_RODATA("input/input", D_003855A8);

INCLUDE_RODATA("input/input", D_003855B8);

INCLUDE_RODATA("input/input", D_003855C8);

INCLUDE_RODATA("input/input", D_003855E0);

INCLUDE_RODATA("input/input", D_003855F8);

INCLUDE_RODATA("input/input", D_00385608);

INCLUDE_RODATA("input/input", D_00385620);

INCLUDE_RODATA("input/input", D_00385638);

INCLUDE_RODATA("input/input", D_00385648);

INCLUDE_RODATA("input/input", D_00385660);

INCLUDE_RODATA("input/input", D_00385678);

INCLUDE_RODATA("input/input", D_00385688);

INCLUDE_RODATA("input/input", D_003856A0);

INCLUDE_RODATA("input/input", D_003856B8);

INCLUDE_RODATA("input/input", D_003856C8);

INCLUDE_RODATA("input/input", D_003856E0);

INCLUDE_RODATA("input/input", D_003856F8);

INCLUDE_RODATA("input/input", D_00385708);

INCLUDE_RODATA("input/input", D_00385720);

INCLUDE_RODATA("input/input", D_00385738);

INCLUDE_RODATA("input/input", D_00385740);

INCLUDE_ASM("input/input", isAtEnd__19cInputParserUnknown);
#ifdef SKIP_ASM
// Whether the text is at the end of an entry ("};") or has run out; moves past the "};".
int cInputParserUnknown::isAtEnd()
{
    if (Remaining <= 0) {
        return 0;
    }
    if (skipSpace()) {
        if (func_002FD478(Text, "};", 2) != 0) {
            return 0;
        }
        nextLine();
    }
    return 1;
}
#endif

INCLUDE_ASM("input/input", nextLine__19cInputParserUnknown);
#ifdef SKIP_ASM
// Moves to the start of the next line; whether any text is left.
int cInputParserUnknown::nextLine()
{
    if (Remaining <= 0) {
        return 0;
    }
    while (*Text != 0 && *Text != '\n' && Remaining > 0) {
        Remaining--;
        Text++;
    }
    if (*Text != 0) {
        Remaining--;
        Text++;
    }
    return Remaining > 0;
}
#endif

INCLUDE_ASM("input/input", getMap__6cInputPUiPiPQ26cInput5tAxis);
#ifdef SKIP_ASM
void cInput::getMap(unsigned int* values, int* masks, tAxis* axes)
{
    MEM_copy(values, Values, sizeof(Values));
    MEM_copy(masks, Masks, sizeof(Masks));
    MEM_copy(axes, Axes, sizeof(Axes));
}
#endif

INCLUDE_ASM("input/input", setMap__6cInputPUiPiPQ26cInput5tAxis);
#ifdef SKIP_ASM
void cInput::setMap(unsigned int* values, int* masks, tAxis* axes)
{
    MEM_copy(Values, values, sizeof(Values));
    MEM_copy(Masks, masks, sizeof(Masks));
    MEM_copy(Axes, axes, sizeof(Axes));
}
#endif

INCLUDE_ASM("input/input", func_0017A358__6cInputi);
#ifdef SKIP_ASM
int cInput::func_0017A358(int index)
{
    return Unknown1CC[index];
}
#endif

INCLUDE_ASM("input/input", getButtons__6cInputi);
#ifdef SKIP_ASM
unsigned int cInput::getButtons(int index)
{
    return Values[index];
}
#endif

INCLUDE_ASM("input/input", getPad__6cInput);
#ifdef SKIP_ASM
cPadDevice* cInput::getPad()
{
    return Pad;
}
#endif

INCLUDE_ASM("input/input", clearKey__6cInput);
#ifdef SKIP_ASM
void cInput::clearKey()
{
    Pad->Unknown2C = 0;
}
#endif

INCLUDE_ASM("input/input", getKey__6cInput);
#ifdef SKIP_ASM
int cInput::getKey()
{
    return Pad->Unknown2C;
}
#endif

INCLUDE_RODATA("input/input", _vt$6cInput);

INCLUDE_ASM("input/input", __tf6cInput);

INCLUDE_ASM("input/input", func_0017A3E0);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
extern const char D_00385488[];
extern const char D_00385490[];
extern const char D_00385498[];
extern const char D_003854A0[];
extern const char D_003854B0[];
extern const char D_003854C0[];
extern const char D_003854D0[];
extern const char D_003854D8[];
extern const char D_003854E8[];
extern const char D_003854F8[];
extern const char D_00385508[];
extern const char D_00385510[];
extern const char D_00385520[];
extern const char D_00385530[];
extern const char D_00385540[];
extern const char D_00385548[];
extern const char D_00385558[];
extern const char D_00385560[];
extern const char D_00385568[];
extern const char D_00385570[];
extern const char D_00385578[];
extern const char D_00385580[];
extern const char D_00385588[];
extern const char D_00385590[];
extern const char D_00385598[];
extern const char D_003855A0[];
extern const char D_003855A8[];
extern const char D_003855B8[];
extern const char D_003855C8[];
extern const char D_003855E0[];
extern const char D_003855F8[];
extern const char D_00385608[];
extern const char D_00385620[];
extern const char D_00385638[];
extern const char D_00385648[];
extern const char D_00385660[];
extern const char D_00385678[];
extern const char D_00385688[];
extern const char D_003856A0[];
extern const char D_003856B8[];
extern const char D_003856C8[];
extern const char D_003856E0[];
extern const char D_003856F8[];
extern const char D_00385708[];
extern const char D_00385720[];
extern const char D_00385738[];
extern const char D_00385740[];
// The button names the controller settings file uses.
tPadButtonName kPadButtonNames[47] = {
    { D_00385488, 0xFFFFFFFF }, { D_00385490, 0x0 },
    { D_00385498, 0x1 }, { D_003854A0, 0x2 },
    { D_003854B0, 0x4 }, { D_003854C0, 0x8 },
    { D_003854D0, 0x20000 }, { D_003854D8, 0x40000 },
    { D_003854E8, 0x80000 }, { D_003854F8, 0x100000 },
    { D_00385508, 0x200000 }, { D_00385510, 0x400000 },
    { D_00385520, 0x800000 }, { D_00385530, 0x1000000 },
    { D_00385540, 0x10 }, { D_00385548, 0x20 },
    { D_00385558, 0x40 }, { D_00385560, 0x800 },
    { D_00385568, 0x4000 }, { D_00385570, 0x8000 },
    { D_00385578, 0x80 }, { D_00385580, 0x100 },
    { D_00385588, 0x1000 }, { D_00385590, 0x2000 },
    { D_00385598, 0x200 }, { D_003855A0, 0x400 },
    { D_003855A8, 0x0 }, { D_003855B8, 0x1 },
    { D_003855C8, 0x2 }, { D_003855E0, 0x4 },
    { D_003855F8, 0x8 }, { D_00385608, 0x10 },
    { D_00385620, 0x20 }, { D_00385638, 0x40 },
    { D_00385648, 0x80 }, { D_00385660, 0x100 },
    { D_00385678, 0x200 }, { D_00385688, 0x400 },
    { D_003856A0, 0x800 }, { D_003856B8, 0x1000 },
    { D_003856C8, 0x2000 }, { D_003856E0, 0x4000 },
    { D_003856F8, 0x8000 }, { D_00385708, 0x10000 },
    { D_00385720, 0x20000 }, { D_00385738, 0x1 },
    { D_00385740, 0x0 }
};
