#ifdef SKIP_ASM
#pragma implementation "boardersequence.h"
#endif
#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "gamedelete.h"
#include "ai/boardersequence.h"
#include "ai/boarder.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "realmem.h"
#include "filesys.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"
#include <stdio.h>

extern tAnimKey kAnimIDInvalid;
// Descriptive name: The bank and number of each animation.
extern tAnimKey gAnimationKeys[0x584];
// Descriptive name: The hashes of the animations' names.
extern int gAnimationNameHashes[0x584];

int bxStringHash(char* name);

char kAnimArchiveFilename[] = "data/char/anm.big"; // the archive of the animations
cAIUnknown3211A8 gAnimBankMan; // its constructor and the colours make the initialiser
#endif

#include "_Unknown/tu_00157DA0_data.inc"

INCLUDE_ASM("_Unknown/tu_00157DA0", __12tAnimMemBank);
#ifdef SKIP_ASM
tAnimMemBank::tAnimMemBank()
{
    Buffer = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", purge__12tAnimMemBank);
#ifdef SKIP_ASM
void tAnimMemBank::purge()
{
    if (Buffer) {
        delete[] Buffer;
        Buffer = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", init__12tAnimMemBanki);
#ifdef SKIP_ASM
void tAnimMemBank::init(int size)
{
    Size = size + 128;
    Buffer = new ("AnimMemBank", 0) char[Size];
    reset();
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

INCLUDE_ASM("_Unknown/tu_00157DA0", allocate__12tAnimMemBanki);
#ifdef SKIP_ASM
char* tAnimMemBank::allocate(int size)
{
    char* result = Next;
    int stride = (size / 128) * 128 + 128;
    Used += stride;
    Next += stride;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", reset__12tAnimMemBank);
#ifdef SKIP_ASM
void tAnimMemBank::reset()
{
    Next = reinterpret_cast<char*>(((reinterpret_cast<int>(Buffer) + 127) / 128) * 128);
    Used = Next - Buffer;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", getValue__10tAnimTrackf);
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

float tAnimTrack::getValue(float time)
{
    const unsigned char* data = reinterpret_cast<const unsigned char*>(Data);
    tTrackHeader header;
    tTrackHeader part;
    header = fetchHeader(data);
    if (header.Bits.Type != 5) {
        return getSegmentValue(data, time);
    }
    data += 2;
    for (signed char i = 0; i < header.Bits.Length; i++) {
        part = fetchHeader(data);
        int frames = part.Bits.Length;
        if (time <= frames - 1) {
            return getSegmentValue(data, time);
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

INCLUDE_ASM("_Unknown/tu_00157DA0", getSegmentValue__10tAnimTrackPCUcf);
#ifdef SKIP_ASM
// 99.1%, see doc/problematic_functions.md
// Descriptive names: the tracks aren't aligned, so their numbers are put together from bytes. A float's lowest byte
// is left out and taken as 0x80. Retail repeats the same code for each of the numbers getSegmentValue reads.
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
float tAnimTrack::getSegmentValue(const unsigned char* data, float time)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", getPosition__14tAnimBankEntryiR8t4Vector);
#ifdef SKIP_ASM
void tAnimBankEntry::getPosition(int anim, t4Vector& position)
{
    tAnimTrack track;
    float* out = position.Array.M;
    tSequenceFrames* frames = &Records[anim];
    if (frames->ChildCount) {
        frames++;
    }
    int* offsets = reinterpret_cast<int*>(First) + frames->Unknown04;
    track.Data = Second + *offsets++;
    out[0] = track.getValue(0.0f);
    track.Data = Second + *offsets++;
    out[1] = track.getValue(0.0f);
    track.Data = Second + *offsets++;
    out[2] = track.getValue(0.0f);
    out[3] = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", getMarkTime__14tAnimBankEntryii);
#ifdef SKIP_ASM
float tAnimBankEntry::getMarkTime(int anim, int mark)
{
    tSequenceFrames* record = &Records[anim];
    int last = record->Count - 1;
    if (last <= 0) {
        last = 1;
    }
    return static_cast<float>(record->Marks[mark]) / last;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", getSoundMark__14tAnimBankEntryii);
#ifdef SKIP_ASM
int tAnimBankEntry::getSoundMark(int anim, int index)
{
    int value = Records[anim].Unknown14[index];
    return value == 0xFFFF ? -1 : value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", setSoundMark__14tAnimBankEntryiii);
#ifdef SKIP_ASM
void tAnimBankEntry::setSoundMark(int anim, int index, int value)
{
    if (value == -1) {
        Records[anim].Unknown14[index] = 0xFFFF;
    } else {
        Records[anim].Unknown1C[index] = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", createAnim__14tAnimBankEntryi);
#ifdef SKIP_ASM
tSequenceAnim* tAnimBankEntry::createAnim(int anim)
{
    tSequenceAnim* result = new ("SkelAnim", 0xC0000000) tSequenceAnim;
    result->setData(&Records[anim], First, Second);
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", load__14tAnimBankEntryi);
#ifdef SKIP_ASM
void tAnimBankEntry::load(int index)
{
    if (!Header) {
        char path[128];
        sprintf(path, "|data/char/%s.afl", kAnimBankNames[index]);
        void* packed = REAL__loadfileadr_(path, 0x10);
        char* data = Bank->allocate(REAL__unpacksize_wrapper_(packed));
        REAL__unpack_wrapper_(packed, data);
        setData(data);
        REAL__MEM_free(packed);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_001589B0__14tAnimBankEntry);
#ifdef SKIP_ASM
int tAnimBankEntry::func_001589B0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", startLoad__14tAnimBankEntryP13cAsyncBigFilei);
#ifdef SKIP_ASM
void tAnimBankEntry::startLoad(cAsyncBigFile* file, int index)
{
    char path[128];
    sprintf(path, "|data/char/%s.afl", kAnimBankNames[index]);
    Request = file->requestFile(path, 0x10, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", updateLoad__14tAnimBankEntryP13cAsyncBigFile);
#ifdef SKIP_ASM
int tAnimBankEntry::updateLoad(cAsyncBigFile* file)
{
    if (Header) {
        return 1;
    }
    if (file->isLoaded(Request)) {
        char* data = Bank->allocate(file->getFileSize(Request));
        file->readFile(Request, data);
        setData(data);
        file->releaseFile(Request);
        Request = -1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", reset__14tAnimBankEntry);
#ifdef SKIP_ASM
void tAnimBankEntry::reset()
{
    Records = 0;
    Request = -1;
    First = 0;
    Second = 0;
    Header = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", mapNames__14tAnimBankEntryP8tAnimKey);
#ifdef SKIP_ASM
void tAnimBankEntry::mapNames(tAnimKey* key)
{
    tAnimFileHeader* header = Header;
    if (header) {
        for (short i = 0; i < header->Count; i++) {
            key->Anim = i;
            int hash = Records[i].NameHash;
            if (hash) {
                for (int j = 0; j < 0x584; j++) {
                    if (hash == gAnimationNameHashes[j]) {
                        gAnimationKeys[j] = *key;
                        break;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", setData__14tAnimBankEntryPc);
#ifdef SKIP_ASM
void tAnimBankEntry::setData(char* data)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", purge__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::purge()
{
    Bank.purge();
    tAnimBankEntry* entry = Entries;
    for (int i = 0; i < 0x1BE; i++) {
        entry->Bank = 0;
        entry++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", init__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
void cAIUnknown3211A8::init(int size)
{
    Bank.init(size);
    tAnimBankEntry* entry = Entries;
    for (int i = 0; i < 0x1BE; i++) {
        entry->Bank = &Bank;
        entry++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", getKey__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
tAnimKey cAIUnknown3211A8::getKey(int index)
{
    return gAnimationKeys[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", createAnim__16cAIUnknown3211A8G8tAnimKey);
#ifdef SKIP_ASM
tSequenceAnim* cAIUnknown3211A8::createAnim(tAnimKey key)
{
    tSequenceAnim* anim = Entries[key.Bank].createAnim(key.Anim);
    anim->BankIndex = key.Bank;
    anim->AnimIndex = key.Anim;
    int count = anim->Frames->ChildCount;
    for (int i = 0; i < count; i++) {
        tSequenceAnim* child = Entries[key.Bank].createAnim(key.Anim + i + 1);
        anim->Children[i] = child;
        child->AnimIndex = key.Anim + i + 1;
        child->BankIndex = key.Bank;
    }
    return anim;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", loadMode__16cAIUnknown3211A8iiPii);
#ifdef SKIP_ASM
void cAIUnknown3211A8::loadMode(int mode, int immediate, int* list, int count)
{
    if (Unknown010 == mode) {
        return;
    }
    reset();
    Unknown010 = mode;
    if (!immediate) {
        File.cAsyncBigFile::func_0023BE98(kAnimArchiveFilename, 0x10);
        Unknown014 = 1;
    }
    switch (mode) {
    case 0:
        func_00159140(immediate);
        break;
    case 1:
        loadRace(immediate);
        break;
    case 2:
        loadRaceBanks(immediate);
        break;
    }
    for (int i = 0; i < count; i++) {
        loadBank(list[i], immediate);
    }
    if (immediate) {
        mapNames();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", isLoaded__16cAIUnknown3211A8);
#ifdef SKIP_ASM
// Whether every animation asked for has been loaded.
int cAIUnknown3211A8::isLoaded()
{
    if (!Unknown014) {
        return 1;
    }
    int done = 1;
    for (int i = 0; i < 0x1BE; i++) {
        if (Pending[i]) {
            if (Entries[i].updateLoad(&File)) {
                Pending[i] = 0;
            } else {
                done = 0;
            }
        }
    }
    if (done) {
        File.func_0023BEA0();
        Unknown014 = 0;
        mapNames();
    }
    return done;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", reset__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::reset()
{
    cAsyncBigFile* file = &File;
    Bank.reset();
    for (int i = 0; i < 0x1BE; i++) {
        Entries[i].reset();
        Pending[i] = 0;
    }
    Unknown010 = 4;
    Unknown014 = 0;
    if (File.Unknown00) {
        file->cAsyncBigFile::func_0023BEA0();
    }
    for (int j = 0; j < 0x584; j++) {
        tAnimKey key = kAnimIDInvalid;
        gAnimationKeys[j].Bank = key.Bank;
        gAnimationKeys[j].Anim = key.Anim;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", func_00159140__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
void cAIUnknown3211A8::func_00159140(int immediate)
{
    loadBank(4, immediate);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", loadRace__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
// Loads the animation banks a race needs: eleven that are always needed, then one for each different pair of a rider
// and a board type (Unknown44) among the players.
void cAIUnknown3211A8::loadRace(int immediate)
{
    loadBank(0, immediate);
    loadBank(7, immediate);
    loadBank(5, immediate);
    loadBank(6, immediate);
    loadBank(8, immediate);
    loadBank(9, immediate);
    loadBank(10, immediate);
    loadBank(11, immediate);
    loadBank(1, immediate);
    loadBank(2, immediate);
    loadBank(3, immediate);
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
                    loadBank(410, immediate);
                }
                if (style == 2 && rider == 7) {
                    loadBank(411, immediate);
                }
                if (style == 2 && rider == 3) {
                    loadBank(412, immediate);
                }
                if (style == 2 && rider == 6) {
                    loadBank(413, immediate);
                }
                if (style == 2 && rider == 5) {
                    loadBank(414, immediate);
                }
                if (style == 2 && rider == 4) {
                    loadBank(415, immediate);
                }
                if (style == 2 && rider == 2) {
                    loadBank(416, immediate);
                }
                if (style == 2 && rider == 1) {
                    loadBank(417, immediate);
                }
                if (style == 2 && rider == 8) {
                    loadBank(418, immediate);
                }
                if (style == 2 && rider == 9) {
                    loadBank(419, immediate);
                }
                if (style == 2 && rider == 10) {
                    loadBank(420, immediate);
                }
                if (style == 2 && rider == 11) {
                    loadBank(421, immediate);
                }
                if (style == 0 && rider == 0) {
                    loadBank(422, immediate);
                }
                if (style == 0 && rider == 7) {
                    loadBank(423, immediate);
                }
                if (style == 0 && rider == 3) {
                    loadBank(424, immediate);
                }
                if (style == 0 && rider == 6) {
                    loadBank(425, immediate);
                }
                if (style == 0 && rider == 5) {
                    loadBank(426, immediate);
                }
                if (style == 0 && rider == 4) {
                    loadBank(427, immediate);
                }
                if (style == 0 && rider == 2) {
                    loadBank(428, immediate);
                }
                if (style == 0 && rider == 1) {
                    loadBank(429, immediate);
                }
                if (style == 0 && rider == 8) {
                    loadBank(430, immediate);
                }
                if (style == 0 && rider == 9) {
                    loadBank(431, immediate);
                }
                if (style == 0 && rider == 10) {
                    loadBank(432, immediate);
                }
                if (style == 0 && rider == 11) {
                    loadBank(433, immediate);
                }
                if (style == 1 && rider == 0) {
                    loadBank(434, immediate);
                }
                if (style == 1 && rider == 7) {
                    loadBank(435, immediate);
                }
                if (style == 1 && rider == 3) {
                    loadBank(436, immediate);
                }
                if (style == 1 && rider == 6) {
                    loadBank(437, immediate);
                }
                if (style == 1 && rider == 5) {
                    loadBank(438, immediate);
                }
                if (style == 1 && rider == 4) {
                    loadBank(439, immediate);
                }
                if (style == 1 && rider == 2) {
                    loadBank(440, immediate);
                }
                if (style == 1 && rider == 1) {
                    loadBank(441, immediate);
                }
                if (style == 1 && rider == 8) {
                    loadBank(442, immediate);
                }
                if (style == 1 && rider == 9) {
                    loadBank(443, immediate);
                }
                if (style == 1 && rider == 10) {
                    loadBank(444, immediate);
                }
                if (style == 1 && rider == 11) {
                    loadBank(445, immediate);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", loadRaceBanks__16cAIUnknown3211A8i);
#ifdef SKIP_ASM
void cAIUnknown3211A8::loadRaceBanks(int immediate)
{
    loadRace(immediate);
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", loadBank__16cAIUnknown3211A8ii);
#ifdef SKIP_ASM
// 88.8%, see doc/problematic_functions.md
void cAIUnknown3211A8::loadBank(int index, int immediate)
{
    if (immediate) {
        Entries[index].load(index);
    } else if (!Pending[index] && !Entries[index].Header) {
        Entries[index].startLoad(&File, index);
        Pending[index] = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", mapNames__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::mapNames()
{
    tAnimKey key;
    for (int i = 0; i < 0x1BE; i++) {
        key.Bank = i;
        Entries[i].mapNames(&key);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", InitAnimationNameHash__16cAIUnknown3211A8);
#ifdef SKIP_ASM
void cAIUnknown3211A8::InitAnimationNameHash()
{
    for (int i = 0; i < 0x584; i++) {
        gAnimationNameHashes[i] = bxStringHash(kAnimationNames[i]);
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

INCLUDE_ASM("_Unknown/tu_00157DA0", setData__13tSequenceAnimP15tSequenceFramesPcT2);
#ifdef SKIP_ASM
void tSequenceAnim::setData(tSequenceFrames* frames, char* first, char* second)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", setupTracks__13tSequenceAnimPC10tAnimJointi);
#ifdef SKIP_ASM
void tSequenceAnim::setupTracks(const tAnimJoint* joints, int count)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", destroy__13tSequenceAnim);
#ifdef SKIP_ASM
void tSequenceAnim::destroy()
{
    if (Frames) {
        for (unsigned int i = 0; i < Frames->ChildCount; i++) {
            if (Children[i]) {
                Children[i]->destroy();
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
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", reset__16cBoarderSequence);
#ifdef SKIP_ASM
void cBoarderSequence::reset()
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

INCLUDE_ASM("_Unknown/tu_00157DA0", setAnimID__16cBoarderSequenceii);
#ifdef SKIP_ASM
void cBoarderSequence::setAnimID(int index, int animation)
{
    tAnimKey key = gAnimationKeys[animation];
    if (key == kAnimIDInvalid) {
        for (int i = 0; i < 0x584; i++) {
            if (gAnimationKeys[i] != kAnimIDInvalid) {
                key = gAnimationKeys[i];
                break;
            }
        }
    }
    if (Keys[index] == key) {
        return;
    }
    Keys[index] = key;
    if (Animations[index]) {
        Animations[index]->destroy();
    }
    Animations[index] = gAnimBankMan.createAnim(key);
    Unknown60 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", fadeOut__16cBoarderSequencei);
#ifdef SKIP_ASM
void cBoarderSequence::fadeOut(int frames)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", fadeIn__16cBoarderSequencei);
#ifdef SKIP_ASM
void cBoarderSequence::fadeIn(int frames)
{
    Unknown0C = (1.0f - Unknown08) * (EA::Math::fAbs(Unknown10) * 30.0f / (frames * 60));
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", getProgress__16cBoarderSequence);
#ifdef SKIP_ASM
float cBoarderSequence::getProgress()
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
            Animations[i]->destroy();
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

INCLUDE_ASM("_Unknown/tu_00157DA0", updateFrames__16cBoarderSequencef);
#ifdef SKIP_ASM
void cBoarderSequence::updateFrames(float delta)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", setFadeOutFrame__16cBoarderSequencei);
#ifdef SKIP_ASM
void cBoarderSequence::setFadeOutFrame(int frames)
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
        Animations[i]->destroy();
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
        Animations[j] = gAnimBankMan.createAnim(key);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", fadeOutAll__17tSkelSequenceListi);
#ifdef SKIP_ASM
void tSkelSequenceList::fadeOutAll(int frames)
{
    cSkelSequence* end = &Tail;
    for (cSkelSequence* node = Head.Next; node != end; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->fadeOut(frames);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", changeHeadingOffset__17tSkelSequenceListf);
#ifdef SKIP_ASM
void tSkelSequenceList::changeHeadingOffset(float delta)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        node->Unknown14 += delta;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", setIsFlipped__17tSkelSequenceListb);
#ifdef SKIP_ASM
void tSkelSequenceList::setIsFlipped(bool value)
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->Unknown64 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", getSequence__17tSkelSequenceListi);
#ifdef SKIP_ASM
cBoarderSequence* tSkelSequenceList::getSequence(int id)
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

INCLUDE_ASM("_Unknown/tu_00157DA0", newSequence__17tSkelSequenceList);
#ifdef SKIP_ASM
cBoarderSequence* tSkelSequenceList::newSequence()
{
    return new ("BdrSeq", 0xC0000000) cBoarderSequence;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00157DA0", _vt$16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015A760__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::func_0015A760()
{
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        static_cast<cBoarderSequence*>(node)->Unknown68 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", writeToReplayFrame__17tSkelSequenceListP14cBxReplayFrame);
#ifdef SKIP_ASM
void tSkelSequenceList::writeToReplayFrame(cBxReplayFrame* data)
{
    int count = getCount();
    data->write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (cSkelSequence* node = Tail.Previous; node != &Head; node = node->Previous) {
        node->writeToReplayFrame(data);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", readFromReplayFrame__17tSkelSequenceListP14cBxReplayFrame);
#ifdef SKIP_ASM
void tSkelSequenceList::readFromReplayFrame(cBxReplayFrame* data)
{
    int count;
    data->read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        cBoarderSequence* node = newSequence();
        node->readFromReplayFrame(data);
        node->Previous = &Head;
        node->Next = Head.Next;
        Head.Next->Previous = node;
        Head.Next = node;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00157DA0", _$_16cAIUnknown3211A8);

INCLUDE_ASM("_Unknown/tu_00157DA0", _GLOBAL_$D$kAnimArchiveFilename);

INCLUDE_ASM("_Unknown/tu_00157DA0", _GLOBAL_$I$kAnimArchiveFilename);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA18__16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA28__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA30__16cBoarderSequenceb);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA38__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA40__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA48__16cBoarderSequenceif);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA58__16cBoarderSequenceif);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AA90__16cBoarderSequenceif);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AAC0__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AAC8__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AAD8__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", isEventJustSet__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", isEventSet__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", hasEnded__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AB48__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AB50__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AB58__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AB68__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AB80__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AB98__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015ABA0__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015ABB0__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015ABC0__C16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015ABC8__16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015ABD8__C16cBoarderSequencei);

INCLUDE_ASM("_Unknown/tu_00157DA0", __tf16cBoarderSequence);

INCLUDE_ASM("_Unknown/tu_00157DA0", _$_14tAnimBankEntry);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AC98);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015ACD8);

INCLUDE_RODATA("_Unknown/tu_00157DA0", D_003790B8);

INCLUDE_ASM("_Unknown/tu_00157DA0", __tf21cBoarderSequenceState);

INCLUDE_ASM("_Unknown/tu_00157DA0", func_0015AD68);
