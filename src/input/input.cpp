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

// Descriptive name: a word that a button map file can use, with its value.
struct tPadButtonName {
    const char* Name;
    int Mask;
};
enum { NUM_PAD_BUTTON_NAMES = 47 };
extern tPadButtonName kPadButtonNames[NUM_PAD_BUTTON_NAMES];

// Compares the first characters of two texts.
int libc__strncmp(const char* a, const char* b, int length);

INCLUDE_ASM("input/input", checkExact__6cInputi);
#ifdef SKIP_ASM
bool cInput::checkExact(int index)
{
    return (Pad->Buttons & Masks[index]) == Buttons[index];
}
#endif

INCLUDE_ASM("input/input", checkAny__6cInputi);
#ifdef SKIP_ASM
bool cInput::checkAny(int index)
{
    if (Buttons[index] == PAD_NONE) {
        return false;
    }
    return (Pad->Buttons & Buttons[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", checkExactPressed__6cInputi);
#ifdef SKIP_ASM
bool cInput::checkExactPressed(int index)
{
    return (Pad->Buttons & ~Pad->LastButtons & Masks[index]) == Buttons[index];
}
#endif

INCLUDE_ASM("input/input", checkAnyPressed__6cInputi);
#ifdef SKIP_ASM
bool cInput::checkAnyPressed(int index)
{
    if (Buttons[index] == PAD_NONE) {
        return false;
    }
    return (Pad->Buttons & ~Pad->LastButtons & Buttons[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", readAxis__6cInputi);
#ifdef SKIP_ASM
// The d-pad comes first, then the left and the right stick: the first that is not in the middle counts.
float cInput::readAxis(int index)
{
    unsigned int inputs = Axes[index].Inputs;
    float position = 0.0f;
    const float kDeadZone = 0.38046828f; // descriptive name

    if (inputs & ANALOG_PAD_ALL) {
        position = -((inputs & ANALOG_ALL_X) ? Pad->DirectionX : Pad->DirectionY);
    }
    if (position == 0.0f && (inputs & ANALOG_JOY_L_ALL)) {
        position = -((inputs & ANALOG_ALL_X) ? Pad->LeftStickX : Pad->LeftStickY);
    }
    if (position == 0.0f && (inputs & ANALOG_JOY_R_ALL)) {
        position = -((inputs & ANALOG_ALL_X) ? Pad->RightStickX : Pad->RightStickY);
    }
    if (((inputs & ANALOG_ALL_POS) && position < 0.0f) || ((inputs & ANALOG_ALL_NEG) && position > 0.0f)
        || kDeadZone > EA::Math::fAbs(position)) {
        position = 0.0f;
    } else if (Axes[index].Inverted) {
        position = -position;
    }
    return position;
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
// Descriptive name: reads a list; add takes the two texts of each entry.
#define READ_LIST(name, add, format, first, second)            \
    if (findEntry(name)) {                                     \
        while (!isAtEnd() && skipSpace()) {                    \
            if (sscanf(Text, format, first, second) == 2) {    \
                add(first, second);                            \
            }                                                  \
            if (!nextLine()) {                                 \
                break;                                         \
            }                                                  \
        }                                                      \
    }

// An entry is { name, (first), (second); the name is skipped.
void cPadConfigParser::parse()
{
    char first[0x50];
    char second[0x50];
    char format[] = "{%*[ \t]%*[a-zA-Z],%*[ \t](%[0-9a-zA-Z_| \t]),%*[ \t](%[0-9a-zA-Z_| \t])";
    NumBools = 0;
    NumBoolGrabs = 0;
    NumAnalogs = 0;
    READ_LIST("IS_BOOL", addBool, format, first, second);
    READ_LIST("IS_BOOLGRAB", addBoolGrab, format, first, second);
    READ_LIST("IS_ANALOG", addAnalog, format, first, second);
}
#endif

INCLUDE_ASM("input/input", findEntry__16cPadConfigParserPCc);
#ifdef SKIP_ASM
// The list's name stands on a line of its own, its '{' on the next.
int cPadConfigParser::findEntry(const char* name)
{
    do {
        if (!skipSpace()) {
            break;
        }
        if (libc__strncmp(Text, name, libc__strlen(name)) == 0) {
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
// The names are separated by blanks, tabs or '|'. The first one that isn't known ends the list.
int cPadConfigParser::parseButtons(const char* names)
{
    int mask = 0;
    while (*names != '\0') {
        int i = 0;
        for (; i < NUM_PAD_BUTTON_NAMES; i++) {
            int length = libc__strlen(kPadButtonNames[i].Name);
            int available = libc__strlen(names);
            const char* end = names + (length < available ? length : available);
            if (libc__strncmp(names, kPadButtonNames[i].Name, length) == 0
                && (*end == '\0' || *end == ' ' || *end == '|' || *end == '\t')) {
                mask |= kPadButtonNames[i].Mask;
                names += length;
                break;
            }
        }
        if (i >= NUM_PAD_BUTTON_NAMES) {
            return mask;
        }
        while (*names != '\0' && (*names == ' ' || *names == '|' || *names == '\t')) {
            names++;
        }
    }
    return mask;
}
#endif

INCLUDE_ASM("input/input", addBool__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addBool(const char* buttons, const char* others)
{
    Bools[NumBools].Buttons = parseButtons(buttons);
    Bools[NumBools].Others = parseButtons(others);
    NumBools++;
}
#endif

INCLUDE_ASM("input/input", getBoolButtons__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolButtons(int index)
{
    return Bools[index].Buttons;
}
#endif

INCLUDE_ASM("input/input", getBoolOthers__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolOthers(int index)
{
    return Bools[index].Others;
}
#endif

INCLUDE_ASM("input/input", addBoolGrab__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addBoolGrab(const char* buttons, const char* others)
{
    BoolGrabs[NumBoolGrabs].Buttons = parseButtons(buttons);
    BoolGrabs[NumBoolGrabs].Others = parseButtons(others);
    NumBoolGrabs++;
}
#endif

INCLUDE_ASM("input/input", addAnalog__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addAnalog(const char* inputs, const char* inverted)
{
    Analogs[NumAnalogs].Inputs = parseButtons(inputs);
    Analogs[NumAnalogs++].Inverted = parseButtons(inverted) != 0;
}
#endif

INCLUDE_ASM("input/input", getAnalogInputs__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogInputs(int index)
{
    return Analogs[index].Inputs;
}
#endif

INCLUDE_ASM("input/input", getAnalogInverted__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogInverted(int index)
{
    return Analogs[index].Inverted;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabButtons__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabButtons(int index)
{
    return BoolGrabs[index].Buttons;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabOthers__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabOthers(int index)
{
    return BoolGrabs[index].Others;
}
#endif

INCLUDE_ASM("input/input", skipSpace__16cPadConfigParser);
#ifdef SKIP_ASM
int cPadConfigParser::skipSpace()
{
    if (Remaining <= 0) {
        return 0;
    }
    while (*Text != '\0' && *Text <= ' ' && Remaining > 0) {
        Remaining--;
        Text++;
    }
    return Remaining > 0;
}
#endif

tPadButtonName kPadButtonNames[NUM_PAD_BUTTON_NAMES] = {
    { "NONE", PAD_NONE }, { "ALL", 0 },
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
    { "ANALOG_NULL", ANALOG_NULL }, { "ANALOG_JOY_L_X", ANALOG_JOY_L_X },
    { "ANALOG_JOY_L_POS_X", ANALOG_JOY_L_POS_X }, { "ANALOG_JOY_L_NEG_X", ANALOG_JOY_L_NEG_X },
    { "ANALOG_JOY_L_Y", ANALOG_JOY_L_Y }, { "ANALOG_JOY_L_POS_Y", ANALOG_JOY_L_POS_Y },
    { "ANALOG_JOY_L_NEG_Y", ANALOG_JOY_L_NEG_Y }, { "ANALOG_JOY_R_X", ANALOG_JOY_R_X },
    { "ANALOG_JOY_R_POS_X", ANALOG_JOY_R_POS_X }, { "ANALOG_JOY_R_NEG_X", ANALOG_JOY_R_NEG_X },
    { "ANALOG_JOY_R_Y", ANALOG_JOY_R_Y }, { "ANALOG_JOY_R_POS_Y", ANALOG_JOY_R_POS_Y },
    { "ANALOG_JOY_R_NEG_Y", ANALOG_JOY_R_NEG_Y }, { "ANALOG_PAD_X", ANALOG_PAD_X },
    { "ANALOG_PAD_POS_X", ANALOG_PAD_POS_X }, { "ANALOG_PAD_NEG_X", ANALOG_PAD_NEG_X },
    { "ANALOG_PAD_Y", ANALOG_PAD_Y }, { "ANALOG_PAD_POS_Y", ANALOG_PAD_POS_Y },
    { "ANALOG_PAD_NEG_Y", ANALOG_PAD_NEG_Y }, { "true", true },
    { "false", false }
};

INCLUDE_ASM("input/input", isAtEnd__16cPadConfigParser);
#ifdef SKIP_ASM
// Goes past the "};" that ends a list. Text that ran out before counts as not at the end: skipSpace() stops the reader then.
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
int cPadConfigParser::nextLine()
{
    if (Remaining <= 0) {
        return 0;
    }
    while (*Text != '\0' && *Text != '\n' && Remaining > 0) {
        Remaining--;
        Text++;
    }
    if (*Text != '\0') {
        Remaining--;
        Text++;
    }
    return Remaining > 0;
}
#endif

INCLUDE_ASM("input/input", getMap__6cInputPUiPiPQ26cInput5tAxis);
#ifdef SKIP_ASM
void cInput::getMap(unsigned int* buttons, int* masks, tAxis* axes)
{
    MEM_copy(buttons, Buttons, sizeof(Buttons));
    MEM_copy(masks, Masks, sizeof(Masks));
    MEM_copy(axes, Axes, sizeof(Axes));
}
#endif

INCLUDE_ASM("input/input", setMap__6cInputPUiPiPQ26cInput5tAxis);
#ifdef SKIP_ASM
void cInput::setMap(unsigned int* buttons, int* masks, tAxis* axes)
{
    MEM_copy(Buttons, buttons, sizeof(Buttons));
    MEM_copy(Masks, masks, sizeof(Masks));
    MEM_copy(Axes, axes, sizeof(Axes));
}
#endif

INCLUDE_ASM("input/input", getShownButtons__6cInputi);
#ifdef SKIP_ASM
int cInput::getShownButtons(int index)
{
    return ShownButtons[index];
}
#endif

INCLUDE_ASM("input/input", getButtons__6cInputi);
#ifdef SKIP_ASM
unsigned int cInput::getButtons(int index)
{
    return Buttons[index];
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
    Pad->Key = 0;
}
#endif

INCLUDE_ASM("input/input", getKey__6cInput);
#ifdef SKIP_ASM
int cInput::getKey()
{
    return Pad->Key;
}
#endif

INCLUDE_RODATA("input/input", _vt$6cInput);

INCLUDE_ASM("input/input", __tf6cInput);

INCLUDE_ASM("input/input", func_0017A3E0);
