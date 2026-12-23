#include "common.h"
#ifdef SKIP_ASM
#include "math/eamath.h"
#include "ai/boardersequence.h"
#include "realmem.h"

#include "ai/ai.h"
#include "filesys.h"
#include "math/eamath.h"
#include <stdio.h>

extern const char* D_003258B0[];
extern tAnimKey D_0039E468;
extern tAnimKey D_003BC530[0x584];
extern int D_003BDB40[0x584];
extern const char D_00321190[]; // "data/char/anm.big"
extern char* D_003242A0[0x584];

int bxStringHash(char* name);

#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", __12tAnimMemBank);
#ifdef SKIP_ASM
tAnimMemBank::tAnimMemBank()
{
    Buffer = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157D68__12tAnimMemBank);
#ifdef SKIP_ASM
void tAnimMemBank::func_00157D68()
{
    if (Buffer) {
        delete[] Buffer;
        Buffer = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157DA0__12tAnimMemBanki);
#ifdef SKIP_ASM
void tAnimMemBank::func_00157DA0(int size)
{
    Size = size + 128;
    Buffer = new ("AnimMemBank", 0) char[Size];
    func_00157EA8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", _$_12tAnimMemBank);
#ifdef SKIP_ASM
tAnimMemBank::~tAnimMemBank()
{
    if (Buffer) {
        delete[] Buffer;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157E68__12tAnimMemBanki);
#ifdef SKIP_ASM
char* tAnimMemBank::func_00157E68(int size)
{
    char* result = Next;
    int stride = (size / 128) * 128 + 128;
    Used += stride;
    Next += stride;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157EA8__12tAnimMemBank);
#ifdef SKIP_ASM
void tAnimMemBank::func_00157EA8()
{
    Next = reinterpret_cast<char*>(((reinterpret_cast<int>(Buffer) + 127) / 128) * 128);
    Used = Next - Buffer;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00157ED8__10tAnimTrackf);
#ifdef SKIP_ASM
// Descriptive names, as below: what a track starts with, and each part of a track of type 5. The tracks aren't aligned, so
// it is put together from bytes.
union tTrackHeader {
    unsigned short Value;
    struct {
        unsigned short Type : 4;
        short Length : 12;
    } Bits;
    struct {
        unsigned short Byte0 : 8;
        unsigned short Byte1 : 8;
    } Bytes;
};

static inline tTrackHeader fetchHeader(const unsigned char* data)
{
    tTrackHeader header;
    header.Bytes.Byte0 = data[0];
    header.Bytes.Byte1 = data[1];
    return header;
}

float tAnimTrack::func_00157ED8(float time)
{
    const unsigned char* data = reinterpret_cast<const unsigned char*>(Data);
    tTrackHeader header;
    tTrackHeader part;
    header = fetchHeader(data);
    if (header.Bits.Type != 5) {
        return func_00158030(data, time);
    }
    data += 2;
    for (signed char i = 0; i < header.Bits.Length; i++) {
        part = fetchHeader(data);
        int frames = part.Bits.Length;
        if (time <= frames - 1) {
            return func_00158030(data, time);
        }
        int size = 0;
        switch (part.Bits.Type) {
        case 0:
            size = 5;
            break;
        case 1:
            size = 8;
            break;
        case 2:
            size = 11;
            break;
        case 3:
            size = 14;
            break;
        case 4:
            size = frames * 4 + 2;
            break;
        case 6:
            size = frames + 8;
            break;
        case 7:
            size = frames * 2 + 8;
            break;
        }
        data += size;
        time -= part.Bits.Length - 1;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158030__10tAnimTrackPCUcf);
#ifdef SKIP_ASM
// 99.1%, see doc/problematic_functions.md
// Descriptive names: the tracks aren't aligned, so their numbers are put together from bytes. A float's lowest byte
// is left out and taken as 0x80. Retail repeats the same code for each of the numbers func_00158030 reads.
union tTrackFloat {
    float Value;
    struct {
        unsigned int Byte0 : 8;
        unsigned int Byte1 : 8;
        unsigned int Byte2 : 8;
        unsigned int Byte3 : 8;
    } Bytes;
};

// Descriptive name: a float kept in three bytes.
static inline float fetchFloat24(const unsigned char* data)
{
    tTrackFloat number;
    number.Bytes.Byte0 = 0x80;
    number.Bytes.Byte1 = data[0];
    number.Bytes.Byte2 = data[1];
    number.Bytes.Byte3 = data[2];
    return number.Value;
}

// Descriptive name: a float at any alignment.
static inline float fetchFloat(const unsigned char* data)
{
    tTrackFloat number;
    number.Bytes.Byte0 = data[0];
    number.Bytes.Byte1 = data[1];
    number.Bytes.Byte2 = data[2];
    number.Bytes.Byte3 = data[3];
    return number.Value;
}

union tTrackShort {
    unsigned short Value;
    struct {
        unsigned short Byte0 : 8;
        unsigned short Byte1 : 8;
    } Bytes;
};

// The value of a track that is stored one way, at a time: a constant, a line, a parabola or a cubic; a table of
// bytes, halfwords or floats to interpolate in.
float tAnimTrack::func_00158030(const unsigned char* data, float time)
{
    int type = fetchHeader(data).Bits.Type;
    float value = 0.0f;
    data += 2;
    switch (type) {
    case 0:
        value = fetchFloat24(data);
        break;
    case 1: {
        float a = fetchFloat24(data);
        data += 3;
        float b = fetchFloat24(data);
        value = time * a + b;
        break;
    }
    case 2: {
        float a = fetchFloat24(data);
        data += 3;
        float b = fetchFloat24(data);
        data += 3;
        float c = fetchFloat24(data);
        value = time * (time * a + b) + c;
        break;
    }
    case 3: {
        float a = fetchFloat24(data);
        data += 3;
        float b = fetchFloat24(data);
        data += 3;
        float c = fetchFloat24(data);
        data += 3;
        float d = fetchFloat24(data);
        value = time * (time * (time * a + b) + c) + d;
        break;
    }
    case 6: {
        int index = static_cast<int>(time);
        float part = time - index;
        float base = fetchFloat24(data);
        data += 3;
        float scale = fetchFloat24(data);
        data += 3;
        const unsigned char* values = data + index;
        float first = values[0];
        if (part == 0.0f) {
            value = first * scale + base;
        } else {
            value = (first + part * (values[1] - first)) * scale + base;
        }
        break;
    }
    case 7: {
        int index = static_cast<int>(time);
        float part = time - index;
        float base = fetchFloat24(data);
        data += 3;
        float scale = fetchFloat24(data);
        data += 3;
        data += index * 2;
        tTrackShort number;
        number.Bytes.Byte0 = data[0];
        number.Bytes.Byte1 = data[1];
        float first = number.Value;
        data += 2;
        if (part == 0.0f) {
            value = first * scale + base;
        } else {
            value = (first + part * ((data[0] | (data[1] << 8)) - first)) * scale + base;
        }
        break;
    }
    case 4: {
        int index = static_cast<int>(time);
        float part = time - index;
        data += index * 4;
        float first = fetchFloat(data);
        data += 4;
        if (part == 0.0f) {
            value = first;
        } else {
            value = first + part * (fetchFloat(data) - first);
        }
        break;
    }
    }
    return value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001586C0__14tAnimBankEntryiR8t4Vector);
#ifdef SKIP_ASM
void tAnimBankEntry::func_001586C0(int anim, t4Vector& position)
{
    tAnimTrack track;
    float* out = position.Array.M;
    tSequenceFrames* frames = &Records[anim];
    if (frames->ChildCount) {
        frames++;
    }
    int* offsets = reinterpret_cast<int*>(First) + frames->Unknown04;
    track.Data = Second + *offsets++;
    out[0] = track.func_00157ED8(0.0f);
    track.Data = Second + *offsets++;
    out[1] = track.func_00157ED8(0.0f);
    track.Data = Second + *offsets++;
    out[2] = track.func_00157ED8(0.0f);
    out[3] = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158798__14tAnimBankEntryii);
#ifdef SKIP_ASM
float tAnimBankEntry::func_00158798(int anim, int mark)
{
    tSequenceFrames* record = &Records[anim];
    int last = record->Count - 1;
    if (last <= 0) {
        last = 1;
    }
    return static_cast<float>(record->Marks[mark]) / last;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001587E8__14tAnimBankEntryii);
#ifdef SKIP_ASM
int tAnimBankEntry::func_001587E8(int anim, int index)
{
    int value = Records[anim].Unknown14[index];
    return value == 0xFFFF ? -1 : value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158818__14tAnimBankEntryiii);
#ifdef SKIP_ASM
void tAnimBankEntry::func_00158818(int anim, int index, int value)
{
    if (value == -1) {
        Records[anim].Unknown14[index] = 0xFFFF;
    } else {
        Records[anim].Unknown1C[index] = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158868__14tAnimBankEntryi);
#ifdef SKIP_ASM
tSequenceAnim* tAnimBankEntry::func_00158868(int anim)
{
    tSequenceAnim* result = new ("SkelAnim", 0xC0000000) tSequenceAnim;
    result->func_001598E8(&Records[anim], First, Second);
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158908__14tAnimBankEntryi);
#ifdef SKIP_ASM
void tAnimBankEntry::func_00158908(int index)
{
    if (!Header) {
        char path[128];
        sprintf(path, "|data/char/%s.afl", D_003258B0[index]);
        void* packed = REAL__loadfileadr_(path, 0x10);
        char* data = Bank->func_00157E68(REAL__unpacksize_wrapper_(packed));
        REAL__unpack_wrapper_(packed, data);
        func_00158C10(data);
        REAL__MEM_free(packed);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001589B0);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001589B8__14tAnimBankEntryP13cAsyncBigFilei);
#ifdef SKIP_ASM
void tAnimBankEntry::func_001589B8(cAsyncBigFile* file, int index)
{
    char path[128];
    sprintf(path, "|data/char/%s.afl", D_003258B0[index]);
    Request = file->func_0023C210(path, 0x10, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158A30__14tAnimBankEntryP13cAsyncBigFile);
#ifdef SKIP_ASM
int tAnimBankEntry::func_00158A30(cAsyncBigFile* file)
{
    if (Header) {
        return 1;
    }
    if (file->func_0023C370(Request)) {
        char* data = Bank->func_00157E68(file->func_0023C7C8(Request));
        file->func_0023C818(Request, data);
        func_00158C10(data);
        file->func_0023C8D0(Request);
        Request = -1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158AF0__14tAnimBankEntry);
#ifdef SKIP_ASM
void tAnimBankEntry::func_00158AF0()
{
    Records = 0;
    Request = -1;
    First = 0;
    Second = 0;
    Header = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158B10__14tAnimBankEntryP8tAnimKey);
#ifdef SKIP_ASM
void tAnimBankEntry::func_00158B10(tAnimKey* key)
{
    tAnimFileHeader* header = Header;
    if (header) {
        for (short i = 0; i < header->Count; i++) {
            key->Anim = i;
            int hash = Records[i].NameHash;
            if (hash) {
                for (int j = 0; j < 0x584; j++) {
                    if (hash == D_003BDB40[j]) {
                        D_003BC530[j] = *key;
                        break;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158C10__14tAnimBankEntryPc);
#ifdef SKIP_ASM
void tAnimBankEntry::func_00158C10(char* data)
{
    Header = reinterpret_cast<tAnimFileHeader*>(data);
    Records = reinterpret_cast<tSequenceFrames*>(Header + 1);
    First = data + Header->FirstOffset;
    Second = data + Header->SecondOffset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", __16cAIUnknown3211A8);
#ifdef SKIP_ASM
cAIUnknown3211A8::cAIUnknown3211A8()
{
    InitAnimationNameHash();
    Unknown014 = 0;
    Unknown010 = 4;
    MEM_fill(Pending, 0, sizeof(Pending));
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158CC8__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00158CC8()
{
    Bank.func_00157D68();
    tAnimBankEntry* entry = Entries;
    for (int i = 0; i < 0x1BE; i++) {
        entry->Bank = 0;
        entry++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158D18__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00158D18(int size)
{
    Bank.func_00157DA0(size);
    tAnimBankEntry* entry = Entries;
    for (int i = 0; i < 0x1BE; i++) {
        entry->Bank = &Bank;
        entry++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158D68__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
tAnimKey cAIUnknown3211A8::func_00158D68(int index)
{
    return D_003BC530[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158DC0__16cAIUnknown3211A8G8tAnimKey);
#ifdef SKIP_ASM
tSequenceAnim* cAIUnknown3211A8::func_00158DC0(tAnimKey key)
{
    tSequenceAnim* anim = Entries[key.Bank].func_00158868(key.Anim);
    anim->BankIndex = key.Bank;
    anim->AnimIndex = key.Anim;
    int count = anim->Frames->ChildCount;
    for (int i = 0; i < count; i++) {
        tSequenceAnim* child = Entries[key.Bank].func_00158868(key.Anim + i + 1);
        anim->Children[i] = child;
        child->AnimIndex = key.Anim + i + 1;
        child->BankIndex = key.Bank;
    }
    return anim;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158EA0__16cAIUnknown3211A8iiPii);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00158EA0(int mode, int immediate, int* list, int count)
{
    if (Unknown010 == mode) {
        return;
    }
    func_00159070();
    Unknown010 = mode;
    if (!immediate) {
        File.cAsyncBigFile::func_0023BE98(D_00321190, 0x10);
        Unknown014 = 1;
    }
    switch (mode) {
    case 0:
        func_00159140(immediate);
        break;
    case 1:
        func_00159150(immediate);
        break;
    case 2:
        func_00159730(immediate);
        break;
    }
    for (int i = 0; i < count; i++) {
        func_00159738(list[i], immediate);
    }
    if (immediate) {
        func_001597D0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00158FC0__16cAIUnknown3211A8);
#ifdef SKIP_ASM
// Whether every animation asked for has been loaded.
int cAIUnknown3211A8::func_00158FC0()
{
    if (!Unknown014) {
        return 1;
    }
    int done = 1;
    for (int i = 0; i < 0x1BE; i++) {
        if (Pending[i]) {
            if (Entries[i].func_00158A30(&File)) {
                Pending[i] = 0;
            } else {
                done = 0;
            }
        }
    }
    if (done) {
        File.func_0023BEA0();
        Unknown014 = 0;
        func_001597D0();
    }
    return done;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159070__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00159070()
{
    cAsyncBigFile* file = &File;
    Bank.func_00157EA8();
    for (int i = 0; i < 0x1BE; i++) {
        Entries[i].func_00158AF0();
        Pending[i] = 0;
    }
    Unknown010 = 4;
    Unknown014 = 0;
    if (File.Unknown00) {
        file->cAsyncBigFile::func_0023BEA0();
    }
    for (int j = 0; j < 0x584; j++) {
        tAnimKey key = D_0039E468;
        D_003BC530[j].Bank = key.Bank;
        D_003BC530[j].Anim = key.Anim;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159140__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00159140(int immediate)
{
    func_00159738(4, immediate);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159150__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
// Loads the animation banks a race needs: eleven that are always needed, then one for each different pair of a rider
// and a board type (Unknown44) among the players.
void cAIUnknown3211A8::func_00159150(int immediate)
{
    func_00159738(0, immediate);
    func_00159738(7, immediate);
    func_00159738(5, immediate);
    func_00159738(6, immediate);
    func_00159738(8, immediate);
    func_00159738(9, immediate);
    func_00159738(10, immediate);
    func_00159738(11, immediate);
    func_00159738(1, immediate);
    func_00159738(2, immediate);
    func_00159738(3, immediate);
    for (int i = 0; i < D_0032B390.getRoster()->Count; i++) {
        if (D_0032B390.getRoster()->Entries[i].Unknown65 >= 0) {
            int rider = D_0032B390.getRoster()->Entries[i].Unknown38;
            int style = D_0032B390.getRoster()->Entries[i].Unknown44;
            bool seen = false;
            for (int j = 0; j < i && !seen; j++) {
                if (D_0032B390.getRoster()->Entries[j].Unknown65 >= 0) {
                    seen = D_0032B390.getRoster()->Entries[j].Unknown38 == rider && D_0032B390.getRoster()->Entries[j].Unknown44 == style;
                }
            }
            if (!seen) {
                if (style == 2 && rider == 0) {
                    func_00159738(410, immediate);
                }
                if (style == 2 && rider == 7) {
                    func_00159738(411, immediate);
                }
                if (style == 2 && rider == 3) {
                    func_00159738(412, immediate);
                }
                if (style == 2 && rider == 6) {
                    func_00159738(413, immediate);
                }
                if (style == 2 && rider == 5) {
                    func_00159738(414, immediate);
                }
                if (style == 2 && rider == 4) {
                    func_00159738(415, immediate);
                }
                if (style == 2 && rider == 2) {
                    func_00159738(416, immediate);
                }
                if (style == 2 && rider == 1) {
                    func_00159738(417, immediate);
                }
                if (style == 2 && rider == 8) {
                    func_00159738(418, immediate);
                }
                if (style == 2 && rider == 9) {
                    func_00159738(419, immediate);
                }
                if (style == 2 && rider == 10) {
                    func_00159738(420, immediate);
                }
                if (style == 2 && rider == 11) {
                    func_00159738(421, immediate);
                }
                if (style == 0 && rider == 0) {
                    func_00159738(422, immediate);
                }
                if (style == 0 && rider == 7) {
                    func_00159738(423, immediate);
                }
                if (style == 0 && rider == 3) {
                    func_00159738(424, immediate);
                }
                if (style == 0 && rider == 6) {
                    func_00159738(425, immediate);
                }
                if (style == 0 && rider == 5) {
                    func_00159738(426, immediate);
                }
                if (style == 0 && rider == 4) {
                    func_00159738(427, immediate);
                }
                if (style == 0 && rider == 2) {
                    func_00159738(428, immediate);
                }
                if (style == 0 && rider == 1) {
                    func_00159738(429, immediate);
                }
                if (style == 0 && rider == 8) {
                    func_00159738(430, immediate);
                }
                if (style == 0 && rider == 9) {
                    func_00159738(431, immediate);
                }
                if (style == 0 && rider == 10) {
                    func_00159738(432, immediate);
                }
                if (style == 0 && rider == 11) {
                    func_00159738(433, immediate);
                }
                if (style == 1 && rider == 0) {
                    func_00159738(434, immediate);
                }
                if (style == 1 && rider == 7) {
                    func_00159738(435, immediate);
                }
                if (style == 1 && rider == 3) {
                    func_00159738(436, immediate);
                }
                if (style == 1 && rider == 6) {
                    func_00159738(437, immediate);
                }
                if (style == 1 && rider == 5) {
                    func_00159738(438, immediate);
                }
                if (style == 1 && rider == 4) {
                    func_00159738(439, immediate);
                }
                if (style == 1 && rider == 2) {
                    func_00159738(440, immediate);
                }
                if (style == 1 && rider == 1) {
                    func_00159738(441, immediate);
                }
                if (style == 1 && rider == 8) {
                    func_00159738(442, immediate);
                }
                if (style == 1 && rider == 9) {
                    func_00159738(443, immediate);
                }
                if (style == 1 && rider == 10) {
                    func_00159738(444, immediate);
                }
                if (style == 1 && rider == 11) {
                    func_00159738(445, immediate);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159730__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00159730(int immediate)
{
    func_00159150(immediate);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159738__16cAIUnknown3211A8ii);
#ifdef SKIP_ASM
// 88.8%, see doc/problematic_functions.md
void cAIUnknown3211A8::func_00159738(int index, int immediate)
{
    if (immediate) {
        Entries[index].func_00158908(index);
    } else if (!Pending[index] && !Entries[index].Header) {
        Entries[index].func_001589B8(&File, index);
        Pending[index] = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001597D0__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_001597D0()
{
    tAnimKey key;
    for (int i = 0; i < 0x1BE; i++) {
        key.Bank = i;
        Entries[i].func_00158B10(&key);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", InitAnimationNameHash__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::InitAnimationNameHash()
{
    for (int i = 0; i < 0x584; i++) {
        D_003BDB40[i] = bxStringHash(D_003242A0[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", __13tSequenceAnim);
#ifdef SKIP_ASM
tSequenceAnim::tSequenceAnim()
{
    char** value = Unknown0A4;
    for (int i = 127; i != -1; i--) {
        *value++ = 0;
    }
    Frames = 0;
    BankIndex = 0;
    AnimIndex = 0;
    MEM_fill(Children, 0, sizeof(Children));
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001598E8__13tSequenceAnimP15tSequenceFramesPcT2);
#ifdef SKIP_ASM
void tSequenceAnim::func_001598E8(tSequenceFrames* frames, char* first, char* second)
{
    Frames = frames;
    if (frames->ChildCount) {
        First = 0;
        Second = 0;
    } else {
        First = first;
        Second = second;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159910__13tSequenceAnimPC10tAnimJointi);
#ifdef SKIP_ASM
void tSequenceAnim::func_00159910(const tAnimJoint* joints, int count)
{
    if (First && Second) {
        int track = 0;
        int* offsets = reinterpret_cast<int*>(First) + Frames->Unknown04;
        for (int i = 0; i < count; i++) {
            Unknown02C[i] = track;
            if (!joints) {
                // Not an index: retail adds the index first, then the array, at each store.
                *(Unknown0A4 + track) = Second + *offsets;
                track++;
                offsets++;
            } else {
                int flags = joints[i].Flags;
                if (flags & 1) {
                    *(Unknown0A4 + track) = Second + *offsets;
                    track++;
                    offsets++;
                    *(Unknown0A4 + track) = Second + *offsets;
                    track++;
                    offsets++;
                    *(Unknown0A4 + track) = Second + *offsets;
                    track++;
                    offsets++;
                }
                if (flags & 2) {
                    *(Unknown0A4 + track) = Second + *offsets;
                    track++;
                    offsets++;
                    *(Unknown0A4 + track) = Second + *offsets;
                    track++;
                    offsets++;
                    *(Unknown0A4 + track) = Second + *offsets;
                    track++;
                    offsets++;
                }
            }
        }
        First = 0;
        Second = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159A80__13tSequenceAnim);
#ifdef SKIP_ASM
void tSequenceAnim::func_00159A80()
{
    if (Frames) {
        for (unsigned int i = 0; i < Frames->ChildCount; i++) {
            if (Children[i]) {
                Children[i]->func_00159A80();
            }
        }
    }
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", __16cBoarderSequence);
#ifdef SKIP_ASM
cBoarderSequence::cBoarderSequence()
{
    func_00159B50();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159B50__16cBoarderSequence);
#ifdef SKIP_ASM
void cBoarderSequence::func_00159B50()
{
    MEM_fill(Animations, 0, sizeof(Animations));
    MEM_fill(Keys, 0xFFFFFFFF, sizeof(Keys));
    unknownSlot1();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159BA8__16cBoarderSequenceiP13tSequenceAnim);
#ifdef SKIP_ASM
void cBoarderSequence::func_00159BA8(int index, tSequenceAnim* anim)
{
    Animations[index] = anim;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159BB8__16cBoarderSequenceii);
#ifdef SKIP_ASM
void cBoarderSequence::func_00159BB8(int index, int animation)
{
    tAnimKey key = D_003BC530[animation];
    if (key == D_0039E468) {
        for (int i = 0; i < 0x584; i++) {
            if (D_003BC530[i] != D_0039E468) {
                key = D_003BC530[i];
                break;
            }
        }
    }
    if (Keys[index] == key) {
        return;
    }
    Keys[index] = key;
    if (Animations[index]) {
        Animations[index]->func_00159A80();
    }
    Animations[index] = D_003211A8.func_00158DC0(key);
    Unknown60 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159D88__16cBoarderSequencei);
#ifdef SKIP_ASM
void cBoarderSequence::func_00159D88(int frames)
{
    float speed = EA::Math::fAbs(Unknown10);
    if (!Unknown20) {
        if (Unknown10 < 0.0f) {
            Unknown60 = 0;
        } else {
            Unknown60 = Animations[0]->Frames->Count - 1;
        }
    }
    if (frames < 0) {
        frames = Animations[0]->Frames->Count - 1 - static_cast<int>(Frames[0]);
        if (frames <= 0) {
            frames = 1;
        }
    }
    Unknown0C = speed * -30.0f / (frames * 60);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159E38__16cBoarderSequencei);
#ifdef SKIP_ASM
void cBoarderSequence::func_00159E38(int frames)
{
    Unknown0C = (1.0f - Unknown08) * (EA::Math::fAbs(Unknown10) * 30.0f / (frames * 60));
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159E80__16cBoarderSequence);
#ifdef SKIP_ASM
float cBoarderSequence::func_00159E80()
{
    float last = Animations[0]->Frames->Count - 1;
    float frame = Frames[0]; // read before the test, as in retail; 90.2% without the name
    if (last == 0.0f) {
        last = 1.0f;
    }
    if (Unknown10 < 0.0f) {
        return (last - frame) / last;
    }
    return frame / last;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", unknownSlot1__16cBoarderSequence);
#ifdef SKIP_ASM
void cBoarderSequence::unknownSlot1()
{
    Unknown18 = 0xFFFFFFFF;
    Unknown60 = -1;
    Id = 0x300;
    Unknown20 = 0;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown0C = 0.0f;
    Unknown14 = 0.0f;
    Unknown1C = 0;
    Unknown08 = 1.0f;
    Unknown10 = 1.0f;
    Previous = 0;
    Next = 0;
    Count = 0;
    Unknown6C = 0;
    Unknown70 = 0.0f;
    for (int i = 0; i < 3; i++) {
        Frames[i] = 0.0f;
        Weights[i] = 1.0f;
    }
    Unknown64 = 0;
    Unknown68 = 0;
    Flags74 = 0;
    Flags75 = 0;
    Flags76 = 0;
    SoundFlags = 0;
    for (int i = 0; i < 3; i++) {
        if (Animations[i]) {
            Animations[i]->func_00159A80();
            Animations[i] = 0;
        }
    }
    MEM_fill(Keys, 0xFFFFFFFF, sizeof(Keys));
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", unknownSlot0__16cBoarderSequence);
#ifdef SKIP_ASM
void cBoarderSequence::unknownSlot0()
{
    unknownSlot1();
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A030__16cBoarderSequencef);
#ifdef SKIP_ASM
void cBoarderSequence::func_0015A030(float delta)
{
    if (Unknown20 && hasEnded()) {
        for (int i = 0; i < Count; i++) {
            Frames[i] = 0.0f;
        }
        return;
    }
    int count = Count;
    int loop = Unknown20;
    Flags74 = 0;
    Flags75 = 0;
    Flags76 = 0;
    SoundFlags = 0;
    for (int i = 0; i < count; i++) {
        float before = Frames[i];
        float step = delta * Unknown10 * 30.0f / 60.0f;
        float after = before + step;
        Frames[i] = after;
        float low = before < after ? before : after;
        float high = after < before ? before : after;
        for (int j = 0; j < 4; j++) {
            int value = Animations[i]->Frames->Marks[j];
            if (value != 0xFFFF) {
                float mark = value;
                if (mark < high) {
                    Flags74 |= 1 << j;
                    if (mark >= low) {
                        Flags75 |= 1 << j;
                    }
                }
            }
        }
        for (int j = 0; j < 4; j++) {
            int value = Animations[i]->Frames->Unknown14[j];
            if (value != 0xFFFF) {
                float mark = value;
                if (mark < high) {
                    Flags76 |= 1 << j;
                    if (mark >= low) {
                        SoundFlags |= 1 << j;
                    }
                }
            }
        }
        if (step > 0.0f) {
            if (Unknown60 != -1 && Frames[i] > Unknown60) {
                Frames[i] = Unknown60;
            }
            float end = Animations[i]->Frames->Count - 1;
            if (Frames[i] > end) {
                Frames[i] = end;
                if (before >= end && !loop) {
                    Unknown24 = 1;
                }
            }
        } else {
            if (Unknown60 != -1 && Frames[i] < Unknown60) {
                Frames[i] = Unknown60;
            }
            if (Frames[i] < 0.0f) {
                Frames[i] = 0.0f;
                if (before <= 0.0f && !loop) {
                    Unknown24 = 1;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A330__16cBoarderSequencei);
#ifdef SKIP_ASM
void cBoarderSequence::func_0015A330(int frames)
{
    if (!frames) {
        Unknown6C = 0xFFFFFFF;
        Unknown70 = -1.0f;
    } else {
        Unknown6C = Animations[0]->Frames->Count - 1 - frames;
        Unknown70 = EA::Math::fAbs(Unknown10) * -30.0f / (frames * 60.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", unknownSlot2__16cBoarderSequence);
#ifdef SKIP_ASM
void cBoarderSequence::unknownSlot2()
{
    if (static_cast<int>(Frames[0]) >= Unknown6C) {
        Unknown0C = Unknown70;
    }
    cSkelSequence::unknownSlot2();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", writeToReplayFrame__16cBoarderSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderSequence::writeToReplayFrame(cBxReplayFrame* data)
{
    int i = 0;
    int anim, bank;
    cSkelSequence::writeToReplayFrame(data);
    cBoarderSequenceState* state = this;
    state->StateSize = sizeof(cBoarderSequenceState);
    state->StateMarker = 0xDEADBEF7;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBoarderSequenceState));
    for (; i < Count; i++) {
        anim = Animations[i]->AnimIndex;
        bank = Animations[i]->BankIndex;
        data->write(reinterpret_cast<const char*>(&anim), sizeof(anim));
        data->write(reinterpret_cast<const char*>(&bank), sizeof(bank));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", readFromReplayFrame__16cBoarderSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderSequence::readFromReplayFrame(cBxReplayFrame* data)
{
    for (int i = 0; i < Count; i++) {
        Animations[i]->func_00159A80();
    }
    cSkelSequence::readFromReplayFrame(data);
    cBoarderSequenceState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cBoarderSequenceState));
    for (int j = 0; j < Count; j++) {
        int anim, bank;
        data->read(reinterpret_cast<char*>(&anim), sizeof(anim));
        data->read(reinterpret_cast<char*>(&bank), sizeof(bank));
        tAnimKey key;
        key.Anim = anim;
        key.Bank = bank;
        Animations[j] = D_003211A8.func_00158DC0(key);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A600__17tSkelSequenceListi);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A600(int frames)
{
    cSkelSequence* end = &Tail;
    for (cSkelSequence* node = Head.Next; node != end; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->func_00159D88(frames);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A658__17tSkelSequenceListf);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A658(float delta)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        node->Unknown14 += delta;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A690__17tSkelSequenceListb);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A690(bool value)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->Unknown64 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A6C8__17tSkelSequenceListi);
#ifdef SKIP_ASM
cBoarderSequence* tSkelSequenceList::func_0015A6C8(int id)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        cBoarderSequence* sequence = static_cast<cBoarderSequence*>(node);
        if (sequence->Id == id) {
            return sequence;
        }
    }
    return 0;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00157DA0", D_00379000);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A700__17tSkelSequenceList);
#ifdef SKIP_ASM
cBoarderSequence* tSkelSequenceList::func_0015A700()
{
    return new ("BdrSeq", 0xC0000000) cBoarderSequence;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00157DA0", _vt$16cBoarderSequence);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
#include "_Unknown/tu_00157DA0_data.inc"
#include "_Unknown/tu_00157DA0_names.inc"
