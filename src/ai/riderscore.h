// Descriptive file name (the real one isn't known).
#ifndef AI_RIDERSCORE_H
#define AI_RIDERSCORE_H

#include "ai/trickname.h"

class cBoarder;
class cBxReplayFrame;

// The rider's crowd and score members. They have a header of their own because ai/ai.h is an interface header: the
// destructors of these two are emitted by the unit that uses them, ai/boarder, after its constructor.

// What a rider keeps at 0x57B0 (unnamed; its size isn't known, 0x70 bytes reach the next one).
class cAIUnknown57B0 {
public:
    cAIUnknown57B0();
    ~cAIUnknown57B0() {}
    // Descriptive name. In line in the rider's constructor (__8cBoarder), which stores through a pointer to this
    // object kept in a register: a direct store to the rider's member doesn't give that.
    void setRider(cBoarder* rider) { Unknown60 = rider; }
    void func_00123AB8();
    void func_00123F08(cBxReplayFrame* frame);
    void func_00123F30(cBxReplayFrame* frame);

    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ float Unknown08; // read by the audio (cBXAudio::GetCrowdTrickLevel)
    /* 0x0C */ char Unknown0C[0x24];
    /* 0x30 */ t4Vector Unknown30; // a direction: the rider's normal is this, tipped up (func_0011DB00)
    /* 0x40 */ int Unknown40;      // a type
    /* 0x44 */ float Unknown44; // the audio reads it at the rider's 0x57F4 (func_002174F8)
    /* 0x48 */ char Unknown48[0x4];
    /* 0x4C */ float Unknown4C; // the audio fades the music over it and Unknown50 (func_0021B828)
    /* 0x50 */ float Unknown50;
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ cBoarder* Unknown60; // the rider
    /* 0x64 */ char Unknown64[0xC];
};
// descriptive name
struct tRiderScoreEvent {
    tRiderScoreEvent() { Type = 0; }
    int getType() const { return Type; } // descriptive name; as a plain member the HUD's two tests of it are merged
    int getValue() const { return Value; } // descriptive name

    /* 0x00 */ int Type;
    /* 0x04 */ int Value; // descriptive name: what the HUD shows, mostly points
    /* 0x08 */ float Duration; // descriptive names: the HUD shakes by Time / Duration
    /* 0x0C */ float Time;
    /* 0x10 */ int Unknown10; // points; they pick the colour the HUD draws a landed score in
};

// The counts of a rider's run (unnamed): the part at 0x74 of cAIUnknown5820, cleared in one go.
struct tAIUnknown5894 {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[4];
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char Unknown1C[4];
    /* 0x20 */ int AwardPoints;
    /* 0x24 */ int Awards500;
    /* 0x28 */ int Awards2000;
    /* 0x2C */ int Awards5000;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ char Unknown50[8];
    /* 0x58 */ float Unknown58;
    /* 0x5C */ char Unknown5C[8];
    /* 0x64 */ float Unknown64;
    /* 0x68 */ float Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ tTrickNameDef Unknown74; // the trick Unknown70 was scored by
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ char Unknown84[0x38];
};

// Scoring state at rider offset 0x5820. Replay frames store the first 0x24C bytes.
class cAIUnknown5820 {
public:
    cAIUnknown5820();
    ~cAIUnknown5820() {}
    void func_00156DE0(int arg);
    void func_00155D98();
    float func_00155410();
    int func_00155440();
    int func_001554C0();
    char* func_00155538(int* flag);
    int func_00155588();
    void func_00155A20();
    void func_00156E80();
    float func_00155AA8();
    float func_00155B10(int points);
    void func_00155BB8(float arg);
    void func_00157980(cBxReplayFrame* frame);
    void func_001579A8(cBxReplayFrame* frame);
    void func_00155CD0(float arg);
    void func_00155C60(int flag, float value);
    void func_00155CA0(int value);
    void func_00155DC8(float value);
    void func_00155E00(int angle);
    void func_00155E68(int angle);
    void func_00155EE8(int type);
    void func_00156050(int type);
    void func_00156148(int type, float value);
    float func_00156568(int type);
    float func_00156618(int arg1, int rail, int arg3, int arg4);
    void func_00156898();
    int func_00156900(int points);
    // Descriptive name: the HUD's loops keep the address of the scoring state, as an inline accessor makes them do.
    const tRiderScoreEvent& getEvent(int index) const { return Events[index]; }
    int func_001568B0(int count);
    void func_00157008();
    int func_00157198(int angle);
    int func_00157088(const tTrickNameDef* trick, int arg);
    int func_00157268(const tTrickNameDef* trick);
    int func_00157490(tTrickNameDef* trick, int arg2, int type, int arg4);
    int func_00157C50();
    const char* func_00157978();
    void func_001579E0(const tTrickNameDef* trick);
    void func_001571E0(int type);
    void func_00157330(int type, int value, int arg, float duration);

    /* 0x000 */ char Unknown00[0xC];
    /* 0x00C */ int Unknown0C;
    /* 0x010 */ int Unknown10;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ int Unknown1C;
    /* 0x020 */ int Unknown20;
    /* 0x024 */ float Score;
    /* 0x028 */ float Multiplier;
    /* 0x02C */ float Unknown2C;
    /* 0x030 */ int Angle30;
    /* 0x034 */ int Angle34;
    /* 0x038 */ int Unknown38;
    /* 0x03C */ int Unknown3C;
    /* 0x040 */ int Unknown40;
    /* 0x044 */ int Unknown44;
    /* 0x048 */ int Best48;
    /* 0x04C */ int Best4C;
    /* 0x050 */ float Unknown50;
    /* 0x054 */ float Unknown54;
    /* 0x058 */ int Unknown58;
    /* 0x05C */ int Unknown5C;
    /* 0x060 */ int Unknown60[3];
    /* 0x06C */ char Unknown6C[8];
    /* 0x074 */ tAIUnknown5894 Unknown74;
    /* 0x130 */ char Unknown130[0x28];
    /* 0x158 */ int Unknown158;
    /* 0x15C */ tRiderScoreEvent Events[12];
    /* 0x24C */ cBoarder* Unknown24C; // the rider
    /* 0x250 */ char Unknown250[0x70]; // the name of the last trick
};

#endif /* AI_RIDERSCORE_H */
