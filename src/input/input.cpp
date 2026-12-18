#include "input/input.h"

// C string functions (unnamed).
int func_002FD260(const char* text);
int func_002FD478(const char* a, const char* b, int length);

// The pad button names a config file can use, with their masks.
struct tPadButtonName {
    const char* Name;
    int Mask;
};
extern tPadButtonName D_00337A90[47];

INCLUDE_ASM("input/input", func_00179860__6cInputi);
#ifdef SKIP_ASM
// Whether the buttons held match the entry exactly.
int cInput::func_00179860(int index)
{
    return (Pad->Unknown10 & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", func_00179890__6cInputi);
#ifdef SKIP_ASM
// Whether any of the entry's buttons is held.
int cInput::func_00179890(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Unknown10 & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", func_001798C8__6cInputi);
#ifdef SKIP_ASM
// Like func_00179860, for the buttons that went down since last time.
int cInput::func_001798C8(int index)
{
    return (Pad->Unknown10 & ~Pad->Unknown0C & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", func_00179900__6cInputi);
#ifdef SKIP_ASM
// Like func_00179890, for the buttons that went down since last time.
int cInput::func_00179900(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Unknown10 & ~Pad->Unknown0C & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", func_00179940__6cInputi);
#ifdef SKIP_ASM
// 84%, see doc/problematic_functions.md
// The value of an axis entry: the first of its pad inputs that is not zero, negated, zeroed when it points the
// wrong way for the entry or is inside the dead zone.
float cInput::func_00179940(int index)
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
        || __builtin_fabsf(value) < 0.38046828f) {
        value = 0.0f;
    } else if (Axes[index].Inverted) {
        value = -value;
    }
    return value;
}
#endif

INCLUDE_ASM("input/input", func_00179A88);

INCLUDE_ASM("input/input", func_00179B18);

INCLUDE_ASM("input/input", func_00179D98__19cInputParserUnknownPCc);
#ifdef SKIP_ASM
// 89%, see doc/problematic_functions.md
// Skips ahead to the entry called name and past its '{'; whether it was found.
int cInputParserUnknown::func_00179D98(const char* name)
{
    for (;;) {
        if (!func_0017A148()) {
            return 0;
        }
        if (func_002FD478(Text, name, func_002FD260(name)) == 0) {
            if (!func_0017A208()) {
                return 0;
            }
            if (!func_0017A148()) {
                return 0;
            }
            if (func_002FD478(Text, "{", 1) == 0) {
                if (func_0017A208()) {
                    return 1;
                }
                return 0;
            }
        }
        if (!func_0017A208()) {
            return 0;
        }
    }
}
#endif

INCLUDE_ASM("input/input", func_00179E60__19cInputParserUnknownPCc);
#ifdef SKIP_ASM
// 80%, see doc/problematic_functions.md
// Turns a list of button names (separated by blanks, tabs or '|') into the mask of those buttons; stops at the
// first name it doesn't know.
int cInputParserUnknown::func_00179E60(const char* names)
{
    int mask = 0;
    while (*names != 0) {
        int i = 0;
        for (; i < 47; i++) {
            int length = func_002FD260(D_00337A90[i].Name);
            int available = func_002FD260(names);
            const char* end = names + (length < available ? length : available);
            if (func_002FD478(names, D_00337A90[i].Name, length) == 0
                && (*end == 0 || *end == ' ' || *end == '|' || *end == '\t')) {
                mask |= D_00337A90[i].Mask;
                names += length;
                break;
            }
        }
        if (i >= 47) {
            return mask;
        }
        while (*names == ' ' || *names == '|' || *names == '\t') {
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
    A[NumA].First = func_00179E60(first);
    A[NumA].Second = func_00179E60(second);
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
    B[NumB].First = func_00179E60(first);
    B[NumB].Second = func_00179E60(second);
    NumB++;
}
#endif

INCLUDE_ASM("input/input", func_0017A0A0__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
// 93%, see doc/problematic_functions.md
void cInputParserUnknown::func_0017A0A0(const char* first, const char* second)
{
    C[NumC].First = func_00179E60(first);
    int enabled = func_00179E60(second) != 0;
    int index = NumC++;
    C[index].Second = enabled;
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

INCLUDE_ASM("input/input", func_0017A148__19cInputParserUnknown);
#ifdef SKIP_ASM
// 52%, see doc/problematic_functions.md
// Skips the white space at the read position; whether any text is left.
int cInputParserUnknown::func_0017A148()
{
    int remaining = Remaining;
    if (remaining <= 0) {
        return 0;
    }
    const char* text = Text;
    while (*text != 0 && *text <= ' ') {
        remaining--;
        Remaining = remaining;
        text++;
        Text = text;
        if (remaining <= 0) {
            break;
        }
    }
    return remaining > 0;
}
#endif

INCLUDE_ASM("input/input", func_0017A1A8__19cInputParserUnknown);
#ifdef SKIP_ASM
// Whether the text is at the end of an entry ("};") or has run out; moves past the "};".
int cInputParserUnknown::func_0017A1A8()
{
    if (Remaining <= 0) {
        return 0;
    }
    if (func_0017A148()) {
        if (func_002FD478(Text, "};", 2) != 0) {
            return 0;
        }
        func_0017A208();
    }
    return 1;
}
#endif
