// Descriptive file name (the real one isn't known).
#ifndef UNKNOWN_TU_00138210_H
#define UNKNOWN_TU_00138210_H

#include "ai/boarderhandler.h"
#include "replay/recordheader.h"

// The input word a computer rider makes each frame, in place of the pad's. Each handler fills it in its own way.
union tComputerInput {
    // Descriptive name: which side to hit a rider on. An inline setter, inferred: func_001389C8 has it in line, and
    // with the field assigned there directly it drops to 95.65%.
    void setAttack(unsigned int side) { Ground.Unknown23 = side; }

    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 6;
        unsigned int Unknown7 : 6;
        unsigned int Unknown13 : 10;
        unsigned int Unknown23 : 2;
        unsigned int Unknown25 : 7;
    } Ground;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        unsigned int Unknown23 : 9;
    } Air;
    struct {
        int Unknown0 : 6;
        unsigned int Unknown6 : 26;
    } Rail;
    struct {
        unsigned int Unknown0 : 8;
        int Unknown8 : 6;
        unsigned int Unknown14 : 18;
    } Sit;
    struct {
        unsigned int Unknown0 : 8;
        unsigned int Unknown8 : 4;
        int Unknown12 : 2;
        int Unknown14 : 2;
        unsigned int Unknown16 : 4;
        int Unknown20 : 2;
        int Unknown22 : 2;
        unsigned int Unknown24 : 8;
    } Spin;
};

// Saved immediately after the boarder handler, starting at 0x860.
class cComputerState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown868;
    /* 0x0C */ float Unknown86C;
    /* 0x10 */ float Unknown870;
    /* 0x14 */ float Unknown874;
    /* 0x18 */ int Unknown878;
    /* 0x1C */ int Unknown87C;
    /* 0x20 */ int Unknown880;
    /* 0x24 */ int Unknown884;
    /* 0x28 */ float Unknown888;
    /* 0x2C */ float Unknown88C;
    /* 0x30 */ int Unknown890;
    /* 0x34 */ int Unknown894;
    /* 0x38 */ int Unknown898;
    /* 0x3C */ short HandlerIndex;
    /* 0x3E */ char Unknown89E[2];
};

class cComputer : public cBoarderHandler, public cComputerState {
public:
    typedef void (cComputer::*Handler)(tComputerInput*);
    cComputer(const int bucket);
    virtual ~cComputer();
    float calcTurn(const t4vect& target);
    void func_001383B0();
    virtual void func_00116AB8();
    virtual void func_00122E50(tComputerInput* input);
    virtual float func_00122E20();
    void func_001389C8(tComputerInput* input);
    void func_00138628(tComputerInput* input);
    void func_001387E8(tComputerInput* input);
    void func_001389C0(tComputerInput* input);
    void func_00138AC0(tComputerInput* input);
    void func_00138B60(tComputerInput* input);
    void func_00138BB8(tComputerInput* input);
    void func_00138D60(tComputerInput* input);
    // The handlers of D_0031D318 (SSX 3 names), in _Unknown/tu_001371E0.
    void followPathCruise(tComputerInput* input);
    void jumpSetupCruise(tComputerInput* input);
    void attackTargetCruise(tComputerInput* input);
    void avoidTargetCruise(tComputerInput* input);
    float calcTilt(const t4vect& target);
    int func_00139210();
    bool func_001396C8(int* value); // whether a rider is near enough to attack (value 1) or to avoid (0)
    bool func_001392A8(float* angle, int* passed, int* left, int* right);
    bool func_001393E0(float* angle, int* passed);
    bool func_001394E0(int* value);
    bool func_00139928(int index);
    void func_00139D58(int left, int right);
    int func_001399A8();
    int func_00139A30();
    bool func_00139AB8();
    float func_0013A0F0();
    void func_00139F60(tComputerInput* input);
    void func_0013A028(tComputerInput* input);
    void func_0013A220();
    void func_0013A2B0();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_0013A5A0(int index);

    /* 0x8A0 */ Handler CurrentHandler;
};

extern cComputer::Handler D_0031D318[];

// Inlined into readFromReplayFrame; the compiler also emits the out-of-line copy at 0x13A5A0.
inline void cComputer::func_0013A5A0(int index)
{
    CurrentHandler = D_0031D318[index];
    HandlerIndex = index;
}

#endif /* UNKNOWN_TU_00138210_H */
