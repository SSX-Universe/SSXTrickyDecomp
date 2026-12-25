#ifndef UI_POPOVERLAYS_H
#define UI_POPOVERLAYS_H

// Descriptive file name. The overlays of the unit `ui/overlayman` that come last in its headers (ui/overlayman.h): the
// small ones over the race, the two of the lessons, and the screens between two events.
#include "ui/backdropoverlay.h"
#include "ui/overlayman.h"
#include "ui/saveoverlay.h"
#include "main/raceprogress.h"

// The countdown before a race. Size 0x38.
class cCountdownOverlay : public cScreenOverlay {
public:
    cCountdownOverlay() {}
    virtual ~cCountdownOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);

    // Descriptive name: how many frames GO still shows.
    /* 0x2C */ int GoFrames;
    // Descriptive name: the number shown, 0 for GO.
    /* 0x30 */ int Number;
    // Descriptive name: how far the number or GO is through its time, 0 to 1.
    /* 0x34 */ float Progress;
};

// One of the two entries of cPopFinishOverlay. Size 0x3C.
class tPopFinishEntry {
public:
    // Descriptive name: whether the rider's place is shown, instead of the word for having finished.
    /* 0x00 */ bool ShowsPlace;
    // Descriptive name: frames until the texts are filled in.
    /* 0x04 */ int Delay;
    // Descriptive name: whether the texts are still to be filled in.
    /* 0x08 */ bool IsWaiting;
    // Descriptive name: whether the time is shown against the one to beat.
    /* 0x0C */ bool ShowsTime;
    // Descriptive name: the medal's picture, -1 for none.
    /* 0x10 */ int MedalPicture;
    // Descriptive name: the place as a character.
    /* 0x14 */ char Place[2];
    // Descriptive name: the points or the time as text.
    /* 0x16 */ unsigned short ResultText[0x11];
    // Descriptive name: how far the texts have faded in, 0 to 1.
    /* 0x38 */ float Alpha;
};


// Size 0xA4.
class cPopFinishOverlay : public cScreenOverlay {
public:
    cPopFinishOverlay() {}
    virtual ~cPopFinishOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the finish overlay, else 0.
    virtual cPopFinishOverlay* getPopFinishOverlay() { return this; }
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int view);
    // Descriptive name: whether the overlay is shown and hidden for each view by itself.
    virtual bool isPerView() { return true; }

    /* 0x2C */ tPopFinishEntry Entries[2];
};

// Size 0x30.
class cPopAsyncLoadOverlay : public cScreenOverlay {
public:
    cPopAsyncLoadOverlay() {}
    virtual ~cPopAsyncLoadOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view) { Frames = 0; }

    // Descriptive name: the frames since the overlay was shown.
    /* 0x2C */ int Frames;
};

// Fades the screen to black. Size 0x2C.
class cBlackFadeOverlay : public cScreenOverlay {
public:
    cBlackFadeOverlay() {}
    virtual ~cBlackFadeOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
};

// Size 0x348.
class cLessonOverlay : public cBackdropOverlay {
public:
    cLessonOverlay() {}
    virtual ~cLessonOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
};

// Size 0x348.
class cLessonControllerOverlay : public cBackdropOverlay {
public:
    cLessonControllerOverlay() {}
    virtual ~cLessonControllerOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
};

// The points screen after a race. The backdrop is at 0x44C.
class cPointDistributionOverlay : public cSaveOverlay {
public:
    cPointDistributionOverlay() { SelectedStat = 0; }
    virtual ~cPointDistributionOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the point distribution overlay, else 0.
    virtual cPointDistributionOverlay* getPointDistributionOverlay() { return this; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int view);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: shows the player's new rank if they have reached one; returns whether it is shown.
    int showNewRank();

    // Descriptive name: the points to give away when the screen was shown.
    /* 0x438 */ int PointsAtStart;
    /* 0x43C */ int Unknown43C; // the same as PointsAtStart; nothing reads it
    // Descriptive name: The selected stat, 0 to 3.
    /* 0x440 */ int SelectedStat;
    // Descriptive name: whether the screen shows the rank the player has reached.
    /* 0x444 */ int ShowsNewRank;
    // Descriptive name: The seconds left before the screen closes.
    /* 0x448 */ float TimeLeft;
};

// Descriptive name: the text ids of the four stats' titles.
extern int gStatTitleIds[4];

// The screen that offers the next venue (RTTI name: the string "23cSelectNextVenueOverlay" in the type-info
// function at 0x1BE088, which calls cSaveOverlay's). The backdrop is at 0x570.
class cSelectNextVenueOverlay : public cSaveOverlay {
public:
    cSelectNextVenueOverlay() { BackToResults = false; }
    virtual ~cSelectNextVenueOverlay() {}
    // Descriptive name: Returns the overlay itself if it selects the next venue, else 0.
    virtual cSelectNextVenueOverlay* getSelectNextVenueOverlay() { return this; }
    // Descriptive name: sets where going back leads.
    void setBackToResults(bool value) { BackToResults = value; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: The number of lines: the venues and two more.
    /* 0x438 */ int NumLines;
    // Descriptive name: The number of venues listed.
    /* 0x43C */ int NumVenues;
    // Descriptive name: The venue of each line.
    /* 0x440 */ tVenue Venues[13];
    // Descriptive name: The text of each line.
    /* 0x474 */ unsigned short* LineTexts[15];
    // Descriptive name: Whether each venue can be chosen.
    /* 0x4B0 */ bool VenueEnabled[13];
    /* 0x4E4 */ char Unknown4E4[8]; // nothing uses it
    // Descriptive name: The picture of each venue.
    /* 0x4EC */ int VenuePictures[13];
    /* 0x520 */ char Unknown520[0x38]; // nothing uses it
    // Descriptive name: The selected line.
    /* 0x558 */ int SelectedLine;
    // Descriptive name: whether going back leads to the results; else to the choice of the event.
    /* 0x55C */ bool BackToResults;
    // Descriptive name: the y of the list; only set.
    /* 0x560 */ float ListTop;
    // Descriptive name: the x of the list; only set.
    /* 0x564 */ float ListLeft;
    /* 0x568 */ char Unknown568[8]; // nothing uses it
};

// Descriptive names, after the texts: the lines of cSelectNextEventOverlay's menu.
enum tNextEventOption {
    NEXT_EVENT_RACE,
    NEXT_EVENT_SHOWOFF,
    NEXT_EVENT_TIME_CHALLENGE,
    NEXT_EVENT_SET_UP_CHARACTER,
    NEXT_EVENT_QUIT,
    NUM_NEXT_EVENT_LINES
};

// The screen that offers the next event. The backdrop is at 0x478.
class cSelectNextEventOverlay : public cSaveOverlay {
public:
    cSelectNextEventOverlay() { BackToResults = false; }
    virtual ~cSelectNextEventOverlay() {}
    // Descriptive name: Returns the overlay itself if it selects the next event, else 0.
    virtual cSelectNextEventOverlay* getSelectNextEventOverlay() { return this; }
    // Descriptive name: sets where going back leads.
    void setBackToResults(bool value) { BackToResults = value; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: The texts of the five lines.
    /* 0x438 */ const unsigned short* LineTexts[5];
    // Descriptive name: Whether each line can be chosen.
    /* 0x44C */ bool LineEnabled[5];
    // Descriptive name: The selected line, 0 to 4.
    /* 0x460 */ int SelectedLine;
    // Descriptive name: whether the player can go back to the results.
    /* 0x464 */ bool BackToResults;
    // Descriptive name: the y of the list; only set.
    /* 0x468 */ float ListTop;
    // Descriptive name: the x of the list; only set.
    /* 0x46C */ float ListLeft;
    // Descriptive name: the size of the list's text when it is measured.
    /* 0x470 */ float ListScale;
    /* 0x474 */ char Unknown474[4]; // nothing uses it
};

#endif /* UI_POPOVERLAYS_H */
