#ifndef LIB_SPCH_SPCHPRIV_H
#define LIB_SPCH_SPCHPRIV_H

const int SN114LIB_INIT_MAGIC = 0x1789A34;
extern int gSPCH_Initialized;

struct VoxDat {
    /* 0x00 */ unsigned short Format;
    /* 0x02 */ char Unknown02[6];
    /* 0x08 */ unsigned char b8;
    /* 0x09 */ unsigned char b9;
    /* 0x0A */ char Unknown0A[6];
    /* 0x10 */ unsigned short count;
    /* 0x12 */ char Unknown12[2];
    /* 0x14 */ unsigned short filterLength;
    /* 0x16 */ unsigned short level;
    /* 0x18 */ unsigned short index[1];
};

// An event's id and the bank data it belongs to; the first word of an event's data.
struct EventKey {
    /* 0x00 */ unsigned short id;
    /* 0x02 */ unsigned char b2; // matched against VoxDat::b9
    /* 0x03 */ unsigned char b3; // matched against VoxDat::b8
};

// Names a phrase's bank: b3 is the kind of lookup, b2 the event value it uses.
struct PhraseKey {
    /* 0x00 */ unsigned short id;
    /* 0x02 */ unsigned char b2;
    /* 0x03 */ unsigned char b3;
};

// The rule bits a sentence needs.
struct EventSpec {
    /* 0x00 */ unsigned char Unknown00;
    /* 0x01 */ unsigned char mask;
    /* 0x02 */ unsigned char value;
};

struct VoxSentence {
    /* 0x00 */ EventSpec rule;
    /* 0x03 */ unsigned char b3;     // phrase count << 2, filter mode in the low two bits
    /* 0x04 */ unsigned char hdr[1]; // word offsets of the phrases
};

// One phrase of a sentence: up to four sample parameters to match.
struct VoxPhrase {
    /* 0x00 */ PhraseKey key;
    /* 0x04 */ signed char count;
    /* 0x05 */ char Unknown05[3];
    /* 0x08 */ unsigned char ids[4]; // 0 and 0xFF = any, 0xFE = posted for later phrases, else an event value
    /* 0x0C */ unsigned char idx[4];
    /* 0x10 */ unsigned int mask[4];
};

// An event of a bank's data, as iSPCH_SearchEventDat returns it.
struct UnkEventRec {
    /* 0x00 */ unsigned short id;
    /* 0x02 */ unsigned short timeout; // 0 = never times out
    /* 0x04 */ unsigned short level;
    /* 0x06 */ unsigned char count;    // sentences
    /* 0x07 */ signed char extra;      // three-byte rule entries after the sentence offsets
    /* 0x08 */ signed char need;
    /* 0x09 */ signed char priority;   // 100 = top
    /* 0x0A */ unsigned char flags;
    /* 0x0B */ char Unknown0B;
    /* 0x0C */ unsigned short index[1]; // word offsets of the sentences
};

struct RuleEntry {
    unsigned char a, b, c;
};

struct RuleValues {
    int a, b, c;
};

// The rule entries after an event's sentence offsets.
// Descriptive name: eventRules (SSX 3 has the same helper).
inline RuleEntry* eventRules(UnkEventRec* rec)
{
    return reinterpret_cast<RuleEntry*>(reinterpret_cast<char*>(rec) + (((rec->count * 2 + 3) & 0x3FC) + 0xC));
}

// The size and parameters of one sample in a bank.
struct SampleRequest {
    /* 0x00 */ int length;
    /* 0x04 */ int start;
    /* 0x08 */ int count;
    /* 0x0C */ unsigned char ids[4];
};

// One phrase's pick while a sentence is chosen.
struct PhrasePickInfo {
    /* 0x00 */ short id;  // index into the bank table
    /* 0x02 */ short row; // sub-bank row, -1 = none
    /* 0x04 */ unsigned char start;
    /* 0x05 */ unsigned char count;
    /* 0x06 */ unsigned char sel;
    /* 0x07 */ unsigned char flag;
};

struct SentencePickInfo {
    /* 0x00 */ PhrasePickInfo entries[12];
    /* 0x60 */ unsigned char b60;
    /* 0x61 */ unsigned char used;
    /* 0x62 */ unsigned char buf[100];
};

struct Voice {
    /* 0x00 */ unsigned int age;
    /* 0x04 */ unsigned short sub;
    /* 0x06 */ unsigned char active;
    /* 0x07 */ unsigned char slot;
    /* 0x08 */ short busy;
    /* 0x0A */ short next;
    /* 0x0C */ UnkEventRec* sound;
    /* 0x10 */ int data[20];
};

struct VoxEvents {
    /* 0x00 */ int counts[8];
    /* 0x20 */ int a[8];
    /* 0x40 */ int b[8];
    /* 0x60 */ int stolen;
    /* 0x64 */ Voice voices[16];
};

extern VoxEvents gVoxEvents;

// What the sample callback gets.
struct SamplePlayInfo {
    /* 0x00 */ int id;
    /* 0x04 */ int pos;
    /* 0x08 */ int length;
    /* 0x0C */ EventKey key;
    /* 0x10 */ int value;
    /* 0x14 */ int subId;
    /* 0x18 */ int dat;
};

struct SpchCallbacks {
    /* 0x00 */ int (*sample)(SamplePlayInfo* info);
    /* 0x04 */ int (*getRule)(EventKey* key, int rule, int value, int dat);
    /* 0x08 */ void (*setRule)(EventKey* key, int rule, int value, int dat);
    /* 0x0C */ int (*eventRule)(int key);
    /* 0x10 */ int (*reparm)(int attempt, int* data);
};

extern SpchCallbacks gCallbacks;

struct EventDat {
    /* 0x00 */ VoxDat* bank;
    /* 0x04 */ int value;
};

extern EventDat gEventDats[];

struct VoxInGame {
    /* 0x00 */ unsigned short id;
    /* 0x04 */ int value;
};

extern VoxInGame gVoxInGame[8];

extern int gClearCycle;
extern int gGameNum;   // seed
extern int gDataRate;   // sample data rate
extern int gFilterSetting[]; // filter setting per channel
extern int gPreLoadTicks;   // preload ticks

struct VOXBANKHDR {
    /* 0x00 */ unsigned short id;
    /* 0x02 */ unsigned short subId;
    /* 0x04 */ unsigned char flags;
    /* 0x05 */ unsigned char width;
    /* 0x06 */ unsigned char count;
    /* 0x07 */ unsigned char scale;
    /* 0x08 */ unsigned short end;
    /* 0x0A */ unsigned short limit;
    /* 0x0C */ unsigned char rows[1]; // per sample: big-endian offset (0x80 = the same data as sample [1]), parameters
};

extern VOXBANKHDR** gVoxBanks;
extern int gNumBanks;

inline unsigned char* slotData(VOXBANKHDR* slot)
{
    unsigned char* data = reinterpret_cast<unsigned char*>(slot) + (slot->width * ((slot->flags & 15) + 2) + 12);
    return data + ((slot->flags & 0x70) >> 3);
}

#endif
