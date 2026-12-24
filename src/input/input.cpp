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
extern tPadButtonName kPadButtonNames[47];

// C string functions (unnamed).
int libc__strncmp(const char* a, const char* b, int length);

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
        value = -((flags & 0x71C7) ? Pad->LeftStickX : Pad->LeftStickY);
    }
    if (value == 0.0f && (flags & 0xFC0)) {
        value = -((flags & 0x71C7) ? Pad->RightStickX : Pad->RightStickY);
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

INCLUDE_ASM("input/input", loadFile__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::loadFile(int index)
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
    int size = MEM_size(text);
    Text = text;
    Remaining = size;
    parse();
    delete[] text;
    return 1;
}
#endif

INCLUDE_ASM("input/input", parse__16cPadConfigParser);
#ifdef SKIP_ASM
void cPadConfigParser::parse()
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
                addBool(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
    if (findEntry("IS_BOOLGRAB")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                addBoolGrab(first, second);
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

INCLUDE_ASM("input/input", findEntry__16cPadConfigParserPCc);
#ifdef SKIP_ASM
// Skips ahead to the entry called name and past its '{'; whether it was found.
int cPadConfigParser::findEntry(const char* name)
{
    do {
        if (!skipSpace()) {
            break;
        }
        if (libc__strncmp(Text, name, func_002FD260(name)) == 0) {
            if (!nextLine() || !skipSpace()) {
                break;
            }
            if (libc__strncmp(Text, "{", 1) == 0) {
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

INCLUDE_ASM("input/input", parseButtons__16cPadConfigParserPCc);
#ifdef SKIP_ASM
// Turns a list of button names (separated by blanks, tabs or '|') into the mask of those buttons; stops at the
// first name it doesn't know.
int cPadConfigParser::parseButtons(const char* names)
{
    int mask = 0;
    while (*names != 0) {
        int i = 0;
        for (; i < 47; i++) {
            int length = func_002FD260(kPadButtonNames[i].Name);
            int available = func_002FD260(names);
            const char* end = names + (length < available ? length : available);
            if (libc__strncmp(names, kPadButtonNames[i].Name, length) == 0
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

INCLUDE_ASM("input/input", addBool__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addBool(const char* first, const char* second)
{
    A[NumA].First = parseButtons(first);
    A[NumA].Second = parseButtons(second);
    NumA++;
}
#endif

INCLUDE_ASM("input/input", getBoolFirst__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolFirst(int index)
{
    return A[index].First;
}
#endif

INCLUDE_ASM("input/input", getBoolSecond__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolSecond(int index)
{
    return A[index].Second;
}
#endif

INCLUDE_ASM("input/input", addBoolGrab__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addBoolGrab(const char* first, const char* second)
{
    B[NumB].First = parseButtons(first);
    B[NumB].Second = parseButtons(second);
    NumB++;
}
#endif

INCLUDE_ASM("input/input", addAnalog__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addAnalog(const char* first, const char* second)
{
    C[NumC].First = parseButtons(first);
    C[NumC++].Second = parseButtons(second) != 0;
}
#endif

INCLUDE_ASM("input/input", getAnalogFirst__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogFirst(int index)
{
    return C[index].First;
}
#endif

INCLUDE_ASM("input/input", getAnalogSecond__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogSecond(int index)
{
    return C[index].Second;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabFirst__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabFirst(int index)
{
    return B[index].First;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabSecond__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabSecond(int index)
{
    return B[index].Second;
}
#endif

INCLUDE_ASM("input/input", skipSpace__16cPadConfigParser);
#ifdef SKIP_ASM
// Skips the white space at the read position; whether any text is left.
int cPadConfigParser::skipSpace()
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

// The button names the controller settings file uses.
tPadButtonName kPadButtonNames[47] = {
    { "NONE", 0xFFFFFFFF }, { "ALL", 0x0 },
    { "DPAD_UP", PAD_DPAD_UP }, { "DPAD_DOWN", PAD_DPAD_DOWN },
    { "DPAD_RIGHT", PAD_DPAD_RIGHT }, { "DPAD_LEFT", PAD_DPAD_LEFT },
    { "LJOY_UP", PAD_LJOY_UP }, { "LJOY_DOWN", PAD_LJOY_DOWN },
    { "LJOY_RIGHT", PAD_LJOY_RIGHT }, { "LJOY_LEFT", PAD_LJOY_LEFT },
    { "RJOY_UP", PAD_RJOY_UP }, { "RJOY_DOWN", PAD_RJOY_DOWN },
    { "RJOY_RIGHT", PAD_RJOY_RIGHT }, { "RJOY_LEFT", PAD_RJOY_LEFT },
    { "SQUARE", PAD_SQUARE }, { "TRIANGLE", PAD_TRIANGLE },
    { "CIRCLE", PAD_CIRCLE }, { "X", PAD_X },
    { "LJOY", PAD_LJOY }, { "RJOY", PAD_RJOY },
    { "START", PAD_START }, { "SELECT", PAD_SELECT },
    { "LSHIFT2", PAD_LSHIFT2 }, { "RSHIFT2", PAD_RSHIFT2 },
    { "LSHIFT", PAD_LSHIFT }, { "RSHIFT", PAD_RSHIFT },
    { "ANALOG_NULL", 0x0 }, { "ANALOG_JOY_L_X", 0x1 },
    { "ANALOG_JOY_L_POS_X", 0x2 }, { "ANALOG_JOY_L_NEG_X", 0x4 },
    { "ANALOG_JOY_L_Y", 0x8 }, { "ANALOG_JOY_L_POS_Y", 0x10 },
    { "ANALOG_JOY_L_NEG_Y", 0x20 }, { "ANALOG_JOY_R_X", 0x40 },
    { "ANALOG_JOY_R_POS_X", 0x80 }, { "ANALOG_JOY_R_NEG_X", 0x100 },
    { "ANALOG_JOY_R_Y", 0x200 }, { "ANALOG_JOY_R_POS_Y", 0x400 },
    { "ANALOG_JOY_R_NEG_Y", 0x800 }, { "ANALOG_PAD_X", 0x1000 },
    { "ANALOG_PAD_POS_X", 0x2000 }, { "ANALOG_PAD_NEG_X", 0x4000 },
    { "ANALOG_PAD_Y", 0x8000 }, { "ANALOG_PAD_POS_Y", 0x10000 },
    { "ANALOG_PAD_NEG_Y", 0x20000 }, { "true", 0x1 },
    { "false", 0x0 }
};

INCLUDE_ASM("input/input", isAtEnd__16cPadConfigParser);
#ifdef SKIP_ASM
// Whether the text is at the end of an entry ("};") or has run out; moves past the "};".
int cPadConfigParser::isAtEnd()
{
    if (Remaining <= 0) {
        return 0;
    }
    if (skipSpace()) {
        if (libc__strncmp(Text, "};", 2) != 0) {
            return 0;
        }
        nextLine();
    }
    return 1;
}
#endif

INCLUDE_ASM("input/input", nextLine__16cPadConfigParser);
#ifdef SKIP_ASM
// Moves to the start of the next line; whether any text is left.
int cPadConfigParser::nextLine()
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
