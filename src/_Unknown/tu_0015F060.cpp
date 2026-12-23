#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "math/eamath.h"
#include "ai/boardersequence.h"
#include "sound/bxaudio.h"
#include "_Unknown/tu_0015ADA8.h"

// The animations of a rider's ride style: what each number is for is unknown.
extern const int D_00379190[][5];
extern const int D_003791E8[][10];
extern const int D_00379260[][10][5];
extern const int D_003794B8[][6][5];
extern const int D_00379180[];
extern const int D_003791D0[][2];

// Descriptive name: used by the two functions that blend by the direction of a pair of rider values. bracket of
// math/eamath.h has other branches: with it both get worse.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

// Descriptive names: the first sequence of a layer, and the node that ends it. Inlined in retail: written in place,
// func_0015F700 drops to 93.6%, because the layer and the output pointer swap registers.
static inline cSkelSequence* getHead(tSkelSequenceList* list) { return list->Head.Next; }
static inline cSkelSequence* getTail(tSkelSequenceList* list) { return &list->Tail; }
#endif

INCLUDE_RODATA("_Unknown/tu_0015F060", D_00379100);

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F060__14cAIUnknown46C0P16cBoarderSequenceP17tSkelSequenceListiii);
#ifdef SKIP_ASM
// 97.2%, see doc/problematic_functions.md
int cAIUnknown46C0::func_0015F060(cBoarderSequence* sequence, tSkelSequenceList* list, int id, int offset, int start)
{
    int animation = func_0015ADA8(id, Unknown24);
    if (animation == 0x585) {
        sequence->unknownSlot0();
        return 0x300;
    }
    tRiderSequenceInfo* info = &D_00325FA8[id];
    sequence->Unknown68 = 1;
    sequence->Id = id;
    sequence->Unknown28 = 1;
    sequence->func_00159BB8(0, animation);
    sequence->Unknown64 = Unknown014;
    sequence->Unknown14 = Unknown020;
    sequence->Count = 1;
    sequence->Unknown18 = Unknown01C;
    int frame = 0;
    switch (start) {
    case 1:
        if (sequence->Animations[0]->Frames->Marks[0] != 0xFFFF) {
            frame = sequence->Animations[0]->Frames->Marks[0];
        }
        break;
    case 2:
        if (sequence->Animations[0]->Frames->Marks[1] != 0xFFFF) {
            frame = sequence->Animations[0]->Frames->Marks[1];
        }
        break;
    case 3:
        if (sequence->Animations[0]->Frames->Marks[2] != 0xFFFF) {
            frame = sequence->Animations[0]->Frames->Marks[2];
        }
        break;
    case 4:
        if (sequence->Animations[0]->Frames->Marks[3] != 0xFFFF) {
            frame = sequence->Animations[0]->Frames->Marks[3];
        }
        break;
    case 6:
        frame = sequence->Animations[0]->Frames->Count - 1;
        break;
    case 5:
        break;
    }
    frame += offset;
    float time = frame;
    sequence->Frames[0] = time < 0.0f ? 0.0f : time;
    sequence->Unknown10 = Unknown018;
    switch (info->UpdateType) {
    case 1:
        sequence->Unknown60 = sequence->Animations[0]->Frames->Marks[1];
        break;
    case 2:
        sequence->Unknown60 = sequence->Animations[0]->Frames->Count - 1;
        break;
    case 3:
        sequence->Unknown20 = 1;
        break;
    }
    sequence->Unknown08 = 1.0f;
    sequence->func_0015A330(info->Unknown18);
    int frames = info->Unknown14;
    if (frames == 0) {
        list->func_00203C20();
        func_0015F020();
    } else if (list == &Layers[1] || list->Head.Next != &list->Tail) {
        list->func_0015A760();
        list->func_0015A600(frames);
        sequence->Unknown08 = 0.0f;
        sequence->func_00159E38(frames);
    }
    list->func_00203AE0(sequence);
    return id;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F300__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F300(cBoarderSequence* sequence)
{
    for (int i = 0; i < 4; i++) {
        if ((sequence->SoundFlags >> i) & 1) {
            D_00343050->func_00235780(Unknown24, sequence->Animations[0]->Frames->Unknown1C[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F390__14cAIUnknown46C0f);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F390(float value)
{
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = &(Layers + i)->Tail;
        for (cSkelSequence* node = (Layers + i)->Head.Next; node != end; node = node->Next) {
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

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F5B8__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F5B8(cBoarderSequence* sequence)
{
    int id = sequence->Id;
    int layer = D_00325FA8[id].Layer;
    if (sequence->Unknown68) {
        switch (D_00325FA8[id].EndType) {
        case 0:
            SequenceIds[layer] = func_00161640(sequence, id);
            break;
        case 1:
            SequenceIds[layer] = func_001613A0(sequence);
            break;
        case 2:
            SequenceIds[layer] = func_00161528(sequence);
            break;
        case 3:
            SequenceIds[layer] = func_00161360(sequence);
            break;
        case 4:
            SequenceIds[layer] = func_00161400(sequence);
            break;
        case 5:
            SequenceIds[layer] = func_00161568(sequence);
            break;
        case 6:
            SequenceIds[layer] = func_001615A8(sequence);
            break;
        case 7:
            SequenceIds[layer] = func_001615E8(sequence);
            break;
        }
    } else {
        Layers[layer].func_00203BD8(sequence);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F700__14cAIUnknown46C0);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_0015F700()
{
    cBoarderSequence* ended[12];
    int count = 0;
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = getTail(&Layers[i]);
        for (cSkelSequence* node = getHead(&Layers[i]); node != end; node = node->Next) {
            if (node->Unknown24) {
                ended[count++] = static_cast<cBoarderSequence*>(node);
            }
        }
    }
    for (int j = 0; j < count; j++) {
        func_0015F5B8(ended[j]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015F7C8__14cAIUnknown46C0);
#ifdef SKIP_ASM
// 94.4%, see doc/problematic_functions.md
void cAIUnknown46C0::func_0015F7C8()
{
    cBoarderSequence* sequences[12];
    cBoarderSequence* sequence;
    int count = 0;
    for (int i = 0; i < 3; i++) {
        cSkelSequence* end = getTail(&Layers[i]);
        for (sequence = static_cast<cBoarderSequence*>(getHead(&Layers[i])); sequence != end;
             sequence = static_cast<cBoarderSequence*>(sequence->Next)) {
            if (sequence->Unknown08 > 0.0f) {
                sequences[count++] = sequence;
            }
        }
    }
    for (int i = 0; i < Unknown24->Unknown79C.Unknown20; i++) {
        cAIUnknown7C0* skeleton = &Unknown24->Unknown79C.Unknown24[i];
        int id = skeleton->Unknown384;
        skeleton->func_00202868();
        for (int j = 0; j < count; j++) {
            sequence = sequences[j];
            for (int k = 0; k < sequence->Count; k++) {
                tSequenceAnim* anim = sequence->Animations[k];
                if (sequence->Weights[k] != 0.0f) {
                    for (int m = 0; m < anim->Frames->ChildCount; m++) {
                        tSequenceAnim* child = anim->Children[m];
                        if (child->Frames->Unknown08 == id) {
                            skeleton->func_00202930(child, sequence->Frames[k], sequence->Weights[k] * sequence->Unknown08,
                                                    sequence->Unknown64, sequence->Unknown14, sequence->Unknown18);
                        }
                    }
                }
            }
        }
        skeleton->func_00202990();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FA40__14cAIUnknown46C0i);
#ifdef SKIP_ASM
t4Vector cAIUnknown46C0::func_0015FA40(int layer)
{
    int sequence = func_0015ADA8(SequenceIds[layer], Unknown24);
    tAnimKey key = D_003211A8.func_00158D68(sequence);
    t4Vector position;
    D_003211A8.getPosition(key, position);
    position *= Unknown24->Unknown464->Unknown60;
    return position;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FB08__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_0015FB08(int id)
{
    int sequence = func_0015ADA8(id, Unknown24);
    tAnimKey key = D_003211A8.func_00158D68(sequence);
    for (int i = 0; i < 4; i++) {
        int mark = D_003211A8.getMark(key, i);
        if (mark >= 0) {
            return mark;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FBB8__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
// Sets the first mark an animation has; -1 clears them all.
void cAIUnknown46C0::func_0015FBB8(int id, int mark)
{
    int sequence = func_0015ADA8(id, Unknown24);
    tAnimKey key = D_003211A8.func_00158D68(sequence);
    for (int i = 0; i < 4; i++) {
        if (D_003211A8.getMark(key, i) >= 0) {
            D_003211A8.setMark(key, i, mark);
            break;
        }
    }
    if (mark == -1) {
        for (int i = 0; i < 4; i++) {
            D_003211A8.setMark(key, i, -1);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FCF8__14cAIUnknown46C0iii);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_0015FCF8(int id, int arg, int frames)
{
    int layer = D_00325FA8[id].Layer;
    tSkelSequenceList* list = &Layers[layer];
    SequenceIds[layer] = func_0015F060(list->func_0015A700(), list, id, arg, frames);
    D_00343050->func_00235778(func_0015EEC0(layer));
    return SequenceIds[layer];
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FDD0__14cAIUnknown46C0i);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_0015FDD0(int layer)
{
    return SequenceIds[layer];
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_0015FDE0__14cAIUnknown46C0ii);
#ifdef SKIP_ASM
float cAIUnknown46C0::func_0015FDE0(int mark, int layer)
{
    int sequence = func_0015ADA8(SequenceIds[layer], Unknown24);
    tAnimKey key = D_003211A8.func_00158D68(sequence);
    return D_003211A8.getMarkTime(key, mark - 1);
}
#endif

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
int cAIUnknown46C0::func_0015FF40(int layer)
{
    cBoarderSequence* sequence = Layers[layer].func_0015A6C8(SequenceIds[layer]);
    if (sequence) {
        return sequence->hasEnded();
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
void cAIUnknown46C0::func_00160140(cBoarderSequence* sequence)
{
    float progress = Unknown24->Unknown1F0.X;
    sequence->func_00159BB8(0, D_00379180[Unknown24->Unknown420]);
    sequence->Weights[0] = 1.0f;
    sequence->Count = 1;
    sequence->Frames[0] = progress * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001601D0__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
void cAIUnknown46C0::func_001601D0(cBoarderSequence* sequence)
{
    float x = Unknown24->Unknown27C;
    int style = Unknown24->Unknown420;
    float y = Unknown24->Unknown280;
    if (x == 0.0f && y == 0.0f) {
        sequence->func_00159BB8(0, D_00379190[style][4]);
        sequence->Frames[0] = 0.0f;
        sequence->Weights[0] = 1.0f;
        sequence->Count = 1;
        return;
    }
    float angle = Unknown24->Unknown1B4 ? EA::Math::fATan2(-y, -x) : EA::Math::fATan2(y, x);
    float rest;
    if (angle >= 1.5707964f) {
        rest = angle - 1.5707964f;
        sequence->func_00159BB8(0, D_00379190[style][0]);
        sequence->func_00159BB8(1, D_00379190[style][2]);
    } else if (angle >= 0.0f) {
        rest = angle - 0.0f;
        sequence->func_00159BB8(0, D_00379190[style][2]);
        sequence->func_00159BB8(1, D_00379190[style][1]);
    } else if (angle <= -1.5707964f) {
        rest = angle - -1.5707964f;
        sequence->func_00159BB8(0, D_00379190[style][0]);
        sequence->func_00159BB8(1, D_00379190[style][3]);
    } else {
        rest = angle - 0.0f;
        sequence->func_00159BB8(0, D_00379190[style][3]);
        sequence->func_00159BB8(1, D_00379190[style][1]);
    }
    float length = EA::Math::fSqrt(y * y + x * x);
    length = clamp(length, 0.0f, 1.0f);
    float weight = EA::Math::fAbs(rest) * 0.63661977f;
    sequence->Count = 2;
    sequence->Weights[0] = weight;
    sequence->Weights[1] = 1.0f - weight;
    sequence->Frames[0] = length * (sequence->Animations[0]->Frames->Count - 1);
    sequence->Frames[1] = length * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001605A0__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_001605A0(cBoarderSequence* sequence, float delta)
{
    int index = Unknown24->Unknown420;
    float weight = Unknown24->Unknown208.X;
    sequence->func_00159BB8(0, D_003791D0[index][0]);
    sequence->Count = 1;
    sequence->Weights[0] = 1.0f - weight;
    sequence->func_0015A030(delta);
    sequence->func_00159BB8(1, D_003791D0[index][1]);
    sequence->Weights[1] = weight;
    float progress = sequence->func_00159E80();
    sequence->Count = 2;
    sequence->Frames[1] = progress * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160680__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00160680(cBoarderSequence* sequence, float delta)
{
    float x = Unknown24->Unknown268.X;
    float lengthX = EA::Math::fAbs(x);
    float y = Unknown24->Unknown1FC.X;
    float lengthY = EA::Math::fAbs(y);
    float blend = Unknown24->Unknown208.X;
    int style = Unknown24->Unknown420;
    if (Unknown24->Unknown1B4) {
        y = -y;
        x = -x;
    }
    if (x == 0.0f && lengthY == 0.0f && (style != 2 || blend == 1.0f || blend == 0.0f)) {
        sequence->Count = 2;
        sequence->Weights[0] = 1.0f - blend;
        sequence->Weights[1] = blend;
        sequence->func_00159BB8(0, D_003791E8[style][4]);
        sequence->func_00159BB8(1, D_003791E8[style][5]);
        sequence->Unknown20 = 1;
        sequence->func_0015A030(delta);
        return;
    }
    if (lengthY == 0.0f) {
        if (style == 2) {
            float twice = blend * 2.0f;
            if (blend < 0.5f) {
                sequence->Weights[0] = 1.0f - twice;
                sequence->Weights[1] = twice;
                if (x > 0.0f) {
                    sequence->func_00159BB8(0, D_003791E8[2][1]);
                    sequence->func_00159BB8(1, D_003791E8[2][9]);
                } else {
                    sequence->func_00159BB8(0, D_003791E8[2][0]);
                    sequence->func_00159BB8(1, D_003791E8[2][8]);
                }
            } else {
                sequence->Weights[0] = 2.0f - twice;
                sequence->Weights[1] = twice - 1.0f;
                if (x > 0.0f) {
                    sequence->func_00159BB8(0, D_003791E8[2][9]);
                    sequence->func_00159BB8(1, D_003791E8[2][3]);
                } else {
                    sequence->func_00159BB8(0, D_003791E8[2][8]);
                    sequence->func_00159BB8(1, D_003791E8[2][2]);
                }
            }
        } else {
            sequence->Weights[0] = 1.0f - blend;
            sequence->Weights[1] = blend;
            if (x > 0.0f) {
                sequence->func_00159BB8(0, D_003791E8[style][1]);
                sequence->func_00159BB8(1, D_003791E8[style][3]);
            } else {
                sequence->func_00159BB8(0, D_003791E8[style][0]);
                sequence->func_00159BB8(1, D_003791E8[style][2]);
            }
        }
        sequence->Count = 2;
        sequence->Frames[0] = lengthX * (sequence->Animations[0]->Frames->Count - 1);
        sequence->Frames[1] = lengthX * (sequence->Animations[1]->Frames->Count - 1);
    } else {
        sequence->Count = 2;
        sequence->Weights[0] = 1.0f - lengthY;
        sequence->Weights[1] = lengthY;
        if (x > 0.0f) {
            sequence->func_00159BB8(0, D_003791E8[style][1]);
        } else {
            sequence->func_00159BB8(0, D_003791E8[style][0]);
        }
        if (y > 0.0f) {
            sequence->func_00159BB8(1, D_003791E8[style][6]);
        } else {
            sequence->func_00159BB8(1, D_003791E8[style][7]);
        }
        sequence->Frames[0] = lengthX * (sequence->Animations[0]->Frames->Count - 1);
        sequence->Frames[1] = lengthY * (sequence->Animations[1]->Frames->Count - 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160AF0__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00160AF0(cBoarderSequence* sequence)
{
    sequence->Frames[0] = Unknown24->Unknown238.X * (sequence->Animations[0]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00160B20__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
void cAIUnknown46C0::func_00160B20(cBoarderSequence* sequence)
{
    float x = Unknown24->Unknown220.X;
    int index = Unknown24->Unknown1DC;
    float blend = Unknown24->Unknown208.X;
    float y = Unknown24->Unknown22C.X;
    int style = Unknown24->Unknown420;
    if (x == 0.0f && y == 0.0f) {
        sequence->func_00159BB8(0, D_00379260[style][0][index]);
        sequence->Frames[0] = 0.0f;
        sequence->Weights[0] = 1.0f - blend;
        sequence->func_00159BB8(1, D_00379260[style][1][index]);
        sequence->Count = 2;
        sequence->Weights[1] = blend;
        sequence->Frames[1] = blend * (sequence->Animations[1]->Frames->Count - 1);
        return;
    }
    float angle = Unknown24->Unknown1B4 ? EA::Math::fATan2(-y, -x) : EA::Math::fATan2(y, x);
    float rest;
    if (angle >= 2.3561945f) {
        rest = angle - 2.3561945f;
        sequence->func_00159BB8(0, D_00379260[style][2][index]);
        sequence->func_00159BB8(1, D_00379260[style][3][index]);
    } else if (angle >= 1.5707964f) {
        rest = angle - 1.5707964f;
        sequence->func_00159BB8(0, D_00379260[style][3][index]);
        sequence->func_00159BB8(1, D_00379260[style][4][index]);
    } else if (angle >= 0.7853982f) {
        rest = angle - 0.7853982f;
        sequence->func_00159BB8(0, D_00379260[style][4][index]);
        sequence->func_00159BB8(1, D_00379260[style][5][index]);
    } else if (angle >= 0.0f) {
        rest = angle - 0.0f;
        sequence->func_00159BB8(0, D_00379260[style][5][index]);
        sequence->func_00159BB8(1, D_00379260[style][6][index]);
    } else if (angle <= -2.3561945f) {
        rest = angle - -2.3561945f;
        sequence->func_00159BB8(0, D_00379260[style][2][index]);
        sequence->func_00159BB8(1, D_00379260[style][9][index]);
    } else if (angle <= -1.5707964f) {
        rest = angle - -1.5707964f;
        sequence->func_00159BB8(0, D_00379260[style][9][index]);
        sequence->func_00159BB8(1, D_00379260[style][8][index]);
    } else if (angle <= -0.7853982f) {
        rest = angle - -0.7853982f;
        sequence->func_00159BB8(0, D_00379260[style][8][index]);
        sequence->func_00159BB8(1, D_00379260[style][7][index]);
    } else {
        rest = angle - 0.0f;
        sequence->func_00159BB8(0, D_00379260[style][7][index]);
        sequence->func_00159BB8(1, D_00379260[style][6][index]);
    }
    float length = EA::Math::fSqrt(y * y + x * x);
    length = clamp(length, 0.0f, 1.0f);
    float weight = EA::Math::fAbs(rest) * 1.2732395f;
    sequence->Frames[0] = length * (sequence->Animations[0]->Frames->Count - 1);
    sequence->Weights[0] = blend * weight;
    sequence->Frames[1] = length * (sequence->Animations[1]->Frames->Count - 1);
    sequence->Weights[1] = blend * (1.0f - weight);
    sequence->func_00159BB8(2, D_00379260[style][0][index]);
    sequence->Count = 3;
    sequence->Frames[2] = 0.0f;
    sequence->Weights[2] = 1.0f - blend;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161118__14cAIUnknown46C0P16cBoarderSequencef);
#ifdef SKIP_ASM
// 96.2%, see doc/problematic_functions.md
void cAIUnknown46C0::func_00161118(cBoarderSequence* sequence, float delta)
{
    float weight = Unknown24->Unknown208.X;
    float speed = Unknown24->Unknown214.X;
    float amount = EA::Math::fAbs(speed);
    int style = Unknown24->Unknown420;
    int kind = Unknown24->Unknown1DC;
    sequence->Count = 2;
    sequence->Weights[0] = 1.0f - weight;
    sequence->Weights[1] = weight;
    if (amount == 0.0f || kind == 1 || kind == 2) {
        sequence->func_00159BB8(0, D_003794B8[style][4][kind]);
        sequence->func_00159BB8(1, D_003794B8[style][5][kind]);
        sequence->Unknown20 = 1;
        sequence->func_0015A030(delta);
        return;
    }
    if (speed > 0.0f) {
        sequence->func_00159BB8(0, D_003794B8[style][0][kind]);
        sequence->func_00159BB8(1, D_003794B8[style][1][kind]);
    } else {
        sequence->func_00159BB8(0, D_003794B8[style][2][kind]);
        sequence->func_00159BB8(1, D_003794B8[style][3][kind]);
    }
    sequence->Frames[0] = amount * (sequence->Animations[0]->Frames->Count - 1);
    sequence->Frames[1] = amount * (sequence->Animations[1]->Frames->Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161300__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
void cAIUnknown46C0::func_00161300(cBoarderSequence* sequence)
{
    sequence->Frames[0] = (1.0f - Unknown24->Unknown208.X) * (sequence->Animations[0]->Frames->Count - 1);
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
int cAIUnknown46C0::func_00161360(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return func_0015FCF8(0x202, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001613A0__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_001613A0(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    cBoarder* rider = Unknown24;
    rider->Unknown1FC.clear();
    rider->Unknown208.clear();
    return func_0015FCF8(0x1FF, 0, 5);
}
#endif

// Animations, picked by trick or style (see above).
extern const int D_00379180[4] = {
    0x51, 0x159, 0x261, 0,
};

// Animations by style (see above).
extern const int D_00379190[3][5] = {
    { 0x1D, 0x1E, 0x1C, 0x1B, 0x51 },
    { 0x124, 0x125, 0x123, 0x122, 0x159 },
    { 0x22B, 0x22C, 0x22A, 0x229, 0x261 },
};

// Animations by style (see above).
extern const int D_003791D0[3][2] = {
    { 0x70, 0x88 },
    { 0x178, 0x190 },
    { 0x285, 0x285 },
};

// Animations by style (see above).
extern const int D_003791E8[3][10] = {
    { 0x85, 0x84, 0x87, 0x86, 0x72, 0x73, 0x6F, 0x6E, 0x585, 0x585 },
    { 0x18D, 0x18C, 0x18F, 0x18E, 0x17A, 0x17B, 0x177, 0x176, 0x585, 0x585 },
    { 0x29A, 0x299, 0x29C, 0x29B, 0x287, 0x288, 0x284, 0x283, 0x27E, 0x27F },
};

// Animations by style (see above).
extern const int D_00379260[3][10][5] = {
    {
        { 0x85, 0x85, 0x85, 0x8C, 0x89 },
        { 0x71, 0x71, 0x71, 0x8C, 0x89 },
        { 0x58, 0x58, 0x58, 0xA4, 0xA8 },
        { 0x55, 0x55, 0x55, 0xA4, 0xA8 },
        { 0x53, 0x53, 0x53, 0xA1, 0xA6 },
        { 0x54, 0x54, 0x54, 0xA3, 0xA7 },
        { 0x59, 0x59, 0x59, 0xA3, 0xA7 },
        { 0x56, 0x56, 0x56, 0xA3, 0xA7 },
        { 0x52, 0x52, 0x52, 0xA2, 0xA5 },
        { 0x57, 0x57, 0x57, 0xA4, 0xA8 },
    },
    {
        { 0x18D, 0x18D, 0x18D, 0x194, 0x191 },
        { 0x179, 0x179, 0x179, 0x194, 0x191 },
        { 0x160, 0x160, 0x160, 0x1AC, 0x1B0 },
        { 0x15D, 0x15D, 0x15D, 0x1AC, 0x1B0 },
        { 0x15B, 0x15B, 0x15B, 0x1A9, 0x1AE },
        { 0x15C, 0x15C, 0x15C, 0x1AB, 0x1AF },
        { 0x161, 0x161, 0x161, 0x1AB, 0x1AF },
        { 0x15E, 0x15E, 0x15E, 0x1AB, 0x1AF },
        { 0x15A, 0x15A, 0x15A, 0x1AA, 0x1AD },
        { 0x15F, 0x15F, 0x15F, 0x1AC, 0x1B0 },
    },
    {
        { 0x29A, 0x29A, 0x29A, 0x2A1, 0x29E },
        { 0x286, 0x286, 0x286, 0x2A1, 0x29E },
        { 0x268, 0x268, 0x268, 0x2B9, 0x2BD },
        { 0x265, 0x265, 0x265, 0x2B9, 0x2BD },
        { 0x263, 0x263, 0x263, 0x2B6, 0x2BB },
        { 0x264, 0x264, 0x264, 0x2B8, 0x2BC },
        { 0x269, 0x269, 0x269, 0x2B8, 0x2BC },
        { 0x266, 0x266, 0x266, 0x2B8, 0x2BC },
        { 0x262, 0x262, 0x262, 0x2B7, 0x2BA },
        { 0x267, 0x267, 0x267, 0x2B9, 0x2BD },
    },
};

// Animations by style (see above).
extern const int D_003794B8[3][6][5] = {
    {
        { 0x84, 0x8F, 0x8F, 0x8E, 0x8B },
        { 0x86, 0x96, 0x96, 0x95, 0x93 },
        { 0x85, 0x8F, 0x8F, 0x8D, 0x8A },
        { 0x87, 0x96, 0x96, 0x94, 0x92 },
        { 0x85, 0x8F, 0x8F, 0x91, 0x90 },
        { 0x87, 0x96, 0x96, 0x98, 0x97 },
    },
    {
        { 0x18C, 0x197, 0x197, 0x196, 0x193 },
        { 0x18E, 0x19E, 0x19E, 0x19D, 0x19B },
        { 0x18D, 0x197, 0x197, 0x195, 0x192 },
        { 0x18F, 0x19E, 0x19E, 0x19C, 0x19A },
        { 0x18D, 0x197, 0x197, 0x199, 0x198 },
        { 0x18F, 0x19E, 0x19E, 0x1A0, 0x19F },
    },
    {
        { 0x299, 0x2A4, 0x2A4, 0x2A3, 0x2A0 },
        { 0x29B, 0x2AB, 0x2AB, 0x2AA, 0x2A8 },
        { 0x29A, 0x2A4, 0x2A4, 0x2A2, 0x29F },
        { 0x29C, 0x2AB, 0x2AB, 0x2A9, 0x2A7 },
        { 0x29A, 0x2A4, 0x29D, 0x2A6, 0x2A5 },
        { 0x29C, 0x2AB, 0x29D, 0x2AD, 0x2AC },
    },
};

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161400__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161400(cBoarderSequence* sequence)
{
    int id = sequence->Id;
    Layers[0].func_00203BD8(sequence);
    switch (id) {
    case 0x226:
        id = func_0015FCF8(0x22E, 0, 5);
        break;
    case 0x228:
        id = func_0015FCF8(0x230, 0, 5);
        break;
    case 0x229:
        id = func_0015FCF8(0x231, 0, 5);
        break;
    case 0x22A:
        id = func_0015FCF8(0x232, 0, 5);
        break;
    case 0x22B:
        id = func_0015FCF8(0x233, 0, 5);
        break;
    case 0x22C:
        id = func_0015FCF8(0x234, 0, 5);
        break;
    case 0x22D:
        id = func_0015FCF8(0x235, 0, 5);
        break;
    case 0x271:
        id = func_0015FCF8(0x234, 0, 5);
        break;
    case 0x270:
        id = func_0015FCF8(0x235, 0, 5);
        break;
    case 0x273:
        id = func_0015FCF8(0x22E, 0, 5);
        break;
    case 0x275:
        id = func_0015FCF8(0x234, 0, 5);
        break;
    case 0x274:
        id = func_0015FCF8(0x235, 0, 5);
        break;
    case 0x227:
    case 0x272:
    case 0x276:
        id = func_0015FCF8(0x22F, 0, 5);
        break;
    case 0x277:
        id = func_0015FCF8(0x22F, 0, 5);
        break;
    }
    return id;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161528__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161528(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return func_0015FCF8(0x223, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161568__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_00161568(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return func_0015FCF8(0x2DF, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001615A8__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_001615A8(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    return func_0015FCF8(0x2DE, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_001615E8__14cAIUnknown46C0P16cBoarderSequence);
#ifdef SKIP_ASM
int cAIUnknown46C0::func_001615E8(cBoarderSequence* sequence)
{
    Layers[0].func_00203BD8(sequence);
    if (Unknown24->Unknown420 == 2) {
        return func_0015FCF8(0x202, 0, 5);
    }
    return func_0015FCF8(0x1FF, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", func_00161640__14cAIUnknown46C0P16cBoarderSequencei);
#ifdef SKIP_ASM
// Ends a sequence; the result is the id that follows, 0x300 if it's the same one.
int cAIUnknown46C0::func_00161640(cBoarderSequence* sequence, int id)
{
    int next = 0x300;
    if (id != sequence->Id) {
        next = id;
    }
    Layers[D_00325FA8[id].Layer].func_00203BD8(sequence);
    return next;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015F060", _GLOBAL_$I$func_0015F060__14cAIUnknown46C0P16cBoarderSequenceP17tSkelSequenceListiii);

INCLUDE_RODATA("_Unknown/tu_0015F060", D_00379768);

