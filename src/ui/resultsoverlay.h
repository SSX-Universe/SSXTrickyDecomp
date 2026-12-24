#ifndef UI_RESULTSOVERLAY_H
#define UI_RESULTSOVERLAY_H

// The results screen of the unit `ui/overlayman` (RTTI name cResultsOverlay: the string "15cResultsOverlay" in the
// type-info function at 0x1BFD70, which follows its destructor at 0x1BFC70; the destructor has an in-charge flag, so
// cBackdropOverlay is a virtual base). Its inline members format and read the text and number
// tables the results screens fill in (gResultsText and gResultsHeadings are 16-bit text, 0x80 bytes per entry, the first in
// groups of 16; gResultsTitle is one more text; the others are number tables). Retail has out-of-line copies of them in
// the unit, in the reverse of the declaration order.

#include "main/memcard.h"
#include "main/gamedata.h"
#include "ui/backdropoverlay.h"
#include "ui/overlayman_callees.h"
#include "ui/saveoverlay.h"

// The classes derived from cResultsOverlay keep their data first (the virtual base cBackdropOverlay follows it, so
// the object starts with the pointer to it) and have no vtable of their own: they override slots of cScreenOverlay.

// The results screens' variables, which ui/overlayman.cpp defines. GCC writes those without a value in the order of their
// first declarations, so this is retail's order (0x00338240 to 0x0033CA40).
// Descriptive name: The text for several things unlocked, for each kind.
extern const unsigned short* gUnlockedTextsPlural[10];
// Descriptive name: The text for one thing unlocked, for each kind.
extern const unsigned short* gUnlockedTexts[10];
// Descriptive name: The title of the next race screen for each heat.
extern const unsigned short* gNextRaceTitles[3];
// Descriptive names: the size of the name entry's grid of characters.
enum { NAME_ENTRY_ROWS = 3, NAME_ENTRY_COLUMNS = 14 };
// Descriptive name: The characters of the name entry by row and column; 'd' deletes the last one and 'e' ends the name.
extern char gNameEntryCharacters[NAME_ENTRY_ROWS][NAME_ENTRY_COLUMNS];
// Descriptive name: a rider's line of the results. Size 0x78.
struct tResultsRider {
    // Descriptive name: the player's slot.
    /* 0x00 */ int Slot;
    // Descriptive name: the first column with the rider's figures.
    /* 0x04 */ int Column;
    // Descriptive name: the name of the rider's best trick.
    /* 0x08 */ char TrickName[0x6E];
};
// Descriptive name: The four riders the results screens show.
extern tResultsRider gResultsRiders[4];
// Descriptive name: The title of the race results screen for each heat.
extern const unsigned short* gRaceResultsTitles[3];
// Descriptive name: The formats of the titles of the lists of records.
extern const unsigned short* gHiScoreTitles[3];
// Descriptive names: where a column of the results puts its text (renderFront of cResultsOverlay). An enum and not an
// int: retail moves the stores of these past the ones around them, which onShow__21cHiScoreRecordOverlayi shows.
enum tResultsAlign {
    kResultsAlignLeft = 0,
    kResultsAlignCentre = 1,
    kResultsAlignRight = 2,
};
// Descriptive name: The alignment of each results column.
extern tResultsAlign gResultsColumnAlign[8];
// Descriptive names, from the colours renderFront of cResultsOverlay draws them in. The higher of a cell's row and column
// counts. An enum and not an int: in onShow__20cViewHiScoresOverlayi the stores don't stop a load of an int.
enum tResultsColour {
    kResultsColourNone = -1, // white, like kResultsColourWhite
    kResultsColourYellow = 0,
    kResultsColourOrange = 1,
    kResultsColourWhite = 2,
};
// Descriptive name: The colour of each results column.
extern tResultsColour gResultsColumnColours[8];
// Descriptive name: The colour of each results row.
extern tResultsColour gResultsRowColours[16];
// Descriptive name: The 17 edges that the results rows lie between.
extern float gResultsRowPositions[17];
// Descriptive name: The x of the edges between the results columns.
extern float gResultsColumnPositions[9];
// Descriptive name: The x at which the rows of the results start.
extern float gResultsRowLeft;
// Descriptive name: The results screens' texts, by group and index, 64 characters each.
extern unsigned short gResultsText[8][16][64];
// Descriptive name: The heading of each results column.
extern unsigned short gResultsHeadings[8][64];
// Descriptive name: The title of the results screen.
extern unsigned short gResultsTitle[64];

// Descriptive names: the lines of the menu below the results (tResultsEntry::Id).
enum tResultsOption {
    RESULTS_CONTINUE,
    RESULTS_REPLAY,
    RESULTS_RESTART,
    RESULTS_QUIT,
    RESULTS_HI_SCORES,
    RESULTS_RESTART_NOW // no menu has this line
};

// A line of the results screens: a flag and its text.
struct tResultsEntry {
    // Descriptive name: fills in the line. Retail only has it inlined, in every place that fills one.
    void Set(int value, const unsigned short* text)
    {
        Id = value;
        Text = text;
    }

    // Descriptive name: the number of the menu entry.
    /* 0x00 */ int Id;
    // Descriptive name: its text.
    /* 0x04 */ const unsigned short* Text;
};

class cResultsOverlay : public virtual cBackdropOverlay {
public:
    cResultsOverlay();
    virtual ~cResultsOverlay() {}
    // Descriptive name: Sets where the rows of the results table start and the space between them.
    void setRowLayout(float x, float spacing);
    // Descriptive name: Draws the backdrop and the header of the results table.
    void drawHeader(float x);
    // Descriptive name: draws the line between the two columns of the results.
    void drawColumnDivider();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Empties the results table.
    void clear();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();

    /* 0x00 */ // pointer to the virtual base cBackdropOverlay
    // Descriptive name: the number of rows in the table.
    /* 0x04 */ int NumRows;
    // Descriptive name: the number of columns in the table.
    /* 0x08 */ int NumColumns;
    /* 0x0C */ tResultsEntry Entries[5];
    // Descriptive name: the number of menu entries below the table.
    /* 0x34 */ int NumEntries;
    // Descriptive name: the selected menu entry.
    /* 0x38 */ int SelectedEntry;
    // Descriptive name: whether what blinks is bright now.
    /* 0x3C */ int BlinkOn;
    // Descriptive name: the frames since the blinking started over.
    /* 0x40 */ int BlinkTicks;
    /* 0x44 */ int Unknown44;
    // Descriptive name: whether the title is drawn smaller.
    /* 0x48 */ int SmallTitle;
    // Descriptive name: whether the first heading is at the right of its column.
    /* 0x4C */ int FirstHeadingRight;
    // Descriptive name: whether the third heading is drawn smaller.
    /* 0x50 */ bool SmallThirdHeading;
    // Inline members, declared in the reverse of their retail address order.
    // Descriptive name: returns the height of a row of the results.
    float getRowHeight(int index) const { return gResultsRowPositions[index + 1] - gResultsRowPositions[index]; }
    // Descriptive name: sets the height of a row of the results, by the place of the next one.
    void setRowHeight(int index, float delta) { gResultsRowPositions[index + 1] = gResultsRowPositions[index] + delta; }
    // Descriptive name: Returns the x position of a column.
    float getColumnX(int index) const { return gResultsColumnPositions[index]; }
    // Descriptive name: Sets the x position of a column.
    void setColumnX(int index, float value) { gResultsColumnPositions[index] = value; }
    // Descriptive name: Returns the distance from a column to the next one.
    float getColumnWidth(int index) const { return gResultsColumnPositions[index + 1] - gResultsColumnPositions[index]; }
    // Descriptive name: Sets the width of a column by placing the next one.
    void setColumnWidth(int index, float delta) { gResultsColumnPositions[index + 1] = gResultsColumnPositions[index] + delta; }
    // Descriptive name: Returns the alignment of a column.
    tResultsAlign getColumnAlign(int index) const { return gResultsColumnAlign[index]; }
    // Descriptive name: Sets the alignment of a column.
    void setColumnAlign(int index, tResultsAlign value) { gResultsColumnAlign[index] = value; }
    // Descriptive name: Returns the title of the results screen.
    const unsigned short* getTitle() const { return gResultsTitle; }
    // Descriptive name: Returns the title of the results screen.
    unsigned short* getTitle() { return gResultsTitle; }
    // Descriptive name: Sets the title of the results screen.
    void setTitle(const char* text) { widenText(gResultsTitle, text); }
    // Descriptive name: Sets the title of the results screen.
    void setTitle(const unsigned short* text) { copyText(gResultsTitle, text); }
    // Descriptive name: Returns the header text of a column.
    const unsigned short* getColumnHeader(int index) const { return gResultsHeadings[index]; }
    // Descriptive name: Returns the header text of a column.
    unsigned short* getColumnHeader(int index) { return gResultsHeadings[index]; }
    // Descriptive name: Sets the header text of a column.
    void setColumnHeader(int index, const char* text) { widenText(gResultsHeadings[index], text); }
    // Descriptive name: Sets the header text of a column.
    void setColumnHeader(int index, const unsigned short* text) { copyText(gResultsHeadings[index], text); }
    // Descriptive name: Returns the text of a cell of the results table.
    const unsigned short* getColumnText(int group, int index) const { return gResultsText[group][index]; }
    // Descriptive name: Returns the text of a cell of the results table.
    unsigned short* getColumnText(int group, int index) { return gResultsText[group][index]; }
    // Descriptive name: Copies a text into a cell of the results table.
    void setColumnText(int group, int index, const char* text) { widenText(gResultsText[group][index], text); }
    // Descriptive name: Copies a text into a cell of the results table.
    void setColumnText(int group, int index, const unsigned short* text)
    {
        copyText(gResultsText[group][index], text);
    }
    // These four format a number into a text of the table. Retail has their strings once for every file that includes the
    // header (ui/hudoverlay and sound/ssxSpeech too). In the build made of retail's asm those copies are in the data
    // already, so the bodies are left out there.
#ifdef SKIP_ASM
    // Descriptive name: Writes a number into a cell of the results table.
    void setColumnText(int group, int index, int value)
    {
        usprintf(gResultsText[group][index], "%d", value);
    }
    // Descriptive name: Writes a number and a suffix into a cell of the results table.
    void setColumnText(int group, int index, int value, const char* suffix)
    {
        usprintf(gResultsText[group][index], "%d%s", value, suffix);
    }
    // Descriptive name: Writes a number into a cell of the results table.
    void setColumnText(int group, int index, float value)
    {
        usprintf(gResultsText[group][index], "%f", value);
    }
    // Descriptive name: Writes a number and a suffix into a cell of the results table.
    void setColumnText(int group, int index, const char* suffix, float value)
    {
        usprintf(gResultsText[group][index], "%f%s", value, suffix);
    }
#else
    void setColumnText(int group, int index, int value);
    void setColumnText(int group, int index, int value, const char* suffix);
    void setColumnText(int group, int index, float value);
    void setColumnText(int group, int index, const char* suffix, float value);
#endif
};

// The overlays derived from cResultsOverlay (RTTI names; the type-info functions call cResultsOverlay's).

// Descriptive name: The x of the marker of each place.
extern const float kPlaceMarkerPositions[];
// Descriptive name: The picture of each medal on the race results screen.
extern const int kMedalPictures[3];

// The results of a race: it is a results screen and a memory card screen at once. The backdrop is at 0x10C, the
// cSaveOverlay part at 0x454, the cResultsOverlay part at 0x88C.
class cRaceResultsOverlay : public virtual cSaveOverlay, public virtual cResultsOverlay {
public:
    cRaceResultsOverlay();
    virtual ~cRaceResultsOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the race results overlay, else 0.
    virtual cRaceResultsOverlay* getRaceResultsOverlay() { return this; }
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    // Descriptive name: called when a write failed; the replay overlay frees its buffers.
    virtual void callbackWriteFailed() {}
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: the results page of a circuit's race.
    void setupCircuitRaceResults();
    // Descriptive name: the results page of a single race.
    void setupRaceResults();
    // Descriptive name: the results page of a timed race.
    void setupTimedRaceResults();
    // Descriptive name: the results page of a showoff.
    void setupShowoffResults();
    // Descriptive name: writes a rider's figures in a showoff, returns the number of columns.
    int setShowoffStats(tResultsRider* rider);
    // Descriptive name: writes a rider's figures in a freeride, returns the number of columns.
    int setFreerideStats(tResultsRider* rider, int line);
    // Descriptive name: writes the title and the name of a rider's best trick; align is 0 for left, 2 for right.
    void drawBestTrick(tResultsRider* rider, float x, float y, float width, float height, int align);
    // Descriptive name: the results page of a freeride.
    void setupFreerideResults();
    // Descriptive name: the results page of a lesson.
    void setupLessonResults();
    // Descriptive name: sets the text for the medal the rider has now against the one before the race.
    void setMedalText();

    /* 0x00 */ // pointers to the virtual bases cResultsOverlay and cSaveOverlay
    // Descriptive name: whether the last race of the world circuit is done.
    /* 0x08 */ int CircuitRacesDone;
    // Descriptive name: whether the last showoff of the world circuit is done.
    /* 0x0C */ int CircuitShowoffsDone;
    // Descriptive name: the number of lines the menu has once it can be used.
    /* 0x10 */ int NumUsableEntries;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    // Descriptive name: the medal won, 0 for gold to 2 for bronze, 3 for none.
    /* 0x1C */ int Medal;
    // Descriptive name: the text below the table.
    /* 0x20 */ unsigned short Message[0x50];
    /* 0xC0 */ int UnknownC0;
    // Descriptive name: whether the first three rows have a medal beside them.
    /* 0xC4 */ int ShowsMedalList;
    // Descriptive name: whether the results are a showoff's.
    /* 0xC8 */ bool IsShowoff;
    /* 0xCC */ int UnknownCC;
    // Descriptive name: the slots of the players with the most points.
    /* 0xD0 */ int Winners[4];
    /* 0xE0 */ char UnknownE0[8];
    // Descriptive name: how many players have the most points, 0 if all of them do.
    /* 0xE8 */ int NumWinners;
    /* 0xEC */ char UnknownEC[0x20];
};

// Size 0x39C.
class cViewHiScoresOverlay : public cResultsOverlay {
public:
    cViewHiScoresOverlay();
    virtual ~cViewHiScoresOverlay() {}
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
};

// Descriptive name: The frame of the results screen's animation, 0 to 30.
extern float gResultsAnimFrame;
// Descriptive name: The width of a character's cell in the name entry.
extern float kNameEntryCellWidth;
// Descriptive name: The height of a character's cell in the name entry.
extern float kNameEntryCellHeight;
// Descriptive name: The y of the name entry's first row.
extern float kNameEntryTop;

// The entry of a new record. The backdrop is at 0x118.
class cHiScoreRecordOverlay : public cResultsOverlay {
public:
    cHiScoreRecordOverlay();
    virtual ~cHiScoreRecordOverlay() {}
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: shows the next of the new records.
    bool showNextRecord();

    // Descriptive name: the height of the row in which the name is typed.
    /* 0x054 */ float NameY;
    // Descriptive name: The row of the selected character.
    /* 0x058 */ int CursorRow;
    // Descriptive name: The column of the selected character.
    /* 0x05C */ int CursorColumn;
    // Descriptive name: The length of the name typed.
    /* 0x060 */ int NameLength;
    // Descriptive name: The name typed.
    /* 0x064 */ char Name[0xC];
    /* 0x070 */ unsigned short Unknown070[0x50];
    // Descriptive name: the index of the next beaten record.
    /* 0x110 */ int NextRecord;
    // Descriptive name: Whether the next character replaces the name.
    /* 0x114 */ bool ReplaceName;
};

// Descriptive name: The text id of the next race screen for each heat.
extern const int kNextRaceTexts[3];
// Descriptive name: The pictures of the medals on the next race screen.
extern const int kNextRaceMedalPictures[3];

// What the next race needs. The backdrop is at 0x258.
class cNextRaceOverlay : public cResultsOverlay {
public:
    cNextRaceOverlay();
    virtual ~cNextRaceOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the next race overlay, else 0.
    virtual cNextRaceOverlay* getNextRaceOverlay() { return this; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: the page before a race.
    void setupNextRace();
    // Descriptive name: the page before a showoff.
    void setupNextShowoff();
    // Descriptive name: the page before a timed race.
    void setupNextTimedRace();

    // Descriptive name: the text with the most points on the course so far.
    /* 0x054 */ unsigned short PointsToBeat[0x60];
    // Descriptive name: the text that says what to do in the race.
    /* 0x114 */ const unsigned short* Goal;
    // Descriptive name: the texts with the points for each medal.
    /* 0x118 */ unsigned short MedalPoints[3][32];
    // Descriptive name: whether the medals and their points are shown.
    /* 0x1D8 */ bool ShowsMedals;
    // Descriptive name: the x of the three pictures that explain the multipliers.
    /* 0x1DC */ float LegendX;
    // Descriptive name: the best time on the course as text.
    /* 0x1E0 */ unsigned short TimeToBeat[20];
    // Descriptive name: the name of the player with the best time.
    /* 0x208 */ unsigned short RecordPlayer[20];
    // Descriptive name: the name of the rider the best time was made with.
    /* 0x230 */ unsigned short RecordRider[20];
};

// Size 0x39C.
class cHelpRaceOverlay : public cResultsOverlay {
public:
    cHelpRaceOverlay();
    virtual ~cHelpRaceOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the race help overlay, else 0.
    virtual cHelpRaceOverlay* getHelpRaceOverlay() { return this; }
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
};

// What the players unlocked in the race. The backdrop is at 0x268.
class cUnlockedOverlay : public cResultsOverlay {
public:
    cUnlockedOverlay();
    virtual ~cUnlockedOverlay() {}
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: adds a line for what a player has unlocked.
    void addUnlockLine(int kind, int slot);

    // Descriptive name: How many of each kind each player slot unlocked.
    /* 0x054 */ int UnlockCounts[4][10];
    // Descriptive name: The last unlocked thing of each kind, by player slot.
    /* 0x0F4 */ int LastUnlocks[4][10];
    // Descriptive name: Whether each player slot unlocked something.
    /* 0x194 */ bool HasUnlocks[4];
    // Descriptive name: The number of text lines filled in, so the next one's index.
    /* 0x1A4 */ int NumLines;
    // Descriptive name: whether the last race of the world circuit is done now.
    /* 0x1A8 */ int CircuitRacesDone;
    // Descriptive name: whether the last showoff of the world circuit is done now.
    /* 0x1AC */ int CircuitShowoffsDone;
    // Descriptive name: the names of the players who unlocked something.
    /* 0x1B0 */ const char* PlayerNames[4];
    // Descriptive name: the names of the riders who got an outfit or a board.
    /* 0x1C0 */ const char* RiderNames[4];
    // Descriptive name: The picture of each kind.
    /* 0x1D0 */ int KindPictures[10];
    // Descriptive name: The picture of each line, -1 for none.
    /* 0x1F8 */ int LinePictures[28];
};

#endif /* UI_RESULTSOVERLAY_H */
