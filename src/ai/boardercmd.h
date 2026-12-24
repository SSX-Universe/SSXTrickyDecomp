// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERCMD_H
#define AI_BOARDERCMD_H

// Descriptive name: the value of a direction that is -1, 0 or 1.
#define commandDirection(value) ((value) == -1 ? -1.0f : (value) == 1 ? 1.0f : 0.0f)

// What the player's pad or the computer tells a rider to do in one frame. getControlCmd fills in the struct of the control the
// rider is in, and that control reads it; cReplayCache records it. The names are those of SSX 3's commands where it has them, or
// of the controls the player has for them (eInputStates, eInputAxes). Turns and the like go from -31 to 31 and the getters return
// them as -1 to 1; directions are -1, 0 or 1.
union tControlCmd {
    // Also for the bump, the jump, the landings, riding fakie and coming out of the gate.
    struct {
        unsigned int Reset : 1;
        unsigned int JumpPressed : 1;
        unsigned int JumpHeld : 1;
        unsigned int BoostHeld : 1;
        unsigned int BoostPressed : 1;
        int CruiseTurn : 6;
        int CruiseCrouch : 6;
        int CruiseBrake : 6;
        int ShoveSide : 2;
        int ShoveFwd : 2;

        float getCruiseTurn() const { return CruiseTurn / 31.0f; }
        float getCruiseCrouch() const { return CruiseCrouch / 31.0f; }
        float getCruiseBrake() const { return CruiseBrake / 31.0f; }
        float getShoveSide() const { return commandDirection(ShoveSide); }
        float getShoveFwd() const { return commandDirection(ShoveFwd); }
    } CruiseCmd;
    struct {
        unsigned int Reset : 1;
        unsigned int JumpPressed : 1;
        unsigned int JumpHeld : 1;
        unsigned int SpinMode : 1; // RailBalance turns the rider on the rail
        unsigned int BoostHeld : 1;
        int RailBalance : 6;
        int CruiseCrouch : 6;
        int RailSpin : 6;

        float getRailBalance() const { return RailBalance / 31.0f; }
        float getCruiseCrouch() const { return CruiseCrouch / 31.0f; }
        float getRailSpin() const { return RailSpin / 31.0f; }
    } RailslideCmd;
    struct {
        unsigned int Reset : 1;
        unsigned int JumpHeld : 1;
        unsigned int JumpAbort : 1;
        unsigned int BoostHeld : 1;
        unsigned int TurnMode : 1; // PrewindSpin turns the rider instead of winding up
        int PrewindSpin : 6;
        int PrewindFlip : 6;
        int PrewindTurn : 6;

        float getPrewindSpin() const { return PrewindSpin / 31.0f; }
        float getPrewindFlip() const { return PrewindFlip / 31.0f; }
        float getPrewindTurn() const { return PrewindTurn / 31.0f; }
    } PrewindCmd;
    struct {
        unsigned int GrabPressed : 1; // any grab
        unsigned int Reset : 1;
        int CruiseCrouch : 6;
        int CruiseTurn : 6;
        int PrewindSpin : 6;
        int PrewindFlip : 6;
        int ShoveSide : 2;
        int ShoveFwd : 2;

        float getCruiseCrouch() const { return CruiseCrouch / 31.0f; }
        float getCruiseTurn() const { return CruiseTurn / 31.0f; }
        float getPrewindSpin() const { return PrewindSpin / 31.0f; }
        float getPrewindFlip() const { return PrewindFlip / 31.0f; }
        float getShoveSide() const { return commandDirection(ShoveSide); }
        float getShoveFwd() const { return commandDirection(ShoveFwd); }
    } NaturalAirCmd;
    struct {
        unsigned int GrabID : 8; // the grab held, kIS_CanadianBacon to kIS_NoGrab
        unsigned int Reset : 1;
        unsigned int Tweak : 1;
        unsigned int LateSpinMode : 1; // Spin and Flip start a late spin, not LateSpin and LateFlip
        unsigned int RandomGrab : 1;
        int Spin : 2;
        int Flip : 2;
        int LateSpin : 2;
        int LateFlip : 2;
        int AirTurn : 2;
        int AirTilt : 2;
        int ShoveSide : 2;
        int ShoveFwd : 2;

        float getSpin() const { return commandDirection(Spin); }
        float getFlip() const { return commandDirection(Flip); }
        float getLateSpin() const { return commandDirection(LateSpin); }
        float getLateFlip() const { return commandDirection(LateFlip); }
        float getAirTurn() const { return commandDirection(AirTurn); }
        float getAirTilt() const { return commandDirection(AirTilt); }
        float getShoveSide() const { return commandDirection(ShoveSide); }
        float getShoveFwd() const { return commandDirection(ShoveFwd); }
    } SpinCmd;
    struct {
        unsigned int Reset : 1;
        int AirTurn : 6;
        int AirTilt : 6;
    } WipeoutCmd;
    struct {
        int Anticipate : 6;

        float getAnticipate() const { return Anticipate / 31.0f; }
    } GateCmd;
    struct {
        unsigned int Continue : 1;
    } LessonWaitCmd;
    unsigned int Data[1]; // all of it, to compare

    // Descriptive name: hits the rider on one side, -1 left or 1 right.
    void setAttack(int side) { CruiseCmd.ShoveSide = side; }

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
