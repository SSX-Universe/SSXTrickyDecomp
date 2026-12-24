#ifndef FE_FE3DSCENE_H
#define FE_FE3DSCENE_H

#include "math/vector.h"
#include "bx/appman.h"
#include "fe/fe3dscenelist.h"

// The front end's 3D module (RTTI cFE3D, derived from cGameModule). The application object keeps the module at 0x734.
// SSX 3 has no 3D front end, so the member and virtual names are placeholders; the class names, bases and slot counts
// come from the RTTI.

class cFE3DState;
class tFE3DUnknown74;
class cFE3DCharacter;
class cFE3DSoundBase;
class cFE3DCameraCombined;
class cFE3DMovieGeometry;
// Two bytes of the module's table at 0x7C.
struct tFE3DSceneEntry {
    tFE3DSceneEntry()
    {
        Unknown0 = 0;
        Unknown1 = 0;
    }
    // Descriptive names: the two accessors are guesses, from how showCharactersAround reads and writes the byte.
    char getUnknown1() { return Unknown1; }
    void setUnknown1(char value) { Unknown1 = value; }

    /* 0x0 */ char Unknown0;
    /* 0x1 */ char Unknown1;

    // Descriptive name: goes back to the character that is chosen at first.
    void resetCharacter();
};

// The two bytes the module keeps at 0x70 (Unknown00 starts at 3, Unknown01 at -1). Its functions are the screens'
// calls to the module: they fire the script events of the front end ("onTitleOpen", ...) and call into the
// object at 0xA4; none of them reads `this` but the one that sets the first byte, yet every caller passes this
// address, so they belong to this type.
struct tFE3DUnknown70 {
    tFE3DUnknown70()
    {
        Unknown00 = 3;
        Unknown01 = -1;
    }
    ~tFE3DUnknown70() {}
    // Descriptive name: Fires the closing event of the entry that openEntry opened.
    void closeEntry();
    // Descriptive name: plays the scripts that close the last game mode's scene and open the new one's.
    void showMode(char value);
    // Descriptive name: moves the camera from the title to the choice of the mode.
    void leaveTitle();
    // Descriptive name: resets the chosen characters and moves the camera to them.
    void openCharacterSelect();
    void func_00262B78();
    void func_00262BD0();
    void func_00262C20();
    void func_00262C60();
    // Descriptive name: ends the title's scene and starts the music for the choice of the mode.
    void stopTitle();
    // Descriptive name: starts the title's music.
    void playTitleMusic();
    // Descriptive name: shows the medals that the player has on each venue, or hides them.
    void showMedals(int flag);
    // Descriptive name: starts the music of the events and venues.
    void playEventMusic();
    // Descriptive name: plays the movie of a venue and stops the others.
    void showVenueMovie(char value, int flag);
    // Descriptive name: Fires the opening event of an entry and remembers it.
    void openEntry(char value);
    // Descriptive name: says the line of the lowest difficulty.
    void sayEasyLine();
    // Descriptive name: says the line of the middle difficulty.
    void sayMediumLine();
    // Descriptive name: says the line of the highest difficulty.
    void sayHardLine();

    /* 0x0 */ char Unknown00;
    /* 0x1 */ char Unknown01;
};

// The pairs of script events that tFE3DUnknown70 fires for its Unknown01.
struct tFE3DEventName {
    /* 0x0 */ const char* Name;
    /* 0x4 */ const char* Unknown4; // the event that ends it
};
// Descriptive name: The two scripts of each venue on the front end's stage.
extern tFE3DEventName kVenueScriptNames[];

// The front end's 3D module. Allocated by cApplication::CreateModule (func_00263280 is its constructor, with a
// flag). Size 0x128 or more.
class cAsyncBdrLoad;
class cAsyncBigFile;
class cUnknown23BB70;
class cVideoStreamMan;
class cFE3DStateVideo;

// The stack of open screens (cFE3D keeps it at 0xA8). A closed screen waits in the second list until the next
// update destroys it. Size 0x48.
// Descriptive name: The stack of the open screens.
class cFE3DStateStack {
public:
    ~cFE3DStateStack();
    // Descriptive name: Lays out the widgets of every open screen.
    void formatStates();
    // Descriptive name: Updates the top state, then destroys the closed ones.
    void update();
    // Descriptive name: Tells the old top it loses focus, adds the state to the end and gives it focus.
    void push(cFE3DState* state); // opens a screen on top
    // Descriptive name: Takes the top state off the stack and gives the focus to the one below.
    cFE3DState* removeTop(); // takes the top screen off
    // Descriptive name: Takes off the top state, destroys its screen and queues it for deletion.
    void pop(); // closes the top screen
    // Descriptive name: Destroys the open and the closed states.
    void destroyStates();

    /* 0x00 */ cList Unknown00;
    /* 0x24 */ cList Unknown24;
};

// What the player has chosen to play (UnknownF0); named after EA's texts for the menu's entries.
enum tFE3DMode {
    kFEMode_SingleEvent = 0,
    kFEMode_Practice = 1,
    kFEMode_WorldCircuit = 2,
    kFEMode_TrickTutorial = 3,
    kFEMode_FreeRide = 4,
};

class cFE3D : public cGameModule {
public:
    cFE3D() {}
    cFE3D(int flag);
    virtual ~cFE3D();
    virtual void Init();
    virtual int unknownSlot2();
    // Descriptive name: Returns the number of players in the front end.
    char getNumPlayers() { return NumPlayers; }
    virtual void gainFocus();
    virtual void unknownSlot5();
    virtual int unknownSlot6();

    // Descriptive name: which of four animations the chosen character plays next.
    char getNextAnimVariant();
    // Descriptive name: Sets the number of players in the front end.
    void setNumPlayers(char value);
    // Descriptive name: sets the roster up for the chosen mode and ends the front end.
    void startRace();
    // Descriptive name: Returns how many of the two pads are connected.
    int getNumPads();
    int func_00265AF8();
    // Descriptive name: Returns the character at a place in the selection screen.
    int getCharacterAt(char index);
    // Descriptive name: Returns the place of a character in the selection screen.
    int findCharacterPlace(char value);
    // Descriptive name: makes the screen to choose a character.
    cFE3DState* createCharacterSelect(cFE3DState* caller);
    // Descriptive name: makes the screen for the number of players, or with one pad the character select.
    cFE3DState* createNumPlayers(cFE3DState* caller);
    // Descriptive name: Returns the pad that gave the last input, counted from 1.
    char getActivePad() { return ActivePad; }
    // Descriptive name: Stores the pad that gave the last input, counted from 1.
    void setActivePad(char value) { ActivePad = value; }
    void func_00265C78() { Unknown06 = 1; }
    char func_00265C70() { return Unknown06; }
    virtual int unknownSlot3() { return Unknown08; }
    void func_00265C58(const t4Vector& value) { Unknown60 = value; }
    t4Vector* func_00265C50() { return &Unknown60; }
    // Descriptive name: Whether two pads are connected.
    bool hasTwoPads() { return getNumPads() >= 2; }
    void func_00265C20() {}
    // Descriptive name: keeps the character that a player chose.
    void setChosenCharacter(int index, char value)
    {
        tFE3DSceneEntry& entry = Unknown7C[index];
        entry.Unknown0 = value;
    }
    char func_00265C00(int index) { return (index + Unknown7C)->Unknown0; }
    void func_00265BF8(int value) { UnknownF0 = value; }
    int func_00265BF0() { return UnknownF0; }
    void func_00265BE8() { UnknownF4 = 0; }

    // Descriptive name: The number of players.
    /* 0x04 */ char NumPlayers;
    // Descriptive name: The pad that controls the front end.
    /* 0x05 */ char ActivePad;
    /* 0x06 */ char Unknown06;
    /* 0x08 */ int Unknown08; // the module's state, slot 3 returns it
    /* 0x0C */ cAsyncBigFile* Unknown0C; // the characters' files (a cMemoryBigFile)
    /* 0x10 */ cAsyncBigFile* Unknown10; // the bodies' (a cMemoryBigFile)
    /* 0x14 */ cAsyncBigFile* Unknown14; // the boards'
    /* 0x18 */ cAsyncBdrLoad* Unknown18;
    /* 0x1C */ cUnknown23BB70* Unknown1C;
    // Descriptive name: The twelve riders shown in the front end.
    /* 0x20 */ cFE3DCharacter* Characters[12];
    // Descriptive name: The front end's camera.
    /* 0x50 */ cFE3DCameraCombined* Camera;
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ t4Vector Unknown60;
    /* 0x70 */ tFE3DUnknown70 Unknown70;
    // Descriptive name: What each player's pad does in the front end.
    /* 0x74 */ tFE3DUnknown74* Inputs[2];
    /* 0x7C */ tFE3DSceneEntry Unknown7C[2];
    /* 0x80 */ cFE3DScene Scene;
    // Descriptive name: The sounds of the front end.
    /* 0xA4 */ cFE3DSoundBase* Sound;
    // Descriptive name: The stack of the open screens.
    /* 0xA8 */ cFE3DStateStack StateStack; // the open screens
    /* 0xF0 */ int UnknownF0;
    /* 0xF4 */ int UnknownF4;
    // Descriptive name: The screen that plays a movie instead of the scene, 0 for none.
    /* 0xF8 */ cFE3DState* Video; // the movie, drawn instead of the scene
    // Descriptive name: The surfaces the venues' movies are played on.
    /* 0xFC */ cFE3DMovieGeometry* VenueMovies[10];
    // Descriptive name: The manager of the movies' streams.
    /* 0x124 */ cVideoStreamMan* VideoStreams;
};

// Descriptive name: the character that this player has chosen. An inline, as retail keeps the division's zero check of the
// "% 12" in two functions that don't use the character (0x00274DF0 and 0x002759A0 of the select and accept screens). Not a
// member: fe/fe3dscene has a copy of every inline member of cFE3D and none of this.
inline cFE3DCharacter* getChosenCharacter(cFE3D* scene, int player)
{
    return scene->Characters[(scene->Unknown7C + player)->Unknown1 % 12];
}

#endif /* FE_FE3DSCENE_H */
