// Descriptive file name (the real one isn't known).
// Included by ai/ai.h, after the types that the rider's members need. The rider's type info and inline functions are in ai/boarder
// in the original. No #pragma interface here: in retail the units that include this header have cBoarderCache's type name,
// and those with a class derived from cBoarder have copies of its functions.
#ifndef AI_BOARDER_H
#define AI_BOARDER_H

#include "object/objunknown346488.h"

// A rider (what the game's rider list holds). RTTI name "8cBoarder" (type-info function 0x122EB0, vtable
// 0x367640); Tricky's boarder is SSX 3's cRider. Its RTTI bases are cBoarderCache (the vtable pointer at offset
// 0, vtable 0x3676F0, destructor 0x122FF8) and cBoarderState at 0x10 (a cReplayRecordHeader); the members of
// both are listed here as the rider's own for now.
class cBoarderCache {
public:
    virtual ~cBoarderCache() {}
    virtual void func_00122FF0() {}
    virtual void func_00122FE8() {}
    virtual void func_00122FE0() {}
    virtual void func_00122FD8() {}
    virtual int func_00122FD0() { return 0; }
    virtual int func_00122FC8() { return 0; }
};

// Descriptive name: a row of a matrix by value. Retail has the copy in line in functions 0x11A098 and 0x136C48.
inline t4Vector getRow(const t4Matrix& matrix, int row)
{
    t4Vector v = matrix.Rows[row];
    return v;
}

// A matrix of the rider at 0x5760, unnamed: his constructor runs one for each of its rows. Size 0x40.
struct tAIUnknown5760 {
    /* 0x00 */ t4Vector Rows[4];
};

class cBoarder : public cBoarderCache, public cBoarderState {
public:
    // Descriptive name: the point a distance ahead of the rider, the way he moves. In line in functions 0x118610 and 0x118830:
    // written in place, they drop to 83.9% and 97.6%.
    t4Vector getAhead(float distance) const { return Unknown140 + distance * !Unknown150; }
    // Descriptive name. Inline in func_00118F10: in place it falls from 100% to 46.9%.
    int getPlace() const { return Unknown110; }
    // SSX 3's name (cRider::getVelocity). Inline in func_00118F10, with the same numbers.
    const t4Vector& getVelocity() const { return Unknown150; }

    cBoarder();
    virtual ~cBoarder();
    virtual void update();
    virtual void func_00116AB8();
    virtual void func_00122E50(tComputerInput* input);
    virtual void func_0011A348(tPathEventNode* event);
    virtual void func_0011A798(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void func_0011A7A0(float value);
    virtual float func_00122E20();
    virtual void func_00122D90(int value);
    virtual void func_00122D88(float value);
    virtual void func_00122D80(float value);
    virtual void func_00122D78();
    virtual void func_00122D70();
    virtual void func_00122D68();
    virtual void func_00122D60();
    void func_00117180();
    void func_00117190();
    bool func_00122CE0(int type);
    float func_00122D00(float from, float to, unsigned char amount);
    void func_00129628();
    void func_00126748();
    void func_001166F0();
    void func_00123FC8();
    void func_00129500();
    void func_00118F10(float time);
    void func_0011DB00(t4Vector& axis, float& angle);
    bool func_00124920(cBoarder* other, tAIUnknownSlot* slot, const t4Vector& direction, float impulse);
    void func_00124DD0(const t4Vector& normal, int arg);
    void func_001257A0(const t4Vector& normal);
    void func_00125088();
    void func_00125A00(struct tInstanceRecord* inst, const tAIUnknownWipeOut& hit, const struct tIntersectInfo& info,
                       float depth);
    void func_00125CB8();
    bool func_00126250();
    void func_00126540(const tAIUnknownWipeOut& hit, const t4Vector& normal, float speed);
    void func_00125C48(const t4Vector& vector);
    void func_0012B340(t4Vector& position, t4Vector& velocity, float time, int fine);
    void func_001267A0(const t4Vector& offset);
    bool func_00128AE8(); // whether there is ground under the board
    void func_00126948(float value);
    bool func_001272E8(bool start, int tweak);
    void func_00126AC8(float value);
    void func_00126B38(float first, float second);
    void func_00126C00(float value);
    void func_00126C78(float value);
    void func_00126E30();
    void func_00126FC0();
    void func_00127298();
    void func_00127918(float x, float y);
    void func_00127D08();
    void func_00127E80();
    void func_00128150();
    void func_00128470();
    void func_001284E0(float value);
    void func_00128E20();
    void func_00128E90(const t4Vector& axis, float angle);
    void func_00129008();
    void func_0012AE18(float value);
    bool func_0012BA78(const t4Vector& normal, float& angle, float& turn);
    void func_0012BEE0();
    void func_0011A7B0();
    void func_0011A7D0(int flag);
    void func_0011F608(int arg);
    void func_00116A68(int count, tAIUnknownEntry* entry);
    int func_00122D38();
    void func_00122D40(int value);
    int func_00122D48();
    void func_00122D50(int value);
    int func_00122D58();
    int func_00122E10();
    void func_00122E18(int value);
    int func_00122E30();
    int func_00122E38();
    int func_00122E40();
    int func_00122E48();
    int func_00122E90();
    void func_00122EA8();
    void func_00122E58();
    void func_00122E68();
    bool func_00122E78();
    bool func_00122E98();
    float func_0011EA20();
    bool func_0011F430();
    void func_0011F440(int value);
    int func_0011F468();
    void func_0011E910(float value);
    void func_0011E930(float value);
    void func_00118068(cEventPath* first, cAIPath* second);
    void func_0011F3B8(int flag, float value);
    void func_0011DA40();
    void func_0011E6F8(int amount);
    void func_0011D438();
    void func_0011D038(bool first, bool second);
    int func_0011F118();
    bool func_0011F350();
    void func_0011F3F8(int flag);
    void func_0011A7A8();
    void func_0011F610(int arg);
    void func_00116A88(int flag);
    void func_0011E988();
    void func_0011E9A0();
    void func_0011AFA8();
    void func_0011AFE8();
    void func_0011E958(float value);
    void func_0011E608(int points);
    cBxCamera* func_0011CA88();
    void func_0011CAE8(const t4Vector& position, const t4Vector& vector, int flag, float value, float arg);
    int func_0011D998();
    int func_0011D9E0();
    bool func_0011F488();
    void func_0011CFF0(float value);
    void func_0011B018(float value);
    void func_0011A840(int arg);
    void func_0011E660(float value);
    void func_0011E8A0(float value);
    bool func_0011CAC0();
    int func_0011D3D8();
    int func_0011D368();
    float func_0011D7B0();
    float func_0011EA00();
    float func_0011E9D8();
    int func_0011EA28();
    void func_0011EA70(cBoarder* other);
    void func_0011EAF8(cBoarder* other);
    void func_0011EBF8(cBoarder* other);
    void func_0011ECF8(cBoarder* other);
    void func_0011EF00(int which);
    void func_0011EFD8();
    float func_001170D0();
    void func_0011F050(cBoarder* other);
    t4Vector func_00122D98(const t4Vector& vector);
    void func_0011D4E8();
    void func_0011D830(const tAIUnknownWipeOut& wipeOut);
    int func_0011F2A0();
    void func_00116A18(int flag);
    void func_00119BE0(float first, float second);
    void func_00119C90(float first, float second, int third);
    void func_00118090();
    void func_00118298();
    void func_00118610(int leave);
    void func_00118C08(float ahead);
    void func_0011A098(const t4Matrix& start);
    void func_00118830(int arg);
    void func_00119220(float value, int arg);
    void func_00119D30(float first, float second, int third);
    void func_0011A020(float first, float second, int index);
    void func_0011B1F8();
    void func_00117170();
    /* 0x000 */ // vtable pointer (cBoarderCache's)
    /* 0x010 */ // cBoarderState (0x460 bytes; 16-byte aligned)
    /* 0x470 */ cBoarderSphereTree Unknown470;
    /* 0x6E0 */ t4vect Unknown6E0[2]; // the corners the box at 0x700 is set to
    /* 0x700 */ cBroadPhaseBox Unknown700; // its edges follow Unknown6E0
    /* 0x788 */ int Unknown788; // the motion type the sound last started with (cBXAudio::BeginRiderSound, Unknown424's value)
    /* 0x78C */ int Unknown78C; // the same
    /* 0x790 */ int Unknown790; // the surface type the sound last started with
    /* 0x794 */ int Unknown794; // the same
    /* 0x798 */ float Unknown798; // the landing and wipeout sounds take their volume from it
    /* 0x79C */ cAIUnknown79C Unknown79C;
    /* 0x46C0 */ cAIUnknown46C0 Unknown46C0;
    /* 0x4838 */ cAIUnknown4838 Unknown4838;
    /* 0x4A60 */ t4Matrix Unknown4A60;
    /* 0x4AA0 */ t4Matrix Unknown4AA0;
    /* 0x4AE0 */ t4Matrix Unknown4AE0[50];
    /* 0x5760 */ tAIUnknown5760 Unknown5760;
    /* 0x57A0 */ cEventPath* Unknown57A0;
    /* 0x57A4 */ cAIPath* Unknown57A4;
    /* 0x57A8 */ char Unknown57A8[8];
    /* 0x57B0 */ cAirPredictor Unknown57B0;
    /* 0x5820 */ cAIUnknown5820 Unknown5820;
    /* 0x5AE0 */ cBoarderHandler* Unknown5AE0;
    /* 0x5AE4 */ int Unknown5AE4;
    /* 0x5AE8 */ int Unknown5AE8;
    /* 0x5AEC */ int Unknown5AEC;
    /* 0x5AF0 */ int Unknown5AF0;
    /* 0x5AF4 */ char Unknown5AF4[0xC];
};

#endif /* AI_BOARDER_H */
