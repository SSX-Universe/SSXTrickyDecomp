#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "commdriver.h"
#include "gamesock/commdriver.h"
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot4__11CCommDriverPii);
#ifdef SKIP_ASM
// Takes an answer for the newest slot 6 call.
void CCommDriver::unknownSlot4(int* value, int size)
{
    if (Unknown00.Count) {
        Unknown00.pop();
        Unknown00.push(true);
        Unknown0C.pop();
        Unknown0C.push(*value != 0);
    }
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot6__11CCommDriver);
#ifdef SKIP_ASM
// Waits for an answer. Retail goes on waiting only while the time since the start (slot 7 is the clock) is over the limit
// (slot 8), which looks like a reversed test.
bool CCommDriver::unknownSlot6()
{
    int start = unknownSlot7();
    Unknown00.push(false);
    Unknown0C.push(false);
    while (!Unknown00.top() && unknownSlot7() - start > unknownSlot8()) {
    }
    Unknown00.pop();
    bool answer = Unknown0C.top();
    Unknown0C.pop();
    return answer;
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot3__11CCommDriverPii);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot3(int* data, int size)
{
    return Unknown18(data[0], data + 1, size - 4, Unknown1C);
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot14__11CCommDriverRC7CStringT1);
#ifdef SKIP_ASM
// Sets a named value, in the first free place if the name is new.
void CCommDriver::unknownSlot14(const CString& name, const CString& value)
{
    int i;
    for (i = 0; i < 10; i++) {
        if (Unknown38[i] == name) {
            Unknown100[i] = value;
            return;
        }
    }
    for (i = 0; i < 10; i++) {
        if (!Unknown38[i].Length()) {
            Unknown38[i] = name;
            Unknown100[i] = value;
            return;
        }
    }
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot15__11CCommDriverRC7CString);
#ifdef SKIP_ASM
// Looks like a search for the value of a name, but retail ignores the comparisons and returns the first value.
CString* CCommDriver::unknownSlot15(const CString& name)
{
    for (int i = 0; i < 10; i++) {
        Unknown38[i] == name;
    }
    return &Unknown100[0];
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot13__11CCommDriveri);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot13(int value)
{
    if (!Unknown20(this, value, Unknown24)) {
        return 0;
    }
    int result = 1;
    int stopped = 0;
    while (!stopped && unknownSlot12(&result)) {
        stopped = Unknown28(this, Unknown2C);
    }
    if (!Unknown30(this, Unknown34)) {
        return 0;
    }
    return !stopped && result;
}
#endif

INCLUDE_ASM("gamesock/commdriver", getAnswers__11CCommDriver);
#ifdef SKIP_ASM
cBoolStack* CCommDriver::getAnswers()
{
    return &Unknown0C;
}
#endif

INCLUDE_ASM("gamesock/commdriver", getAnswered__11CCommDriver);
#ifdef SKIP_ASM
cBoolStack* CCommDriver::getAnswered()
{
    return &Unknown00;
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot12__11CCommDriverPi);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot12(int* result)
{
    *result = 1;
    return 0;
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot11__11CCommDriverPFP11CCommDriveriPv_iPvPFP11CCommDriverPv_iT2T3T2);

INCLUDE_ASM("gamesock/commdriver", unknownSlot10__11CCommDriver);
#ifdef SKIP_ASM
tCommHandler CCommDriver::unknownSlot10()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot9__11CCommDriverPFiPviPv_iPv);

INCLUDE_ASM("gamesock/commdriver", unknownSlot8__11CCommDriver);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot8()
{
    return 5;
}
#endif

INCLUDE_ASM("gamesock/commdriver", unknownSlot1__11CCommDriver);
#ifdef SKIP_ASM
void CCommDriver::unknownSlot1()
{
}
#endif

INCLUDE_ASM("gamesock/commdriver", _$_11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", __11CCommDriver);

INCLUDE_RODATA("gamesock/commdriver", D_003B89A0);

INCLUDE_ASM("gamesock/commdriver", __tf11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", resize__10cBoolStacki);

INCLUDE_ASM("gamesock/commdriver", pop__10cBoolStack);

INCLUDE_ASM("gamesock/commdriver", _$_10cBoolStack);

INCLUDE_ASM("gamesock/commdriver", clear__10cBoolStack);
