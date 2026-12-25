#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/valuetimeline.h"
#include "render/graphicsman.h"

// Descriptive name: How opaque the trail is, from its newest end.
extern float kTrailFade[TRAIL_LENGTH + 1];

// Descriptive name: a vertex takes its position, and its colour in 0-128 steps from one with the alpha first.
inline void setVertex(tBxVertex& vertex, const tBoarderRenderVector& colour, const t4Vector& position)
{
    vertex.R = static_cast<int>(colour.Values[1] * 128.0f);
    vertex.G = static_cast<int>(colour.Values[2] * 128.0f);
    vertex.B = static_cast<int>(colour.Values[3] * 128.0f);
    vertex.A = static_cast<int>(colour.Values[0] * 128.0f);
    vertex.Position = position;
}
#endif

INCLUDE_ASM("render/valuetimeline", draw__20tBoarderRenderRecordP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// Draws the trail as two strips, each from the newest matrix back through the ring.
void tBoarderRenderRecord::draw(tBoarderRenderMatrix* newest)
{
    tBoarderRenderVector colour = Colour;
    tBxVertex vertices[2 * (TRAIL_LENGTH + 1)];
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (cAppMan::TheAppMan->EffectsLoader) {
        graphics->SetTexture(cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_BLNK], 0);
    } else {
        graphics->SetTexture(-1, 0);
    }
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    graphics->SetDepthMask(1);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetAlphaSort(GM_ALPHASORT_KEY, 0);

    int count = 0;
    const float* fade = &kTrailFade[TRAIL_LENGTH - Count];
    colour.Values[0] = fade[0];
    setVertex(vertices[count++], colour, newest->Row0);
    setVertex(vertices[count++], Colour, newest->Row1);
    int slot = NextSlot - 1;
    for (int i = 0; i < Count; i++) {
        colour.Values[0] = fade[i];
        if (slot < 0) {
            slot = TRAIL_LENGTH - 1;
        }
        setVertex(vertices[count++], colour, Matrices[slot].Row0);
        setVertex(vertices[count++], Colour, Matrices[slot].Row1);
        slot--;
    }
    graphics->DrawMenuStrip(count, vertices, 0);

    count = 0;
    fade = &kTrailFade[TRAIL_LENGTH - Count];
    colour.Values[0] = fade[0];
    setVertex(vertices[count++], colour, newest->Row2);
    setVertex(vertices[count++], Colour, newest->Row3);
    int secondSlot = NextSlot - 1;
    for (int i = 0; i < Count; i++) {
        colour.Values[0] = fade[i];
        if (secondSlot < 0) {
            secondSlot = TRAIL_LENGTH - 1;
        }
        setVertex(vertices[count++], colour, Matrices[secondSlot].Row2);
        setVertex(vertices[count++], Colour, Matrices[secondSlot].Row3);
        secondSlot--;
    }
    graphics->DrawMenuStrip(count, vertices, 0);

    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetAlphaSort(GM_ALPHASORT_FIRST, 0);
}
#endif

INCLUDE_ASM("render/valuetimeline", __14cValueTimeline);
#ifdef SKIP_ASM
cValueTimeline::cValueTimeline()
{
}
#endif

INCLUDE_ASM("render/valuetimeline", _$_14cValueTimeline);
#ifdef SKIP_ASM
cValueTimeline::~cValueTimeline()
{
}
#endif

INCLUDE_ASM("render/valuetimeline", update__14cValueTimeline);
#ifdef SKIP_ASM
bool cValueTimeline::update()
{
    int count = 0;
    Frames++;
    if (Rate > 1.0f) {
        count = Frames % static_cast<int>(Rate) == 0;
    } else if (Rate > 0.0f) {
        count = static_cast<int>(1.0f / Rate);
    }
    if (Type == TIMELINE_WAVE || Type == TIMELINE_LINE) {
        count = 1;
    }
    for (int i = 0; i < count; i++) {
        Count++;
    }
    return Count >= End;
}
#endif

INCLUDE_ASM("render/valuetimeline", getValue__14cValueTimeline);
#ifdef SKIP_ASM
float cValueTimeline::getValue()
{
    switch (Type) {
    case TIMELINE_UP:
        return static_cast<float>(Base + Count);
    case TIMELINE_DOWN:
        return static_cast<float>(Base - Count);
    case TIMELINE_WAVE: {
        float end = static_cast<float>(End) / 1000.0f;
        float base = static_cast<float>(Base) / 1000.0f;
        float wave = fSin(static_cast<float>(Count) / Rate * 6.28318f);
        float middle = (end + base) * 0.5f;
        float level = middle + wave * (end - middle);
        if (Count == 0) {
            return 0.0f;
        }
        return level;
    }
    case TIMELINE_LINE: {
        float end = static_cast<float>(End) / 1000.0f;
        float base = static_cast<float>(Base) / 1000.0f;
        float range = end - base;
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

INCLUDE_ASM("render/valuetimeline", __14cValueSequence);
#ifdef SKIP_ASM
cValueSequence::cValueSequence()
{
    reset();
}
#endif

INCLUDE_ASM("render/valuetimeline", _$_14cValueSequence);
#ifdef SKIP_ASM
cValueSequence::~cValueSequence()
{
}
#endif

INCLUDE_ASM("render/valuetimeline", addRecord__14cValueSequenceiiiiii);
#ifdef SKIP_ASM
void cValueSequence::addRecord(int id, int start, int rate, int type, int base, int end)
{
    Finished = 0;
    Records[NumRecords].Id = id;
    Records[NumRecords].Start = start;
    Records[NumRecords].Base = base;
    Records[NumRecords].End = end;
    Records[NumRecords].Rate = static_cast<float>(rate);
    Records[NumRecords].Type = static_cast<eValueTimelineType>(type);
    if (LastStep < Records[NumRecords].Start) {
        LastStep = Records[NumRecords].Start;
    }
    NumRecords++;
}
#endif

INCLUDE_ASM("render/valuetimeline", reset__14cValueSequence);
#ifdef SKIP_ASM
void cValueSequence::reset()
{
    Finished = 1;
    NumRecords = 0;
    Step = 0;
    LastStep = 0;
    NumActive = 0;
    for (int i = 0; i < MAX_VALUE_TIMELINES; i++) {
        Records[i].Id = -1;
        Records[i].Start = 0;
        Records[i].Frames = 0;
        Records[i].End = 0;
        Records[i].Rate = 0.0f;
        Records[i].Count = 0;
    }
}
#endif

INCLUDE_ASM("render/valuetimeline", update__14cValueSequence);
#ifdef SKIP_ASM
void cValueSequence::update()
{
    for (int i = 0; i < NumRecords; i++) {
        if (Records[i].Type == TIMELINE_WAVE) {
            if (Step >= Records[i].Start) {
                Records[i].update();
            }
        } else if (Records[i].Type == TIMELINE_LINE) {
            if (Step >= Records[i].Start) {
                Records[i].update();
            }
        } else if (Records[i].Start == Step) {
            if (Records[i].update()) {
                NumActive--;
            }
        }
    }
    advanceStep();
}
#endif

INCLUDE_ASM("render/valuetimeline", advanceStep__14cValueSequence);
#ifdef SKIP_ASM
void cValueSequence::advanceStep()
{
    if (NumActive == 0 && !Finished) {
        Step++;
        for (int i = 0; i < MAX_VALUE_TIMELINES; i++) {
            if (Records[i].Start == Step && !(Records[i].Type == TIMELINE_WAVE || Records[i].Type == TIMELINE_LINE)) {
                NumActive++;
            }
        }
        if (NumActive == 0 && Step > LastStep) {
            Finished = 1;
        }
    }
}
#endif

INCLUDE_ASM("render/valuetimeline", getCount__14cValueSequencei);
#ifdef SKIP_ASM
int cValueSequence::getCount(int id)
{
    for (int i = 0; i < MAX_VALUE_TIMELINES; i++) {
        if (Records[i].Id == id) {
            return Records[i].Count;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("render/valuetimeline", getValue__14cValueSequencei);
#ifdef SKIP_ASM
float cValueSequence::getValue(int id)
{
    for (int i = 0; i < MAX_VALUE_TIMELINES; i++) {
        if (Records[i].Id == id) {
            return Records[i].getValue();
        }
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("render/valuetimeline", func_001F14E0);

// How opaque the trail is, from its newest end: TRAIL_LENGTH + 1 values.
float kTrailFade[8] = { 0.65f, 0.45499998f, 0.31849998f, 0.22294998f, 0.15606499f, 0.10924549f, 0.07647184f, 0.0f };

INCLUDE_RODATA("render/valuetimeline", D_00394B08);
