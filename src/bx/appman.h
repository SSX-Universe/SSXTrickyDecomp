#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "_Unknown/tu_00256188.h"
#include "common.h"
#include "input/padcache.h"
#include "bx/asyncbigfile.h"

class cPS2GraphicsMan;
class cTransitionMan;
class cGame;
class cFE3D;
class cFont;
class cPictureMan;

// One model in the application's list. Size 0x84.
// Descriptive name: An entry of the list of the courses' model names.
struct tModelNameEntry {
    /* 0x00 */ char Path[0x40]; // "data/models/%s.big"
    /* 0x40 */ char Name[0x40];
    /* 0x80 */ int Unknown80;
};

// What the application keeps at 0x64: the list of the models' names. Size 0x634.
// Descriptive name: The list of the courses' model names.
class cModelNameList {
public:
    cModelNameList();
    ~cModelNameList();
    // Descriptive name: empties the list.
    void clear();
    // Descriptive name: the number of the entry with this name, or how many entries there are.
    int findName(const char* name);
    // Descriptive name: fills the list with the models of the character table.
    int fill();
    // Descriptive name: the file of an entry.
    char* getPath(int index);
    // Descriptive name: the number of the entry with this id, or -1.
    int findId(int value);
    // Descriptive name: the id of an entry, at most 13.
    int getId(int index);

    /* 0x000 */ int Unknown000; // how many entries are filled in
    /* 0x004 */ tModelNameEntry Unknown004[12];
};
// Descriptive name: the name of a model in the list.
const char* getModelEntryName(cModelNameList* list, int index);

// The base of the execution managers (the object that runs the game's timer and load threads). Its vtable
// pointer is at 0 and it has no data. Slots 1-4 are pure virtual.
class cExecutionMan {
public:
    virtual ~cExecutionMan() {}
    virtual void init() = 0;
    virtual void purge() = 0;
    virtual void wait() = 0; // SSX 3 name for slot 3 (cAppMan::mainLoop waits on it)
    virtual void wakeup() = 0;
};

// Base of the game's modules (7 slots; slot 4 has a body, the rest are pure virtual in retail's vtable). Only the
// vtable pointer is known; the module classes put their members from 0x4.
class cGameModule {
public:
    virtual ~cGameModule() {}
    virtual void Init() = 0;
    virtual int unknownSlot2() = 0;
    virtual int unknownSlot3() = 0;
    virtual void gainFocus() {}
    virtual void unknownSlot5() = 0;
    virtual int unknownSlot6() = 0; // renders; whether it did
};

// The base of the modules that run while something loads (RTTI cLoadModule, vtable 0x386F40, size 4).
// cVideoLoadModule derives from it too. Slots 1-3, 5 and 6 are pure virtual.
class cLoadModule {
public:
    virtual ~cLoadModule() {}
    virtual void unknownSlot1() = 0;
    virtual int unknownSlot2() = 0;
    virtual int unknownSlot3() = 0;
    // Descriptive name: what the loading screen does as it is first shown: clears the screen and starts its flakes.
    virtual void onShow() {}
    virtual void unknownSlot5() = 0;
    virtual void unknownSlot6() = 0;

    // vtable pointer at 0x0
};

// Runs the game's modules (SSX 3 name). Tricky's has its vtable pointer at 0x2C, after its members. Only what
// decompiled code uses is declared.
class cAppMan {
public:
    cAppMan(cExecutionMan* executionMan);
    void OnVBlankEnd();
    virtual ~cAppMan() {}
    virtual void Init(int argc, char** argv) = 0;
    virtual void Purge() = 0;
    virtual cGameModule* CreateModule() = 0;
    int Run(int argc, char** argv);
    inline void runOneModule(); // descriptive name (see appman.cpp)
    void RunModule();
    static cAppMan* getAppMan();
    // SSX 3 declares it cAppMan*; the game's code reads cApplication's members through it.
    static class cApplication* TheAppMan;
    // Descriptive name: takes a loading screen and prepares it.
    void startLoadModule(cLoadModule* module);
    // Descriptive name: starts to show the loading screen.
    void showLoadModule();
    // Descriptive name: waits for the loading screen to end and deletes it.
    void endLoadModule();
    // Descriptive name: updates the loading screen for each input there is, and draws it.
    void updateLoadModule();

    /* 0x00 */ cGameModule* ActiveModule; // SSX 3 name: the module that is running
    /* 0x04 */ cLoadModule* Module; // the loading screen
    // Descriptive name: How far the loading has got, counted from 0 to 10 for the loading screen.
    /* 0x08 */ int LoadStep; // the loading screens test it against 8 and 9
    /* 0x0C */ volatile int LoadState; // SSX 3 name: set by the load thread (kLoadFinished = 2, kLoadEnd = 3)
    /* 0x10 */ int TimerTick;
    /* 0x14 */ int MaxUpdateSteps;
    /* 0x18 */ float GameRate;
    /* 0x1C */ float FracTick;
    // Descriptive name: Set to leave the loop that runs the modules.
    /* 0x20 */ bool Quit; // set to leave Run
    /* 0x24 */ cPadCache* Pads;
    /* 0x28 */ cExecutionMan* ExecutionMan;
    // vtable pointer at 0x2C
};

// The particle textures (the application keeps it at 0x30, allocated as "EffectsLoader"). Size 0x98.
class cEffectsLoader {
public:
    cEffectsLoader();
    ~cEffectsLoader() {}

    /* 0x00 */ int Textures[38];
};

// Descriptive name: the game's language. The names and values are the ones of the debug menu's language list (_Unknown/
// tu_00186BB0); 0 loads data/lang/american.loc and 1 british.loc (cApplication::AlsoInitLocale_).
enum tLanguage {
    kLanguageAmerican = 0,
    kLanguageBritish = 1,
    kLanguageGerman = 2,
    kLanguageFrench = 3,
    kLanguageJapanese = 4
};

// The application (the object cAppMan::TheAppMan points to): cAppMan plus the game's systems. Size 0x7CC; only the
// members used by decompiled code are declared. Its data members start after cAppMan's vtable pointer.
class cApplication : public cAppMan {
public:
    cApplication(cExecutionMan* executionMan);
    virtual void Init(int argc, char** argv);
    virtual void Purge();
    virtual cGameModule* CreateModule();
    void func_0017BDF0(); // empty; Init calls it with this still in a0
    void InitOnce();
    void AlsoInitLocale_(int language);
    void func_0017B848(int index);
    // Descriptive name: loads the particle textures and gives three of them to the texture manager.
    void loadEffects();
    // Descriptive name: deletes the particle textures.
    void freeEffects();
    // Descriptive name: frees the text table.
    void freeTextTable();
    float func_0017B970();
    // Descriptive name: sets the brightness and marks the options as changed.
    void setBrightness(float value);
    void InitLocale();

    // Inline: retail writes them out of line only in _Unknown/tu_0017B748, after its static initialiser and in the reverse order.
    // Descriptive name: the name of a model by its index.
    const char* getModelName(int index) { return getModelEntryName(&Unknown64, index); }
    int func_0017C3A0() { return Unknown64.Unknown000; }
    int func_0017C380(int value) { return Unknown64.findId(value); }
    int func_0017C360(int index) { return Unknown64.getId(index); }
    // Descriptive name: sets the front end.
    void setFE3D(cFE3D* value) { FE3D = value; }
    // Descriptive name: sets the race game.
    void setGame(cGame* value) { Game = value; }
    // Descriptive name: the race game, 0 if it isn't running.
    cGame* getGame() { return Game; }
    // Descriptive name: the front end, 0 if it isn't running.
    cFE3D* getFE3D() { return FE3D; }
    // Descriptive name: the graphics manager.
    cPS2GraphicsMan* getGraphicsMan() { return GraphicsMan; }
    // Descriptive name: the pictures that drawing code takes by index.
    void* getPictures() { return Pictures; }
    cTransitionMan* func_0017C328() { return Unknown72C; }
    // Descriptive name: whether the race game is running.
    bool hasGame() { return Game != 0; }
    // Descriptive name: whether the front end is running.
    bool hasFE3D() { return FE3D != 0; }
    // Descriptive name: the text table.
    void* getTextTable() { return TextTable; }
    int func_0017C2F8() { return Language; }
    cFont* func_0017C2F0() { return TitleFont; }
    cFont* func_0017C2E8() { return MenuFont; }
    void func_0017C2E0() { Unknown698.close(); }
    bool func_0017C2D8() { return Unknown7C0; }
    void func_0017C2C8() { Unknown7C0 = !Unknown7C0; }
    bool func_0017C2C0() { return Unknown7C4; }
    void func_0017C2B0() { Unknown7C4 = !Unknown7C4; }
    int func_0017C2A8() { return Unknown738; }
    char* func_0017C2A0() { return BuildDate; }

    /* 0x030 */ cEffectsLoader* EffectsLoader;
    // Descriptive name: The handle of the open archive of the animations, data/char/anm.big.
    /* 0x034 */ int AnimBigFile; // the open archives: data/char/anm.big
    // Descriptive name: The handle of the open archive of the characters' models, data/char/mdlps2.big.
    /* 0x038 */ int CharModelBigFile; // data/char/mdlps2.big
    // Descriptive name: The handle of the open archive of the boards' models, data/char/brdps2.big.
    /* 0x03C */ int BoardModelBigFile; // data/char/brdps2.big
    // Descriptive name: The handle of the open archive of the characters' textures, data/char/texps2.big.
    /* 0x040 */ int CharTextureBigFile; // data/char/texps2.big
    /* 0x044 */ int mAudioBigFile; // data/audio/audio.big
    /* 0x048 */ int mMusicBigFile; // data/audio/music.big
    /* 0x04C */ int mSpeechBigFile; // data/audio/speech.big
    // Descriptive name: The table of the game's texts in the chosen language, read from the locale file.
    /* 0x050 */ void* TextTable; // a buffer the locale file is read into (the text table, a cUnknownTextTable)
    // 0x054: its size, below
    /* 0x054 */ int Unknown54;
    // Descriptive name: The language the game runs in.
    /* 0x058 */ tLanguage Language; // the language
    // Descriptive name: The font of the titles, data/fonts/title.sfn.
    /* 0x05C */ cFont* TitleFont; // the title font
    // Descriptive name: The font of the menus.
    /* 0x060 */ cFont* MenuFont; // the menu font
    /* 0x064 */ cModelNameList Unknown64;
    /* 0x698 */ cUnknown23BB70 Unknown698;
    // Descriptive name: The graphics manager.
    /* 0x724 */ cPS2GraphicsMan* GraphicsMan;
    // Descriptive name: The pictures of the menus and the race display.
    /* 0x728 */ cPictureMan* Pictures;
    /* 0x72C */ cTransitionMan* Unknown72C;
    /* 0x730 */ cGame* Game; // the running game
    // Descriptive name: The front end's module while it runs, 0 otherwise.
    /* 0x734 */ cFE3D* FE3D; // the front end's 3D module
    /* 0x738 */ int Unknown738;
    // Descriptive name: Which module CreateModule makes next.
    /* 0x73C */ int NextModule; // which module CreateModule makes next
    // Descriptive name: The text with the build's date and time.
    /* 0x740 */ char BuildDate[0x80]; // the build's date and time
    /* 0x7C0 */ bool Unknown7C0;
    /* 0x7C4 */ bool Unknown7C4;
    /* 0x7C8 */ int Unknown7C8;
};

// The application object: the one running (cAppMan's constructor stores its this).

// As in SSX 3 (bx/appman.h), where it returns TheAppMan. cAppMan's constructor stores this in cAppMan::TheAppMan the same way.
inline cAppMan* cAppMan::getAppMan() { return cAppMan::TheAppMan; }

// Record `index` (0x1C bytes each, from base + 8) of the application's member at 0x728 (unnamed); a
// negative index gives a fixed default record.
// Descriptive name: Returns the picture with this index.
void* getPicture(void* base, int index);

#endif /* BX_APPMAN_H */
