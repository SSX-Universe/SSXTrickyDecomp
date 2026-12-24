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

// The base of the execution managers, which run the game's timer thread and let the main thread sleep.
class cExecutionMan {
public:
    virtual ~cExecutionMan() {}
    virtual void init() = 0;
    virtual void purge() = 0;
    virtual void wait() = 0; // SSX 3 name for slot 3 (cAppMan::mainLoop waits on it)
    virtual void wakeup() = 0;
};

// The base of the game's modules (SSX 3's cAppModule).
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

// The base of the loading screens, which run while a module is made (RTTI name).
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
};

// Descriptive names: the module CreateModule makes next. AfterGame goes back to the front end, plays a video or starts
// a race.
enum tNextModule { kModule_StartScreen = 0, kModule_FrontEnd = 1, kModule_AfterGame = 2, kModule_Game = 3 };

// Runs the game's modules (SSX 3 name).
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
    // The application.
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
    /* 0x08 */ int LoadStep; // how far the loading has got, from 0 to 10, for the loading screen (descriptive name)
    /* 0x0C */ volatile int LoadState; // SSX 3 name: kLoadIdle and on, also set by the load thread
    /* 0x10 */ int TimerTick;
    /* 0x14 */ int MaxUpdateSteps;
    /* 0x18 */ float GameRate;
    /* 0x1C */ float FracTick;
    /* 0x20 */ bool Quit; // set to leave Run (descriptive name)
    /* 0x24 */ cPadCache* Pads;
    /* 0x28 */ cExecutionMan* ExecutionMan;
};

// cEffectsLoader::Textures, after their names in data/textures/particle.ssh.
enum tEffectTexture {
    FXTEX_PART, FXTEX_SNFL, FXTEX_CLOD, FXTEX_SPRY, FXTEX_HALO, FXTEX_BRK1, FXTEX_BRK2, FXTEX_BRK3, FXTEX_NDL1,
    FXTEX_NDL2, FXTEX_SWD1, FXTEX_SWD2, FXTEX_SWP1, FXTEX_SWP2, FXTEX_CNF1, FXTEX_CNF2, FXTEX_BLB1, FXTEX_BLB2,
    FXTEX_STR1, FXTEX_STR2, FXTEX_STR3, FXTEX_NOIS, FXTEX_STRK, FXTEX_TRAL, FXTEX_EX06, FXTEX_EX07, FXTEX_EX08,
    FXTEX_EX09, FXTEX_LENS, FXTEX_BLNK, FXTEX_MIP1_8H, FXTEX_MIP1, FXTEX_MIP2, FXTEX_BEAM, FXTEX_FOG0, FXTEX_SPEC,
    FXTEX_ENVR, FXTEX_EXLM, FXTEX_COUNT,
};

// The textures of the particles and the other effects (retail allocates it as "EffectsLoader"). Size 0x98.
class cEffectsLoader {
public:
    cEffectsLoader();
    ~cEffectsLoader() {}

    /* 0x00 */ int Textures[FXTEX_COUNT]; // 0 for one that the file doesn't have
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

// The application: cAppMan plus the game's systems (RTTI name). Size 0x7CC. The names of its members and functions are
// descriptive, but for those that SSX 3 has too.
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
    // The open archives.
    /* 0x034 */ int AnimBigFile; // data/char/anm.big
    /* 0x038 */ int CharModelBigFile; // data/char/mdlps2.big
    /* 0x03C */ int BoardModelBigFile; // data/char/brdps2.big
    /* 0x040 */ int CharTextureBigFile; // data/char/texps2.big
    /* 0x044 */ int mAudioBigFile; // data/audio/audio.big
    /* 0x048 */ int mMusicBigFile; // data/audio/music.big
    /* 0x04C */ int mSpeechBigFile; // data/audio/speech.big
    /* 0x050 */ void* TextTable; // the game's texts in the chosen language, as the locale file has them (cUnknownTextTable)
    /* 0x054 */ int TextTableSize; // the size of the buffer, which only grows
    /* 0x058 */ tLanguage Language;
    /* 0x05C */ cFont* TitleFont; // data/fonts/title.sfn
    /* 0x060 */ cFont* MenuFont; // data/fonts/menu.sfn
    /* 0x064 */ cModelNameList ModelNames; // descriptive name
    /* 0x698 */ cBigFile CourseArchive; // open while the course loads
    /* 0x724 */ cGraphicsMan* GraphicsMan;
    /* 0x728 */ cPictureMan* Pictures; // of the menus and the race display
    /* 0x72C */ cTransitionMan* TransitionMan;
    /* 0x730 */ cGame* Game; // the race game, 0 if it isn't running
    /* 0x734 */ cFE3D* FE3D; // the front end, 0 if it isn't running
    /* 0x738 */ int Unknown738;
    /* 0x73C */ int NextModule; // a tNextModule: which module CreateModule makes next
    /* 0x740 */ char BuildDate[0x80]; // the build's date and time
    /* 0x7C0 */ bool Unknown7C0;
    /* 0x7C4 */ bool Unknown7C4;
    /* 0x7C8 */ int Unknown7C8;
};

inline cAppMan* cAppMan::getAppMan() { return cAppMan::TheAppMan; }

// Descriptive name: the picture with this index from cApplication::Pictures; a negative index gives a default one.
void* getPicture(void* pictures, int index);

#endif /* BX_APPMAN_H */
