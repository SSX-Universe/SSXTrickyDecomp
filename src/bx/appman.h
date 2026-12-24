#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "render/vu0patch.h"
#include "common.h"
#include "input/padcache.h"
#include "bx/asyncbigfile.h"
#include "util/modelnamelist.h"

class cGraphicsMan;
class cTransitionMan;
class cGame;
class cFE3D;
class cFont;
class cPictureMan;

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
    virtual int loseFocus() = 0; // asked to end; whether it has
    virtual int isRunning() = 0; // descriptive name
    virtual void gainFocus() {}
    virtual void update() = 0;
    virtual int render() = 0; // renders; whether it did
};

// The base of the modules that run while something loads (RTTI cLoadModule, vtable 0x386F40, size 4).
// cVideoLoadModule derives from it too. Slots 1-3, 5 and 6 are pure virtual.
class cLoadModule {
public:
    virtual ~cLoadModule() {}
    // Named after the slots of SSX 3's cAppModule; continueLoad and onShow are descriptive.
    virtual void load() = 0;         // starts to load what the screen itself needs
    virtual int continueLoad() = 0;  // the next step of that; whether it is done
    virtual int loseFocus() = 0;     // starts to hide the screen; whether that is done
    virtual void onShow() {}         // called as the screen is first shown
    virtual void update() = 0;
    virtual void render() = 0;

    // vtable pointer at 0x0
};

// Descriptive names: the module CreateModule makes next. AfterGame goes back to the front end, plays a video or starts
// a race.
enum tNextModule { kModule_StartScreen = 0, kModule_FrontEnd = 1, kModule_AfterGame = 2, kModule_Game = 3 };

// Runs the game's modules (SSX 3 name). Tricky's has its vtable pointer at 0x2C, after its members. Only what
// decompiled code uses is declared.
class cAppMan {
public:
    // How the loading screen is run (SSX 3's names).
    enum eLoadState {
        kLoadIdle = 0,
        kLoadActive = 1,
        kLoadFinished = 2,
        kLoadEnd = 3
    };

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
    /* 0x0C */ volatile int LoadState; // SSX 3 name: kLoadIdle and on, also set by the load thread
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
// util/debugmenu); 0 loads data/lang/american.loc and 1 british.loc (cApplication::AlsoInitLocale_).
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
    // Descriptive name: opens the archive of a course, if the disc has it.
    void openCourseArchive(int index);
    // Descriptive name: loads the particle textures and gives three of them to the texture manager.
    void loadEffects();
    // Descriptive name: deletes the particle textures.
    void freeEffects();
    // Descriptive name: frees the text table.
    void freeTextTable();
    // Descriptive name: the brightness of the screen, from 0 to 1.
    float getBrightness();
    // Descriptive name: sets the brightness and marks the options as changed.
    void setBrightness(float value);
    void InitLocale();

    // Inline: retail writes them out of line only in main/application, after its static initialiser and in the reverse
    // order.
    // Descriptive name: the name of a model by its index.
    const char* getModelName(int index) { return getModelEntryName(&ModelNames, index); }
    // Descriptive name: how many models the list has.
    int getNumModels() { return ModelNames.NumEntries; }
    // Descriptive name: the index of the model with an id.
    int findModel(int value) { return ModelNames.findId(value); }
    // Descriptive name: the id of a model by its index.
    int getModelId(int index) { return ModelNames.getId(index); }
    // Descriptive name: sets the front end.
    void setFE3D(cFE3D* value) { FE3D = value; }
    // Descriptive name: sets the race game.
    void setGame(cGame* value) { Game = value; }
    // Descriptive name: the race game, 0 if it isn't running.
    cGame* getGame() { return Game; }
    // Descriptive name: the front end, 0 if it isn't running.
    cFE3D* getFE3D() { return FE3D; }
    // Descriptive name: the graphics manager.
    cGraphicsMan* getGraphicsMan() { return GraphicsMan; }
    // Descriptive name: the pictures that drawing code takes by index.
    void* getPictures() { return Pictures; }
    cTransitionMan* getTransitionMan() { return TransitionMan; }
    // Descriptive name: whether the race game is running.
    bool hasGame() { return Game != 0; }
    // Descriptive name: whether the front end is running.
    bool hasFE3D() { return FE3D != 0; }
    // Descriptive name: the text table.
    void* getTextTable() { return TextTable; }
    int getLanguage() { return Language; }
    cFont* getTitleFont() { return TitleFont; }
    cFont* getMenuFont() { return MenuFont; }
    // Descriptive name: closes the course's archive.
    void closeCourseArchive() { CourseArchive.close(); }
    bool func_0017C2D8() { return Unknown7C0; }
    void func_0017C2C8() { Unknown7C0 = !Unknown7C0; }
    bool func_0017C2C0() { return Unknown7C4; }
    void func_0017C2B0() { Unknown7C4 = !Unknown7C4; }
    int func_0017C2A8() { return Unknown738; }
    char* getBuildDate() { return BuildDate; }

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
    /* 0x054 */ int TextTableSize; // the size of the buffer, which only grows
    // Descriptive name: The language the game runs in.
    /* 0x058 */ tLanguage Language; // the language
    // Descriptive name: The font of the titles, data/fonts/title.sfn.
    /* 0x05C */ cFont* TitleFont; // the title font
    // Descriptive name: The font of the menus.
    /* 0x060 */ cFont* MenuFont; // the menu font
    /* 0x064 */ cModelNameList ModelNames; // descriptive name
    /* 0x698 */ cUnknown23BB70 CourseArchive; // open while the course loads
    // Descriptive name: The graphics manager.
    /* 0x724 */ cGraphicsMan* GraphicsMan;
    // Descriptive name: The pictures of the menus and the race display.
    /* 0x728 */ cPictureMan* Pictures;
    /* 0x72C */ cTransitionMan* TransitionMan;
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

// As in SSX 3 (bx/appman.h), where it returns TheAppMan. cAppMan's constructor stores this in cAppMan::TheAppMan the
// same way.
inline cAppMan* cAppMan::getAppMan() { return cAppMan::TheAppMan; }

// Record `index` (0x1C bytes each, from base + 8) of the application's member at 0x728 (unnamed); a
// negative index gives a fixed default record.
// Descriptive name: Returns the picture with this index.
void* getPicture(void* base, int index);

#endif /* BX_APPMAN_H */
