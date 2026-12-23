#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/boardersequence.h"
#include "sound/bxaudio.h"

// descriptive name
struct tRiderSequenceInfo {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ int UpdateType;
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ int Layer;
    /* 0x14 */ char Unknown14[8];
};
extern tRiderSequenceInfo D_00325FA8[];
extern int D_00379180[];
extern int D_003791D0[][2];
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F060);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F300__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 81.1%, see doc/problematic_functions.md
void cAIUnknown46C0::func_0015F300(cBoarderSequence* sequence)
{
    for (int i = 0; i < 4; i++) {
        tSequenceAnim* anim = sequence->Animations[0];
        if ((sequence->SoundFlags >> i) & 1) {
            D_00343050->func_00235780(Unknown24, anim->Frames->Unknown1C[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F390__14cAIUnknown46C0f);
#ifdef SKIP_ASM
// 69.2%, see doc/problematic_functions.md
void cAIUnknown46C0::func_0015F390(float value)
{
    for (int i = 0; i < 3; i++) {
        tSkelSequenceList& layer = Layers[i];
        for (cSkelSequence* node = layer.Head.Next; node != &layer.Tail; node = node->Next) {
            func_0015F440(static_cast<cBoarderSequence*>(node), value);
        }
    }
    func_0015F7C8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F440__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F440(cBoarderSequence* sequence, float delta)
{
    switch (D_00325FA8[sequence->Id].UpdateType) {
    case 0:
        func_00161340(sequence, delta);
        break;
    case 1:
        func_00161348(sequence, delta);
        break;
    case 2:
        func_00161350(sequence, delta);
        break;
    case 3:
        func_00161358(sequence, delta);
        break;
    case 4:
        func_00160680(sequence, delta);
        break;
    case 5:
        func_001605A0(sequence, delta);
        break;
    case 6:
        func_00161300(sequence);
        break;
    case 7:
        func_00161118(sequence, delta);
        break;
    case 8:
        func_00160140(sequence);
        break;
    case 9:
        func_001601D0(sequence);
        break;
    case 10:
        func_00160B20(sequence);
        break;
    case 11:
        func_00160AF0(sequence);
        break;
    }
    func_0015F300(sequence);
    sequence->unknownSlot2();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F5B8);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F700__14cAIUnknown46C0);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F7C8__14cAIUnknown46C0);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FA40);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FB08);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FBB8);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FCF8__14cAIUnknown46C0iii);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FDD0__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_0015FDD0(int layer)
{
    return SequenceIds[layer];
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FDE0);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FE70__14cAIUnknown46C0i);
#ifdef SKIP_ASM
float cAIUnknown46C0::func_0015FE70(int layer)
{
    cBoarderSequence* sequence = Layers[layer].func_0015A6C8(SequenceIds[layer]);
    if (!sequence) {
        return 1.0f;
    }
    return sequence->func_00159E80();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FEC8__14cAIUnknown46C0i);
#ifdef SKIP_ASM
// 86.7%, see doc/problematic_functions.md
float cAIUnknown46C0::func_0015FEC8(int layer)
{
    cBoarderSequence* sequence = Layers[layer].func_0015A6C8(SequenceIds[layer]);
    if (!sequence) {
        return 0.0f;
    }
    return sequence->Animations[0]->Frames->Count / (sequence->Unknown10 * 30.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FF40__14cAIUnknown46C0i);
#ifdef SKIP_ASM
// 93.3%, see doc/problematic_functions.md
int cAIUnknown46C0::func_0015FF40(int layer)
{
    cBoarderSequence* sequence = Layers[layer].func_0015A6C8(SequenceIds[layer]);
    if (sequence) {
        return sequence->Frame >= sequence->Animations[0]->Frames->Count - 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FFB8__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_0015FFB8(int bit, int layer)
{
    cBoarderSequence* sequence = Layers[layer].func_0015A6C8(SequenceIds[layer]);
    return (sequence->Flags74 >> (bit - 1)) & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160008__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00160008(int bit, int layer)
{
    cBoarderSequence* sequence = Layers[layer].func_0015A6C8(SequenceIds[layer]);
    return (sequence->Flags75 >> (bit - 1)) & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160058__14cAIUnknown46C0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00160058(cBxReplayFrame* frame)
{
    StateSize = 0x24;
    StateMarker = 0xDEADBEF6;
    frame->write(reinterpret_cast<const char*>(this), 0x24);
    for (int i = 0; i < 3; i++) {
        Layers[i].func_0015A798(frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001600D0__14cAIUnknown46C0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_001600D0(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x24);
    for (int i = 0; i < 3; i++) {
        Layers[i].func_00203C20();
        Layers[i].func_0015A818(frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160140__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 94.4%, see doc/problematic_functions.md
void cAIUnknown46C0::func_00160140(cBoarderSequence* sequence)
{
    float progress = Unknown24->Unknown1F0.Vector.X;
    sequence->func_00159BB8(0, D_00379180[Unknown24->Unknown420]);
    sequence->Weights[0] = 1.0f;
    sequence->Count = 1;
    sequence->Frame = progress * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001601D0__14cAIUnknown46C0P16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015F060", func_001605A0__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
// 98.2%, see doc/problematic_functions.md
void cAIUnknown46C0::func_001605A0(cBoarderSequence* sequence, float delta)
{
    int index = Unknown24->Unknown420;
    float weight = Unknown24->Unknown208.Vector.X;
    sequence->func_00159BB8(0, D_003791D0[index][0]);
    sequence->Count = 1;
    sequence->Weights[0] = 1.0f - weight;
    sequence->func_0015A030(delta);
    sequence->func_00159BB8(1, D_003791D0[index][1]);
    sequence->Weights[1] = weight;
    float progress = sequence->func_00159E80();
    sequence->Count = 2;
    sequence->Frame1 = progress * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160680__14cAIUnknown46C0P16cBoarderSequencef);

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160AF0__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
void cAIUnknown46C0::func_00160AF0(cBoarderSequence* sequence)
{
    sequence->Frame = Unknown24->Unknown238.Vector.X * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160B20__14cAIUnknown46C0P16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161118__14cAIUnknown46C0P16cBoarderSequencef);

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161300__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 87.5%, see doc/problematic_functions.md
void cAIUnknown46C0::func_00161300(cBoarderSequence* sequence)
{
    sequence->Frame = (1.0f - Unknown24->Unknown208.Vector.X) * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161340__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00161340(cBoarderSequence* sequence, float delta)
{
    sequence->func_0015A030(delta);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161348__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00161348(cBoarderSequence* sequence, float delta)
{
    sequence->func_0015A030(delta);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161350__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00161350(cBoarderSequence* sequence, float delta)
{
    sequence->func_0015A030(delta);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161358__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00161358(cBoarderSequence* sequence, float delta)
{
    sequence->func_0015A030(delta);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161360__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 58.8%, see doc/problematic_functions.md
void cAIUnknown46C0::func_00161360(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    func_0015FCF8(0x202, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001613A0__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 67.3%, see doc/problematic_functions.md
void cAIUnknown46C0::func_001613A0(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    cBoarder* rider = Unknown24;
    rider->Unknown1FC.Vector.X = 0.0f;
    rider->Unknown1FC.Vector.Y = 0.0f;
    rider->Unknown1FC.Vector.Z = 0.0f;
    rider->Unknown208.Vector.X = 0.0f;
    rider->Unknown208.Vector.Y = 0.0f;
    rider->Unknown208.Vector.Z = 0.0f;
    func_0015FCF8(0x1FF, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161400);
