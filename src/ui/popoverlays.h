#ifndef UI_POPOVERLAYS_H
#define UI_POPOVERLAYS_H

// Descriptive file name. The overlays of the unit `ui/overlayman` that come last in its headers (ui/overlayman.h): the
// small ones over the race, the two of the lessons, and the screens between two events.
#include "ui/backdropoverlay.h"
#include "ui/overlayman.h"
#include "ui/saveoverlay.h"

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
    virtual void onShow(int arg);

    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ float Unknown34;
};

// One of the two entries of cPopFinishOverlay. Size 0x3C.
class tPopFinishEntry {
public:
    /* 0x00 */ bool Unknown00;
    /* 0x04 */ int Unknown04; // frames until the entry fills in its text
    /* 0x08 */ bool Unknown08; // it is waiting to
    /* 0x0C */ bool Unknown0C;
    /* 0x10 */ int Unknown10; // the picture, -1 for none
    /* 0x14 */ char Unknown14[2]; // the place as a character
    /* 0x16 */ unsigned short Unknown16[0x11];
    /* 0x38 */ float Unknown38; // its alpha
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
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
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
    virtual void onShow(int arg) { Unknown2C = 0; }

    /* 0x2C */ int Unknown2C;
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
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    int func_001BA300();

    /* 0x438 */ int Unknown438;
    /* 0x43C */ int Unknown43C;
    // Descriptive name: The selected stat, 0 to 3.
    /* 0x440 */ int SelectedStat; // the selected stat (0-3)
    /* 0x444 */ int Unknown444;
    // Descriptive name: The seconds left before the screen closes.
    /* 0x448 */ float TimeLeft; // the time left once Unknown444 is set
};

// Descriptive name: How many venues getRaceVenue can give.
extern int kNumRaceVenues; // the numbers of entries of the tables getRaceVenue, getShowoffVenue and getVenue read
// Descriptive name: How many venues getShowoffVenue can give.
extern int kNumShowoffVenues;
// Descriptive name: How many venues getVenue can give.
extern int kNumVenues;
// Descriptive name: The text ids of the four stats' titles.
extern int gStatTitleIds[4]; // pictures

// The screen that offers the next venue (RTTI name: the string "23cSelectNextVenueOverlay" in the type-info
// function at 0x1BE088, which calls cSaveOverlay's). The backdrop is at 0x570.
class cSelectNextVenueOverlay : public cSaveOverlay {
public:
    cSelectNextVenueOverlay() { Unknown55C = false; }
    virtual ~cSelectNextVenueOverlay() {}
    // Descriptive name: Returns the overlay itself if it selects the next venue, else 0.
    virtual cSelectNextVenueOverlay* getSelectNextVenueOverlay() { return this; }
    void func_001BDD88(bool value) { Unknown55C = value; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: The number of lines: the venues and two more.
    /* 0x438 */ int NumLines; // the number of lines
    // Descriptive name: The number of venues listed.
    /* 0x43C */ int NumVenues; // the number of venues
    // Descriptive name: The venue of each line.
    /* 0x440 */ tVenue Venues[13]; // the venues
    // Descriptive name: The text of each line.
    /* 0x474 */ unsigned short* LineTexts[15]; // the text of each line, in a static of onShow
    // Descriptive name: Whether each venue can be chosen.
    /* 0x4B0 */ bool VenueEnabled[13]; // nonzero: the venue can be chosen
    /* 0x4E4 */ char Unknown4E4[8];
    // Descriptive name: The picture of each venue.
    /* 0x4EC */ int VenuePictures[13]; // the picture of each venue
    /* 0x520 */ char Unknown520[0x38];
    // Descriptive name: The selected line.
    /* 0x558 */ int SelectedLine; // the selected line
    /* 0x55C */ bool Unknown55C;
    /* 0x560 */ float Unknown560;
    /* 0x564 */ float Unknown564;
    /* 0x568 */ char Unknown568[8];
};

// The screen that offers the next event. The backdrop is at 0x478.
class cSelectNextEventOverlay : public cSaveOverlay {
public:
    cSelectNextEventOverlay() { Unknown464 = false; }
    virtual ~cSelectNextEventOverlay() {}
    // Descriptive name: Returns the overlay itself if it selects the next event, else 0.
    virtual cSelectNextEventOverlay* getSelectNextEventOverlay() { return this; }
    void func_001BDA30(bool value) { Unknown464 = value; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: The texts of the five lines.
    /* 0x438 */ const unsigned short* LineTexts[5]; // the texts of the lines
    // Descriptive name: Whether each line can be chosen.
    /* 0x44C */ bool LineEnabled[5]; // nonzero: the line can be chosen
    // Descriptive name: The selected line, 0 to 4.
    /* 0x460 */ int SelectedLine; // the selected line (0-4)
    /* 0x464 */ bool Unknown464;
    /* 0x468 */ float Unknown468;
    /* 0x46C */ float Unknown46C;
    /* 0x470 */ float Unknown470;
    /* 0x474 */ char Unknown474[4];
};

#endif /* UI_POPOVERLAYS_H */
