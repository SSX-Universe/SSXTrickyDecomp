#ifndef FE_FE3DSTATES_TITLE_H
#define FE_FE3DSTATES_TITLE_H

#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "main/gamedata.h"

// Inline functions have out-of-line copies in fe/fe3dstates_title (#pragma implementation in the .cpp).
#pragma interface

// The front end's first menu screens. Their bases and 27-slot vtables come from the RTTI; every virtual that a
// screen overrides takes the base slot's name (cFE3DState's), since none of the screens' own functions is named.
// The Unknown members are laid out from the constructors and the code in tu_002933D0.

// The menu widget a screen keeps at 0x3C (cFE3DState::Unknown3C); its class is unknown. It holds a pointer to the
// selection at 0x140.
class cFE3DStateUnknown3C : public cFE3DWGroup {
public:
    /* 0x140 */ cListNode* Unknown140; // the selected entry
};

inline cFE3DStateUnknown3C* getUnknown3C(cFE3DState* state)
{
    return static_cast<cFE3DStateUnknown3C*>(state->Unknown3C);
}

// Functions of other units that the screens call.
void func_00269BE8(cFE3DThing* thing, int index, float value);
void func_00262920(tFE3DUnknown70* manager);
void func_002628E0(tFE3DUnknown70* manager);
void func_002623F0(tFE3DUnknown70* manager);
void func_00262438(tFE3DUnknown70* manager);
void func_002623D8(tFE3DUnknown70* manager);
void func_00262508(tFE3DUnknown70* manager);
void func_00262388(tFE3DUnknown70* manager);
void func_002624B8(tFE3DUnknown70* manager);
void func_002620E0(tFE3DUnknown70* manager);
void func_00262060(tFE3DUnknown70* manager);
void func_002620A0(tFE3DUnknown70* manager);
void func_00262120(tFE3DUnknown70* manager);
void func_00262160(tFE3DUnknown70* manager);
void func_002627F0(tFE3DUnknown70* manager);
void func_00262840(tFE3DUnknown70* manager);
void func_00262890(tFE3DUnknown70* manager);
void func_001F9CA0(void* application, int a, int b);
void func_00262338(tFE3DUnknown70* manager);
extern int D_0032DE88; // the current track number
extern char D_003A8AF0[];
extern int D_0032DEA4;
extern int D_0032DE8C; // the current mode number (0-9)
int func_001F9D28(void* application);
void func_002B0F68(cFE3DWidget* widget, int id);
class tAIUnknownTable;
int func_0016B860(tAIUnknownTable* table, int track);
int func_0016B8E0(tAIUnknownTable* table, int track);
int func_00164968(tAIUnknownTable* table, int id, const char* name);
void func_001FF648(cAIUnknown72C* sound, const t3Vector& position, int a, float b, float c, float d);
int func_002FD260(const char* text); // strlen
int bxStringHash(char* name);
// The rest of the screen set-up is cFE3DState's (still asm in fe/fe3dstate).
void func_00274108(cFE3DState* state, int a);
void func_00274208(cFE3DState* state, float y, int titleId, int flags);
void func_00274278(cFE3DState* state, float y, int titleId, int flags);
void func_002742E8(cFE3DState* state);
void func_002719C0(cFE3DState* state, int a, int b);
void func_002718F0(cFE3DState* state, int id);
void func_002763F0(cFE3DState* state, cFE3DWidget* widget);
// The text table the application keeps at 0x50.
class cUnknownTextTable;
inline cUnknownTextTable* getTextTable()
{
    return static_cast<cUnknownTextTable*>(D_00337C58->Unknown50);
}
inline tAIUnknownRoster* getRoster(tAIUnknownTable* table)
{
    return &table->Roster;
}
// The scene's marker for a track of the venue screen.
inline cFE3DThing* getVenueMarker(cFE3D* scene, int index)
{
    return scene->UnknownFC[index];
}
// Sets one entry of a menu's key table.
inline void setMenuKey(cFE3DMenu* menu, int index, char value)
{
    menu->Unknown110[index] = value;
}
inline void setPosition(cFE3DThing* thing, float x, float y)
{
    thing->func_002ACB20(t4Vector(x, y, 0.0f, 1.0f));
}
// cFE3DState's inline setters of the three player members.
inline void set2C(cFE3DState* state, char value)
{
    state->Unknown2C = value;
}
inline void set2D(cFE3DState* state, char value)
{
    state->Unknown2D = value;
}
inline void set2E(cFE3DState* state, char value)
{
    state->Unknown2E = value;
}
extern const float D_003AE520; // the scale of the menu text

// The texts of the DVD content screen's entries (12 bytes each).
struct tFE3DStateDVDText {
    /* 0x0 */ const char* Unknown0;
    /* 0x4 */ const char* Unknown4;
    /* 0x8 */ const char* Unknown8;
};
extern tFE3DStateDVDText D_003480C8[];

// The title screen. Its allocator (slot 10) builds the mode select or the DVD content screen.
class cFE3DStateTitle : public cFE3DState {
public:
    ~cFE3DStateTitle() {}
    cFE3DState* func_002764A0();
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    void func_00274EC0(cFE3DState* other);
    void func_00274F18();
    void func_00276420();
    void func_00276418();
    void func_002759A0(cFE3DWidget* widget);
    int func_00276430() { return 0; }

    /* 0x54 */ cFE3DWSingleLineText* Unknown54;
    /* 0x58 */ cFE3DWSingleLineText* Unknown58;
};

class cFE3DStateModeSelect : public cFE3DState {
public:
    cFE3DStateModeSelect() {}
    ~cFE3DStateModeSelect() {}
    cFE3DState* func_002764A0();
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002759A0(cFE3DWidget* widget);
    void func_0029A7A8(cListNode* widget);
    void func_00276428();
    void func_00276420();
    void func_00276418();
    int func_00276430() { return 1; }
};

class cFE3DStateNumPlayers : public cFE3DState {
public:
    cFE3DStateNumPlayers() {}
    ~cFE3DStateNumPlayers() {}
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    cFE3DState* func_002764A0();
    void func_00276420();
    void func_00276418();
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002759A0(cFE3DWidget* widget);
    void func_0029AD28(cListNode* widget);
    int func_00276430() { return 3; }
};

class cFE3DStateUserName : public cFE3DState {
public:
    cFE3DStateUserName()
    {
        Unknown68 = 1;
        Unknown6C = 0;
        Unknown70 = 0;
    }
    ~cFE3DStateUserName() {}
    cFE3DState* func_002764A0();
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    void func_00275888(cFE3DWidget* widget);
    void func_002759A0(cFE3DWidget* widget);
    void func_0029D7A8(int value);
    int func_00276430() { return 0xA; }

    /* 0x54 */ char Unknown54[0x14]; // the name being typed
    /* 0x68 */ int Unknown68; // the next key replaces the name
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ cFE3DWNameEntry* Unknown70;
    /* 0x74 */ cFE3DWidget* Unknown74; // the widget that shows the name
};

class cFE3DStateVenueSel : public cFE3DState {
public:
    cFE3DStateVenueSel() {}
    ~cFE3DStateVenueSel() {}
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    void func_00274EC0(cFE3DState* other);
    cFE3DState* func_002764A0();
    void func_00274F18();
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_00276428();
    void func_0029BAA0();
    void func_002759A0(cFE3DWidget* widget);
    void func_0029C010(cFE3DWidget* widget);
    int func_00276430() { return 8; }

    /* 0x54 */ cFE3DWidget* Unknown54[10]; // the menu's entries, one per track
};

class cFE3DStateEventSel : public cFE3DState {
public:
    cFE3DStateEventSel() {}
    ~cFE3DStateEventSel() {}
    cFE3DState* func_002764A0();
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002759A0(cFE3DWidget* widget);
    void func_0029B5D0(cListNode* widget);
    void func_00276428();
    void func_00276418();
    int func_00276430() { return 2; }
};

class cFE3DStateDifficultSel : public cFE3DState {
public:
    cFE3DStateDifficultSel() {}
    ~cFE3DStateDifficultSel() {}
    void func_00276460();
    void func_00274DF0(cFE3DState* other);
    cFE3DState* func_002764A0();
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_0029B9F8(cListNode* widget);
    int func_00276430() { return 9; }
};

class cFE3DStateDVDContent : public cFE3DState {
public:
    cFE3DStateDVDContent()
    {
        Unknown54 = 0;
        Unknown58 = 0;
        Unknown60 = 0;
        Unknown64 = 0;
        Unknown68 = 0;
        Unknown6C = 0;
        Unknown70 = 0;
        Unknown74 = 0;
        Unknown78 = 0;
        Unknown90 = 0;
        Unknown94 = 0;
        Unknown98 = 0;
        Unknown9C = 0;
    }
    ~cFE3DStateDVDContent() {}
    cFE3DState* func_002764A0();
    void func_00276460();
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002759A0(cFE3DWidget* widget);
    void func_00275888(cFE3DWidget* widget);
    void func_00275148();
    void func_00274DF0(cFE3DState* other);
    void func_00274EC0(cFE3DState* other);
    int func_00276430() { return 0xB; }
    void func_002763A0() {}
    void func_002763A8() {}
    void func_00296870(int id);
    void func_00299338(cFE3DWidget* widget);
    void func_002994C8(int id);
    void func_002995A8(const char* text);
    void func_00299688();

    /* 0x54 */ int Unknown54;
    /* 0x58 */ cFE3DWEntry* Unknown58;
    /* 0x5C */ cFE3DWEntry* Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ cFE3DWidget* Unknown64;
    /* 0x68 */ cFE3DMenu* Unknown68;
    /* 0x6C */ cFE3DMenu* Unknown6C;
    /* 0x70 */ cFE3DMenu* Unknown70;
    /* 0x74 */ cFE3DMenu* Unknown74;
    /* 0x78 */ cFE3DWidget* Unknown78;
    /* 0x7C */ cFE3DWidget* Unknown7C;
    /* 0x80 */ char Unknown80[0x10];
    /* 0x90 */ int Unknown90;
    /* 0x94 */ cFE3DWidget* Unknown94;
    /* 0x98 */ int Unknown98;
    /* 0x9C */ cFE3DWidget* Unknown9C;
    /* 0xA0 */ cFE3DWEntry* UnknownA0;
    /* 0xA4 */ cFE3DWEntry* UnknownA4;
    /* 0xA8 */ int UnknownA8;
    /* 0xAC */ char UnknownAC[8];
    /* 0xB4 */ int UnknownB4;
};

#endif /* FE_FE3DSTATES_TITLE_H */
