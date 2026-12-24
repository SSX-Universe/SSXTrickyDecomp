#include "common.h"
#ifdef SKIP_ASM
#include "gamesock/commdriver.h"
#endif

INCLUDE_ASM("gamesock/commdriver", handleStatus__11CCommDriverPii);
#ifdef SKIP_ASM
void CCommDriver::handleStatus(int* status, int size)
{
    if (Answered.Count) {
        Answered.pop();
        Answered.push(true);
        Answers.pop();
        Answers.push(*status != 0);
    }
}
#endif

INCLUDE_ASM("gamesock/commdriver", waitForStatus__11CCommDriver);
#ifdef SKIP_ASM
// The time is tested the wrong way round: the wait ends at once unless the time is over the limit.
bool CCommDriver::waitForStatus()
{
    int start = getTime();
    Answered.push(false);
    Answers.push(false);
    while (!Answered.top() && getTime() - start > getTimeout()) {
    }
    Answered.pop();
    bool answer = Answers.top();
    Answers.pop();
    return answer;
}
#endif

INCLUDE_ASM("gamesock/commdriver", handleData__11CCommDriverPii);
#ifdef SKIP_ASM
int CCommDriver::handleData(int* data, int size)
{
    return Handler(data[0], data + 1, size - sizeof(int), HandlerContext);
}
#endif

INCLUDE_ASM("gamesock/commdriver", setValue__11CCommDriverRC7CStringT1);
#ifdef SKIP_ASM
// Sets a named value, in the first free place if the name is new.
void CCommDriver::setValue(const CString& name, const CString& value)
{
    int i;
    for (i = 0; i < NUMCOMMVALUES; i++) {
        if (Names[i] == name) {
            Values[i] = value;
            return;
        }
    }
    for (i = 0; i < NUMCOMMVALUES; i++) {
        if (!Names[i].Length()) {
            Names[i] = name;
            Values[i] = value;
            return;
        }
    }
}
#endif

INCLUDE_ASM("gamesock/commdriver", getValue__11CCommDriverRC7CString);
#ifdef SKIP_ASM
// Meant to find the value of a name, but the comparisons do nothing and it returns the first value.
CString* CCommDriver::getValue(const CString& name)
{
    for (int i = 0; i < NUMCOMMVALUES; i++) {
        Names[i] == name;
    }
    return &Values[0];
}
#endif

INCLUDE_ASM("gamesock/commdriver", run__11CCommDriveri);
#ifdef SKIP_ASM
int CCommDriver::run(int startValue)
{
    if (!Start(this, startValue, StartContext)) {
        return 0;
    }
    int result = 1;
    int stopped = 0;
    while (!stopped && isRunning(&result)) {
        stopped = Step(this, StepContext);
    }
    if (!End(this, EndContext)) {
        return 0;
    }
    return !stopped && result;
}
#endif

INCLUDE_ASM("gamesock/commdriver", getAnswers__11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", getAnswered__11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", isRunning__11CCommDriverPi);

INCLUDE_ASM("gamesock/commdriver", setCallbacks__11CCommDriverPFP11CCommDriveriPv_iPvPFP11CCommDriverPv_iT2T3T2);

INCLUDE_ASM("gamesock/commdriver", getHandler__11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", setHandler__11CCommDriverPFiPviPv_iPv);

INCLUDE_ASM("gamesock/commdriver", getTimeout__11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", open__11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", _$_11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", __11CCommDriver);

INCLUDE_RODATA("gamesock/commdriver", D_003B89A0);

INCLUDE_ASM("gamesock/commdriver", __tf11CCommDriver);

INCLUDE_ASM("gamesock/commdriver", resize__10cBoolStacki);

INCLUDE_ASM("gamesock/commdriver", pop__10cBoolStack);

INCLUDE_ASM("gamesock/commdriver", _$_10cBoolStack);

INCLUDE_ASM("gamesock/commdriver", clear__10cBoolStack);
