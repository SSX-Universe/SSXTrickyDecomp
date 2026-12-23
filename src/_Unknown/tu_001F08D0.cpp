#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "main/loadmodules.h"
#include "render/ps2graphicsman.h"

float func_00250D60(float angle); // a sine or cosine
extern float D_0033F398[8]; // how opaque the trail is, from its newest end

// Descriptive name: a vertex takes its position, and its colour in 0-128 steps from one with the alpha first. An inline
// function because retail raises the count before it uses the vertex's address (92.6% with the statements in place).
inline void setVertex(tBxVertex& vertex, const tBoarderRenderVector& colour, const t4Vector& position)
{
    vertex.R = static_cast<int>(colour.Values[1] * 128.0f);
    vertex.G = static_cast<int>(colour.Values[2] * 128.0f);
    vertex.B = static_cast<int>(colour.Values[3] * 128.0f);
    vertex.A = static_cast<int>(colour.Values[0] * 128.0f);
    vertex.Position = position;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F08D0__20tBoarderRenderRecordP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// Draws the trail as two strips, each from the newest matrix back through the ring.
void tBoarderRenderRecord::func_001F08D0(tBoarderRenderMatrix* newest)
{
    tBoarderRenderVector colour = Unknown1C8;
    tBxVertex vertices[16];
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (D_00337C58->Unknown30) {
        graphics->SetTexture(D_00337C58->Unknown30->Textures[29], 0);
    } else {
        graphics->SetTexture(-1, 0);
    }
    graphics->func_001E9478(0, 0, 0.08f);
    graphics->func_001E94E8(1);
    graphics->func_001E9418(3);
    graphics->func_001E93E8(2, 0);

    int count = 0;
    const float* fade = &D_0033F398[7 - Unknown1C4];
    colour.Values[0] = fade[0];
    setVertex(vertices[count++], colour, newest->Row0);
    setVertex(vertices[count++], Unknown1C8, newest->Row1);
    int slot = Unknown1C0 - 1;
    for (int i = 0; i < Unknown1C4; i++) {
        colour.Values[0] = fade[i];
        if (slot < 0) {
            slot = 6;
        }
        setVertex(vertices[count++], colour, Matrices[slot].Row0);
        setVertex(vertices[count++], Unknown1C8, Matrices[slot].Row1);
        slot--;
    }
    graphics->DrawMenuStrip(count, vertices, 0);

    count = 0;
    fade = &D_0033F398[7 - Unknown1C4];
    colour.Values[0] = fade[0];
    setVertex(vertices[count++], colour, newest->Row2);
    setVertex(vertices[count++], Unknown1C8, newest->Row3);
    int secondSlot = Unknown1C0 - 1;
    for (int i = 0; i < Unknown1C4; i++) {
        colour.Values[0] = fade[i];
        if (secondSlot < 0) {
            secondSlot = 6;
        }
        setVertex(vertices[count++], colour, Matrices[secondSlot].Row2);
        setVertex(vertices[count++], Unknown1C8, Matrices[secondSlot].Row3);
        secondSlot--;
    }
    graphics->DrawMenuStrip(count, vertices, 0);

    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E93E8(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", __14cUnknown1F0E58);
#ifdef SKIP_ASM
cUnknown1F0E58::cUnknown1F0E58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", _$_14cUnknown1F0E58);
#ifdef SKIP_ASM
cUnknown1F0E58::~cUnknown1F0E58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F0E80__14cUnknown1F0E58);
#ifdef SKIP_ASM
bool cUnknown1F0E58::func_001F0E80()
{
    int count = 0;
    Frames++;
    if (Rate > 1.0f) {
        count = Frames % static_cast<int>(Rate) == 0;
    } else if (Rate > 0.0f) {
        count = static_cast<int>(1.0f / Rate);
    }
    if (Type == RECORDTYPE_WAVE || Type == RECORDTYPE_LINE) {
        count = 1;
    }
    for (int i = 0; i < count; i++) {
        Count++;
    }
    return Count >= End;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F0F48__14cUnknown1F0E58);
#ifdef SKIP_ASM
float cUnknown1F0E58::func_001F0F48()
{
    switch (Type) {
    case RECORDTYPE_UP:
        return static_cast<float>(Base + Count);
    case RECORDTYPE_DOWN:
        return static_cast<float>(Base - Count);
    case RECORDTYPE_WAVE: {
        float end = static_cast<float>(End) / 1000.0f;
        float base = static_cast<float>(Base) / 1000.0f;
        float wave = func_00250D60(static_cast<float>(Count) / Rate * 6.28318f); // the sine, from -1 to 1
        float middle = (end + base) * 0.5f;
        float level = middle + wave * (end - middle); // worked out before the test of Count, as in retail
        if (Count == 0) {
            return 0.0f;
        }
        return level;
    }
    case RECORDTYPE_LINE: {
        float end = static_cast<float>(End) / 1000.0f;
        float base = static_cast<float>(Base) / 1000.0f;
        float range = end - base; // without the names wave and range the function is 61.3%
        float part = static_cast<float>(Count) / Rate;
        if (static_cast<float>(Count) > Rate) {
            part = 1.0f;
        }
        return base + range * part;
    }
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", __14cUnknown1F10C0);
#ifdef SKIP_ASM
cUnknown1F10C0::cUnknown1F10C0()
{
    func_001F1258();
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", _$_14cUnknown1F10C0);
#ifdef SKIP_ASM
cUnknown1F10C0::~cUnknown1F10C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F11C0__14cUnknown1F10C0iiiiii);
#ifdef SKIP_ASM
// Adds a record.
void cUnknown1F10C0::func_001F11C0(int id, int start, int rate, int type, int base, int end)
{
    Finished = 0;
    Records[NumRecords].Id = id;
    Records[NumRecords].Start = start;
    Records[NumRecords].Base = base;
    Records[NumRecords].End = end;
    Records[NumRecords].Rate = static_cast<float>(rate);
    Records[NumRecords].Type = static_cast<eUnknown1F0E58Type>(type);
    if (LastStep < Records[NumRecords].Start) {
        LastStep = Records[NumRecords].Start;
    }
    NumRecords++;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F1258__14cUnknown1F10C0);
#ifdef SKIP_ASM
void cUnknown1F10C0::func_001F1258()
{
    Finished = 1;
    NumRecords = 0;
    Step = 0;
    LastStep = 0;
    NumActive = 0;
    for (int i = 0; i < 20; i++) {
        Records[i].Id = -1;
        Records[i].Start = 0;
        Records[i].Frames = 0;
        Records[i].End = 0;
        Records[i].Rate = 0.0f;
        Records[i].Count = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F12D0__14cUnknown1F10C0);
#ifdef SKIP_ASM
void cUnknown1F10C0::func_001F12D0()
{
    for (int i = 0; i < NumRecords; i++) {
        if (Records[i].Type == RECORDTYPE_WAVE) {
            if (Step >= Records[i].Start) {
                Records[i].func_001F0E80();
            }
        } else if (Records[i].Type == RECORDTYPE_LINE) {
            if (Step >= Records[i].Start) {
                Records[i].func_001F0E80();
            }
        } else if (Records[i].Start == Step) {
            if (Records[i].func_001F0E80()) {
                NumActive--;
            }
        }
    }
    func_001F13B0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F13B0__14cUnknown1F10C0);
#ifdef SKIP_ASM
void cUnknown1F10C0::func_001F13B0()
{
    if (NumActive == 0 && !Finished) {
        Step++;
        for (int i = 0; i < 20; i++) {
            if (Records[i].Start == Step && !(Records[i].Type == RECORDTYPE_WAVE || Records[i].Type == RECORDTYPE_LINE)) {
                NumActive++;
            }
        }
        if (NumActive == 0 && Step > LastStep) {
            Finished = 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F1448__14cUnknown1F10C0i);
#ifdef SKIP_ASM
int cUnknown1F10C0::func_001F1448(int id)
{
    for (int i = 0; i < 20; i++) {
        if (Records[i].Id == id) {
            return Records[i].Count;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F1488__14cUnknown1F10C0i);
#ifdef SKIP_ASM
float cUnknown1F10C0::func_001F1488(int id)
{
    for (int i = 0; i < 20; i++) {
        if (Records[i].Id == id) {
            return Records[i].func_001F0F48();
        }
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F08D0", func_001F14E0);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// How opaque the trail is, from its newest end.
float D_0033F398[8] = { 0.65f, 0.45499998f, 0.31849998f, 0.22294998f, 0.15606499f, 0.10924549f, 0.07647184f, 0.0f };
