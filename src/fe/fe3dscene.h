#ifndef FE_FE3DSCENE_H
#define FE_FE3DSCENE_H

#include "math/vector.h"
#include "bx/appman.h"
#include "fe/fe3dscenelist.h"

// The front end's 3D module (RTTI cFE3D, derived from cGameModule). The application object keeps the module at 0x734.
// The names are ours, but for the classes'.

class cFE3DState;
class cFE3DInput;
class cFE3DCharacter;
class cFE3DSoundBase;
class cFE3DCameraCombined;
class cFE3DMovieGeometry;
// Descriptive name: what a player has chosen on the character select screen.
struct tFE3DPlayerChoice {
    tFE3DPlayerChoice()
    {
        Chosen = 0;
        Shown = 0;
    }
    char getShown() { return Shown; }
    void setShown(char place) { Shown = place; }

    /* 0x0 */ char Chosen; // the character
    /* 0x1 */ char Shown; // the place on the screen that is looked at

    // Descriptive name: goes back to the character that is chosen at first.
    void resetCharacter();
};

// Descriptive name: how many venues the front end shows.
enum { kNumFEVenues = 10 };

// Descriptive names: the modes that the stage has a scene for.
enum tStageMode {
    kStageMode_Practice = 0,
    kStageMode_SingleEvent = 1,
    kStageMode_WorldCircuit = 2,
    kStageMode_None = 3,
};

// Descriptive name: the scripts, sounds and camera moves of the front end's stage. The screens say where the player goes, and
// the stage follows. It remembers the mode and the venue that are open on it.
struct tFE3DStage {
    tFE3DStage()
    {
        Mode = kStageMode_None;
        Venue = -1;
    }
    ~tFE3DStage() {}
    // Descriptive name: plays the script that closes the venue opened last.
    void closeVenue();
    // Descriptive name: plays the scripts that close the last game mode's scene and open the new one's.
    void showMode(char mode);
    // Descriptive name: moves the camera from the title to the choice of the mode.
    void leaveTitle();
    // Descriptive name: resets the chosen characters and moves the camera to them.
    void openCharacterSelect();
    // Descriptive name: moves the camera to the venues.
    void openVenueSelect();
    // Descriptive names: closes what was open, for the way back to an earlier screen.
    void returnToTitle();
    void returnToModeSelect();
    void returnToCharacterSelect();
    // Descriptive name: ends the title's scene and starts the music for the choice of the mode.
    void stopTitle();
    // Descriptive name: starts the title's music.
    void playTitleMusic();
    // Descriptive name: shows the medals that the player has on each venue, or hides them.
    void showMedals(int show);
    // Descriptive name: starts the music of the events and venues.
    void playEventMusic();
    // Descriptive name: plays the movie of a venue and stops the others.
    void showVenueMovie(char venue, int play);
    // Descriptive name: plays the script that opens a venue.
    void openVenue(char venue);
    // Descriptive name: says the line of the lowest difficulty.
    void sayEasyLine();
    // Descriptive name: says the line of the middle difficulty.
    void sayMediumLine();
    // Descriptive name: says the line of the highest difficulty.
    void sayHardLine();

    /* 0x0 */ char Mode; // a tStageMode
    /* 0x1 */ char Venue; // its place in the list, -1 for none
};

// The two scripts of a venue on the stage.
struct tFE3DEventName {
    /* 0x0 */ const char* Open;
    /* 0x4 */ const char* Close;
};
// Descriptive name: The two scripts of each venue on the front end's stage.
extern tFE3DEventName kVenueScriptNames[];

class cAsyncBdrLoad;
class cAsyncBigFile;
class cBigFile;
class cVideoStreamMan;
class cFE3DStateVideo;

// Descriptive name: the stack of the open screens. A closed screen waits in the second list until the next update destroys it.
class cFE3DStateStack {
public:
    ~cFE3DStateStack();
    // Descriptive name: Lays out the widgets of every open screen.
    void formatStates();
    // Descriptive name: Updates the top state, then destroys the closed ones.
    void update();
    // Descriptive name: Tells the old top it loses focus, adds the state to the end and gives it focus.
    void push(cFE3DState* state);
    // Descriptive name: Takes the top state off the stack and gives the focus to the one below.
    cFE3DState* removeTop();
    // Descriptive name: Takes off the top state, destroys its screen and queues it for deletion.
    void pop();
    // Descriptive name: Destroys the open and the closed states.
    void destroyStates();

    /* 0x00 */ cList OpenStates;
    /* 0x24 */ cList ClosedStates;
};

// What the player has chosen to play (cFE3D::Mode); named after EA's texts for the menu's entries.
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
    cFE3D(int firstTime);
    virtual ~cFE3D();
    virtual void Init();
    virtual int loseFocus();
    // Descriptive name: Returns the number of players in the front end.
    char getNumPlayers() { return NumPlayers; }
    virtual void gainFocus();
    virtual void update();
    virtual int render();

    // Descriptive name: which of four animations the chosen character plays next.
    char getNextAnimVariant();
    // Descriptive name: Sets the number of players in the front end.
    void setNumPlayers(char players);
    // Descriptive name: sets the roster up for the chosen mode and ends the front end.
    void startRace();
    // Descriptive name: Returns how many of the two pads are connected.
    int getNumPads();
    // Descriptive name: whether the front end opens at the rider setup, for the next event, instead of at the title.
    int goesToRiderSetup();
    // Descriptive name: Returns the character at a place in the selection screen.
    int getCharacterAt(char place);
    // Descriptive name: Returns the place of a character in the selection screen.
    int findCharacterPlace(char character);
    // Descriptive name: makes the screen to choose a character.
    cFE3DState* createCharacterSelect(cFE3DState* caller);
    // Descriptive name: makes the screen for the number of players, or with one pad the character select.
    cFE3DState* createNumPlayers(cFE3DState* caller);
    // Descriptive name: Returns the pad that gave the last input, counted from 1.
    char getActivePad() { return ActivePad; }
    // Descriptive name: Stores the pad that gave the last input, counted from 1.
    void setActivePad(char value) { ActivePad = value; }
    // Descriptive name: ends the front end and loads the race.
    void startLeaving() { Leaving = 1; }
    // Descriptive name: whether the front end is about to end.
    char isLeaving() { return Leaving; }
    virtual int isRunning() { return Running; }
    // Descriptive names: where a character stands, seen from the middle of the circle they stand in.
    void setCharacterOffset(const t4Vector& offset) { CharacterOffset = offset; }
    t4Vector* getCharacterOffset() { return &CharacterOffset; }
    // Descriptive name: Whether two pads are connected.
    bool hasTwoPads() { return getNumPads() >= 2; }
    void func_00265C20() {}
    // Descriptive names: the character that a player chose.
    void setChosenCharacter(int player, char character)
    {
        tFE3DPlayerChoice& choice = PlayerChoices[player];
        choice.Chosen = character;
    }
    char getChosenCharacter(int player) { return (player + PlayerChoices)->Chosen; }
    // Descriptive names: what the player has chosen to play, a tFE3DMode.
    void setMode(int mode) { Mode = mode; }
    int getMode() { return Mode; }
    // Descriptive name: starts the wait for the introduction again.
    void resetIdleTime() { IdleFrames = 0; }

    // Descriptive name: The number of players.
    /* 0x04 */ char NumPlayers;
    // Descriptive name: The pad that controls the front end.
    /* 0x05 */ char ActivePad;
    /* 0x06 */ char Leaving; // 1 when the front end is about to end, 2 once the race is loading
    /* 0x08 */ int Running;
    /* 0x0C */ cAsyncBigFile* ModelFiles; // the riders' models, only until the front end starts
    /* 0x10 */ cAsyncBigFile* BoardFiles; // the boards' models
    /* 0x14 */ cAsyncBigFile* TextureFiles; // the riders' and boards' textures
    /* 0x18 */ cAsyncBdrLoad* BoarderLoader;
    /* 0x1C */ cBigFile* WorldFile; // the stage's models, while they are loaded
    // Descriptive name: The twelve riders shown in the front end.
    /* 0x20 */ cFE3DCharacter* Characters[12];
    // Descriptive name: The front end's camera.
    /* 0x50 */ cFE3DCameraCombined* Camera;
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ t4Vector CharacterOffset;
    /* 0x70 */ tFE3DStage Stage;
    // Descriptive name: What each player's pad does in the front end.
    /* 0x74 */ cFE3DInput* Inputs[2];
    /* 0x7C */ tFE3DPlayerChoice PlayerChoices[2];
    /* 0x80 */ cFE3DScene Scene;
    // Descriptive name: The sounds of the front end.
    /* 0xA4 */ cFE3DSoundBase* Sound;
    // Descriptive name: The stack of the open screens.
    /* 0xA8 */ cFE3DStateStack StateStack;
    /* 0xF0 */ int Mode; // a tFE3DMode
    /* 0xF4 */ int IdleFrames; // how long no key has been pressed
    // Descriptive name: The screen that plays a movie instead of the scene, 0 for none.
    /* 0xF8 */ cFE3DState* Video;
    // Descriptive name: The surfaces the venues' movies are played on.
    /* 0xFC */ cFE3DMovieGeometry* VenueMovies[kNumFEVenues];
    // Descriptive name: The manager of the movies' streams.
    /* 0x124 */ cVideoStreamMan* VideoStreams;
};

// Descriptive name: the character that this player has chosen. An inline, as retail keeps the division's zero check of the
// "% 12" in two functions of the select and accept screens that don't use the character. Not a
// member: fe/fe3dscene has a copy of every inline member of cFE3D and none of this.
inline cFE3DCharacter* getChosenCharacter(cFE3D* scene, int player)
{
    return scene->Characters[(scene->PlayerChoices + player)->Shown % 12];
}

#endif /* FE_FE3DSCENE_H */
