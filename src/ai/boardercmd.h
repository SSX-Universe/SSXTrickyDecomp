// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERCMD_H
#define AI_BOARDERCMD_H

// One frame's command for a rider (SSX 3's name; there it is a union of the controls' own layouts too, named as below).
// cBoarder::func_00122E50 fills it in, cBoarderHandler::func_0011C9A0 gives it to the control in use and cReplayCache
// records it. The bump, fakie, landing, gate-to-base, prewind, rail slide and wipe-out controls read the cruise layout.
union tControlCmd {
    struct {
        unsigned int Reset : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        int Unknown23 : 2;
        int Unknown25 : 2;
        // The stick values, -1 to 1 (descriptive names).
        float getUnknown5() const { return Unknown5 / 31.0f; }
        float getUnknown11() const { return Unknown11 / 31.0f; }
        float getUnknown17() const { return Unknown17 / 31.0f; }
        float getUnknown23() const { return Unknown23 == -1 ? -1.0f : Unknown23 == 1 ? 1.0f : 0.0f; }
        float getUnknown25() const { return Unknown25 == -1 ? -1.0f : Unknown25 == 1 ? 1.0f : 0.0f; }
    } CruiseCmd;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Reset : 1;
        int Unknown2 : 6;
        int Unknown8 : 6;
        int Unknown14 : 6;
        int Unknown20 : 6;
        int Unknown26 : 2;
        int Unknown28 : 2;
        float getUnknown2() const { return Unknown2 / 31.0f; }
        float getUnknown8() const { return Unknown8 / 31.0f; }
        float getUnknown14() const { return Unknown14 / 31.0f; }
        float getUnknown20() const { return Unknown20 / 31.0f; }
        float getUnknown26() const { return Unknown26 == -1 ? -1.0f : Unknown26 == 1 ? 1.0f : 0.0f; }
        float getUnknown28() const { return Unknown28 == -1 ? -1.0f : Unknown28 == 1 ? 1.0f : 0.0f; }
    } NaturalAirCmd;
    struct {
        int Unknown0 : 6;
        float getUnknown0() const { return Unknown0 / 31.0f; }
    } GateCmd;
    /* 0x0 */ unsigned int Data[1];

    bool operator!=(const tControlCmd& cmd) const
    {
        for (int i = 0; i < 1; i++) {
            if (Data[i] != cmd.Data[i]) {
                return true;
            }
        }
        return false;
    }
};

#endif /* AI_BOARDERCMD_H */
