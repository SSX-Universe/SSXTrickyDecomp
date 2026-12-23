#ifndef FE_FE3DSTATES_CHARACTER_H
#define FE_FE3DSTATES_CHARACTER_H

#pragma interface

#include "ai/trickname.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstate.h"
#include "fe/fe3danim.h"
#include "fe/fe3dcharacter.h"
#include "_Unknown/tu_002B51D8.h"
#include "bx/asyncbigfile.h"
#include "main/gamedata.h"
#include "fe/fe3dwidgets.h"

// The front-end menu screens of the unit `fe/fe3dstates_character` (RTTI names; each derives from cFE3DState and
// overrides some of its 27 slots, which keep the base's names). SSX 3 has no 3D front end, so the member names
// are placeholders.

// Sets the string of a text widget (the empty string is a single zero word in .rodata).
void func_002B0F68(cFE3DWidget* widget, int id);
void func_002B0FB8(cFE3DWidget* text, const char* string);
void func_00262300(tFE3DUnknown70* manager);
void func_00262228(tFE3DUnknown70* manager);
void func_00262260(tFE3DUnknown70* manager);
int func_0026CE08(const tFE3DUnknown74* record);
void func_00261EE0(tFE3DUnknown70* manager, int value);
void func_00261B38(void* scene, int a, int b, int c);
void func_00261F20(tFE3DUnknown70* manager);
void func_00261F60(tFE3DUnknown70* manager);
void func_00261FA0(tFE3DUnknown70* manager);
void func_00261FE0(tFE3DUnknown70* manager);
void func_00262020(tFE3DUnknown70* manager);
extern const char D_003AF5C8[];
extern int D_003352C0[12]; // the characters in the order of the front end
void func_001545B8();
void func_002621A0(tFE3DUnknown70* manager);
void func_001A6BA0(int time, unsigned short* out); // writes a time as text
void func_0019E840(int index, tVec4F* colour);
void func_00154580();

// An outfit as the custom body screen lists it, seven for each character.
struct tFE3DOutfit {
    /* 0x0 */ const char* Name;
    /* 0x4 */ int Unknown4;
};
extern tFE3DOutfit D_00332C88[][7];
// Descriptive name: one of a character's outfits. The same shape as riderBoard() in main/gamedata.h: retail adds both
// offsets to each other after the table's address went to the second one, which our compiler only gives through an inline.
inline const tFE3DOutfit& characterOutfit(int character, int outfit)
{
    return D_00332C88[character][outfit];
}
extern const float D_003AE520; // the scale of a menu entry's text
extern const float D_003AE538;
extern const float D_003AE540;
extern int D_00348020; // the frames of the trick book's tweens
extern float D_00348024;

// Descriptive name: the keys of the trick book's two menus. Retail reads the menu once for the three stores; this order
// of the calls gives retail's order of the stores (2, 6, 4).
inline void setTrickBookKeys(cFE3DMenu* menu)
{
    menu->func_0026F9B0(6, 4);
    menu->func_0026F9B0(4, 4);
    menu->func_0026F9B0(2, 4);
}

class cFE3DWTextEntry;

class cFE3DStateCharacterSelect : public cFE3DState {
public:
    cFE3DStateCharacterSelect();
    virtual ~cFE3DStateCharacterSelect();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274F18();
    virtual void func_00275148();
    virtual void func_00276428();
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);

    void func_00278840(cListNode* cursor);
    void func_00276D78();

    /* 0x54 */ char Unknown54[0x30]; // unknown
    /* 0x84 */ const tAIUnknown331EA8* Unknown84[12]; // the rider's table entry for each character
    /* 0xB4 */ int UnknownB4[4];     // set by the constructor
    /* 0xC4 */ int UnknownC4; // counts down each frame; at 0 the two sets of widgets below swap
    /* 0xC8 */ cFE3DProgressBar* UnknownC8[4]; // one bar for each stat
    /* 0xD8 */ cFE3DWSingleLineText* UnknownD8[4]; // the stats as text
    /* 0xE8 */ cFE3DWTextEntry* UnknownE8;
    /* 0xEC */ cFE3DWSingleLineText* UnknownEC;
    /* 0xF0 */ cFE3DIcon* UnknownF0[10];
    /* 0x118 */ cFE3DIcon* Unknown118;
    /* 0x11C */ cFE3DWSingleLineText* Unknown11C;
    /* 0x120 */ cFE3DWGroup* Unknown120;
    /* 0x124 */ cFE3DWSingleLineText* Unknown124[12]; // one per character
};

class cFE3DStateCharacterModify : public cFE3DState {
public:
    cFE3DStateCharacterModify() {}
    virtual ~cFE3DStateCharacterModify();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00276418();
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);
};

class cFE3DStateCharacterAccept : public cFE3DState {
public:
    cFE3DStateCharacterAccept() {}
    virtual ~cFE3DStateCharacterAccept();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);

    void func_0027A240(cFE3DWidget* widget);
};

// Size 0x110 or more.
class cFE3DStateTrickBook : public cFE3DState {
public:
    cFE3DStateTrickBook()
        : Unknown54(0), Unknown58(0), Unknown5C(0), Unknown60(-1), Unknown64(-1)
    {
        UnknownF4 = 0;
        UnknownF8 = 0;
        UnknownFC = 0;
        Unknown100 = 0;
        Unknown104 = 0;
        Unknown108 = 0;
        Unknown10C = 0;
    }
    virtual ~cFE3DStateTrickBook();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00275148();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002763A8(cFE3DWidget* widget);
    virtual void func_002759A0(cFE3DWidget* widget);

    int func_0028E358();
    void func_0027A288(int index);
    void func_0027A4A8(int count);

    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ cUnknown23BB70 Unknown68;
    /* 0xF4 */ int UnknownF4;
    /* 0xF8 */ cFE3DWGroup* UnknownF8; // the list of tricks and its panel
    /* 0xFC */ cFE3DIcon* UnknownFC;
    /* 0x100 */ cFE3DWidget* Unknown100; // takes the colour of the page
    /* 0x104 */ cFE3DMenu* Unknown104;
    /* 0x108 */ cFE3DWSingleLineText* Unknown108;
    /* 0x10C */ cFE3DWidget* Unknown10C;
    /* 0x110 */ cFE3DIcon* Unknown110;
};

class cFE3DStateHintBook : public cFE3DState {
public:
    cFE3DStateHintBook() {}
    virtual ~cFE3DStateHintBook();
    virtual void func_00276460();
    virtual void func_002759A0(cFE3DWidget* widget);
};

// Size 0x4F0 or more.
class cFE3DStateRiderProfile : public cFE3DState {
public:
    cFE3DStateRiderProfile()
    {
        Unknown54 = 0;
        Unknown4EC = 0;
    }
    virtual ~cFE3DStateRiderProfile();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00275148();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);

    void func_0027E918();
    void func_0027F600();
    void func_00282D30();
    void func_00284C70();
    void func_00284F60();
    void func_00285230();

    /* 0x54 */ int Unknown54;
    /* 0x58 */ unsigned short Unknown58[13][30]; // texts of the best times, by track
    /* 0x364 */ char Unknown364[13][30]; // texts of the best scores, by track
    /* 0x4EC */ cFE3DIcon* Unknown4EC;
    /* 0x4F0 */ cFE3DWGroup* Unknown4F0[5]; // one for each page
    /* 0x504 */ cFE3DWList* Unknown504;
    /* 0x508 */ cFE3DWidget* Unknown508; // marks the row of the menu
};

// Size 0x90 or more.
class cFE3DStateCustomBoard : public cFE3DState {
public:
    cFE3DStateCustomBoard();
    virtual ~cFE3DStateCustomBoard();
    virtual void func_00276460();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00276428();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);

    void func_0028D668(cFE3DWidget* widget);

    /* 0x54 */ char Unknown54;
    /* 0x58 */ int Unknown58[4]; // the string id of each stat's name
    /* 0x68 */ cFE3DProgressBar* Unknown68[4]; // one bar for each stat
    /* 0x78 */ cFE3DWSingleLineText* Unknown78[4]; // the stats as text
    /* 0x88 */ cFE3DWSingleLineText* Unknown88;
    /* 0x8C */ cFE3DWGroup* Unknown8C;
};

class cFE3DStateCustomBody : public cFE3DState {
public:
    cFE3DStateCustomBody() { Unknown54 = 0; }
    virtual ~cFE3DStateCustomBody();
    virtual void func_00276460();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00276428();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);

    void func_0028DE90(cFE3DWidget* widget);

    /* 0x54 */ char Unknown54;
};

// Unnamed functions of other units the screens call (the parameter types are guesses that fit the calls: the
// first is the scene's object or the game data record).
void func_002622C8(void* object);
int func_001F9D28(void* application);

// The text of func_00285230's lines, one row each.
extern unsigned short D_003D3098[20][20];
extern char D_003D33B8[0x100];

#endif /* FE_FE3DSTATES_CHARACTER_H */
