#ifndef AI_ANIMBANK_H
#define AI_ANIMBANK_H

#include "ai/asyncbigfile.h"
#include "math/vector.h"

// Named by the allocation tag of its buffer, "AnimMemBank" (0x378FA0, in init).
class tAnimMemBank {
public:
    tAnimMemBank();
    ~tAnimMemBank();
    // Descriptive name: takes memory for animations of this size.
    void init(int size);
    // Descriptive name: frees the bank's memory.
    void purge();
    // Descriptive name: gives the next block of the bank, rounded up to 128 bytes.
    char* allocate(int size);
    // Descriptive name: makes the whole bank free again.
    void reset();

    /* 0x00 */ char* Buffer;
    /* 0x04 */ char* Next;
    /* 0x08 */ int Used;
    /* 0x0C */ int Size;
};

// descriptive name
struct tSequenceFrames {
    /* 0x00 */ int NameHash;
    /* 0x04 */ int Unknown04; // an index into the bank's table of offsets
    /* 0x08 */ char Unknown08;
    /* 0x09 */ unsigned char ChildCount;
    /* 0x0A */ unsigned short Count;
    /* 0x0C */ unsigned short Marks[4]; // frames where something happens in the animation, 0xFFFF for none
    /* 0x14 */ unsigned short SoundFrames[4]; // the frames at which the sounds start, 0xFFFF for none
    /* 0x1C */ unsigned short Sounds[4]; // the sounds the animation plays
};

// A joint of a skeleton (descriptive name). Size 0x54.
struct tAnimJoint {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ short Unknown10; // the part ID of the model part its parent is in (copyBones)
    /* 0x12 */ short Unknown12; // its parent's number in that part, -1 for none
    /* 0x14 */ unsigned short Flags; // descriptive name: 1 and 2 each add three tracks
    /* 0x16 */ short Unknown16; // the joint it takes the tracks of when the animation is played mirrored
    /* 0x18 */ t3Vector Unknown18; // the position it starts from
    /* 0x24 */ t3Vector Unknown24; // the angles it starts from
    /* 0x30 */ t3Vector Unknown30; // for a mirrored animation: added to the angles after Unknown3C
    /* 0x3C */ t3Vector Unknown3C; // the angles' factors in a mirrored animation
    /* 0x48 */ t3Vector Unknown48; // the position's factors in a mirrored animation
};

// Descriptive name: a track of an animation being read.
struct tAnimTrack {
    /* 0x0 */ const char* Data;

    // Descriptive name: the track's value at a time.
    float getValue(float time);
    // Descriptive name: the value of one segment of a track at a time.
    float getSegmentValue(const unsigned char* data, float time);
};

// descriptive name
class tSequenceAnim {
public:
    tSequenceAnim();
    // Descriptive name: points the animation at its frames and tracks.
    void setData(tSequenceFrames* frames, char* first, char* second);
    // Descriptive name: finds the track of each joint's values.
    void setupTracks(const tAnimJoint* joints, int count);
    // Descriptive name: deletes the animation and its parts.
    void destroy();

    /* 0x000 */ int AnimIndex;
    /* 0x004 */ int BankIndex;
    /* 0x008 */ tSequenceFrames* Frames;
    /* 0x00C */ tSequenceAnim* Children[8];
    /* 0x02C */ int Unknown02C[30]; // where each joint's tracks start in Unknown0A4
    /* 0x0A4 */ char* Unknown0A4[128];
    /* 0x2A4 */ char* First;
    /* 0x2A8 */ char* Second;
};

// descriptive name
struct tAnimFileHeader {
    /* 0x00 */ short Unknown00;
    /* 0x02 */ short Count;
    /* 0x04 */ int FirstOffset;
    /* 0x08 */ int SecondOffset;
};

// descriptive name
struct tAnimKey {
    // Retail inlines both; each takes its argument by value.
    void operator=(tAnimKey other)
    {
        Bank = other.Bank;
        Anim = other.Anim;
    }
    bool operator==(tAnimKey other) const { return Bank == other.Bank && Anim == other.Anim; }
    bool operator!=(tAnimKey other) const { return Bank != other.Bank || Anim != other.Anim; }

    /* 0x00 */ unsigned short Bank;
    /* 0x02 */ unsigned short Anim;
};
extern const tAnimKey kAnimIDInvalid; // in animation/skelsequence

// descriptive name
class tAnimBankEntry {
public:
    tAnimBankEntry()
    {
        Bank = 0;
        Header = 0;
        Records = 0;
        First = 0;
        Second = 0;
        Request = -1;
    }
    ~tAnimBankEntry() { reset(); }
    // Descriptive name: where the first joint of an animation is at its start.
    void getPosition(int anim, t4Vector& position);
    // Descriptive name: when a mark of an animation comes, as a share of its length.
    float getMarkTime(int anim, int mark);
    // Descriptive name: the frame of a sound mark, -1 if there is none.
    int getSoundMark(int anim, int index);
    // Descriptive name: sets one of the sounds or marks of an animation, -1 for none.
    void setSoundMark(int anim, int index, int value);
    // Descriptive name: makes the object that plays an animation of the bank.
    tSequenceAnim* createAnim(int anim);
    // Descriptive name: loads the bank's file and unpacks it.
    void load(int index);
    // Nothing calls it. That it belongs to this class is taken from its place between load and startLoad.
    int func_001589B0();
    // Descriptive name: asks for the bank's file.
    void startLoad(cAsyncBigFile* file, int index);
    // Descriptive name: whether the bank's file is there.
    int updateLoad(cAsyncBigFile* file);
    // Descriptive name: forgets the bank's data.
    void reset();
    // Descriptive name: enters the bank's animations in the table of keys, by the hash of their names.
    void mapNames(tAnimKey* key);
    // Descriptive name: finds the parts of a loaded bank.
    void setData(char* data);

    /* 0x00 */ tAnimMemBank* Bank;
    /* 0x04 */ tAnimFileHeader* Header;
    /* 0x08 */ tSequenceFrames* Records;
    /* 0x0C */ char* First;
    /* 0x10 */ char* Second;
    /* 0x14 */ int Request;
};

// Descriptive names: the sets of animation banks cAnimBankMan::loadMode loads.
enum tAnimBankMode { kAnimBanks_FrontEnd = 0, kAnimBanks_Race = 1, kAnimBanks_Lesson = 2, kAnimBanks_None = 4 };

// The animation manager at gAnimBankMan. Each entry points back to the shared bank.
// Descriptive name: The manager of the animation banks.
class cAnimBankMan {
public:
    cAnimBankMan();
    // Descriptive name: frees the animations' memory.
    void purge();
    // Descriptive name: takes memory for the animations of all banks.
    void init(int size);
    // Descriptive name: the bank and the number of an animation.
    tAnimKey getKey(int index);
    // Descriptive name: makes the object that plays an animation, with one for each of its parts.
    tSequenceAnim* createAnim(tAnimKey key);
    // Descriptive name: loads the banks a part of the game needs, at once or in the background.
    void loadMode(int mode, int immediate, int* list, int count);
    // Descriptive name: whether every bank asked for has been loaded.
    int isLoaded();
    // Descriptive names: retail inlines these. It copies the key before each call, as an argument passed by value.
    float getMarkTime(tAnimKey key, int mark) { return Entries[key.Bank].getMarkTime(key.Anim, mark); }
    int getMark(tAnimKey key, int index) { return Entries[key.Bank].getSoundMark(key.Anim, index); }
    void setMark(tAnimKey key, int index, int value) { Entries[key.Bank].setSoundMark(key.Anim, index, value); }
    void getPosition(tAnimKey key, t4Vector& position) { Entries[key.Bank].getPosition(key.Anim, position); }
    // Descriptive name: forgets every bank.
    void reset();
    void func_00159140(int immediate);
    // Descriptive name: loads the banks a race needs, by its riders.
    void loadRace(int immediate);
    // Descriptive name: loads the animations of a race.
    void loadRaceBanks(int immediate);
    // Descriptive name: loads a bank, at once or in the background.
    void loadBank(int index, int immediate);
    // Descriptive name: enters the animations of every bank in the table of keys.
    void mapNames();
    void InitAnimationNameHash();

    /* 0x000 */ tAnimMemBank Bank;
    /* 0x010 */ int Mode;
    /* 0x014 */ int Unknown014;
    /* 0x018 */ int Pending[0x1BE];
    /* 0x710 */ cAsyncBigFile File;
    /* 0x724 */ tAnimBankEntry Entries[0x1BE];
};
// Descriptive name: The manager of the animation banks.
extern cAnimBankMan gAnimBankMan;
// Descriptive name: The path of the archive of the animations.
extern char kAnimArchiveFilename[]; // "data/char/anm.big"; bx/appman's cApplication::InitOnce opens it too

#endif
