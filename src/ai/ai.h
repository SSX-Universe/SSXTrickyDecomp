#ifndef AI_AI_H
#define AI_AI_H

#include "math/vector.h"
#include "realmem.h"
#include "ai/animbank.h"
#include "path/pathsys.h"
#include "ai/skelsequence.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"

class cDebugMenu;
class cPlayerShadow;
struct tARGB;
class cPS2GraphicsMan;
union tComputerInput;
struct tAIUnknownWipeOut;
struct tCharModel;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "_Unknown/tu_00201B50.h"
#include "_Unknown/tu_00203E98.h"
#include "_Unknown/tu_001FECC8.h"
#include "ai/boarderstate.h"
#include "ai/trickname.h"
#include "ai/aistate.h"
#include "ai/aistatehandler.h"
#include "ai/riderscore.h"
#include "_Unknown/tu_00168360.h"
#include "intersect/worldboarder.h"

class cAI;
class cPostAI;
class cPreAI;
class cVideoStreamMan;
class cParticleMan;
class cLessonMan;
class cAIWorld;
class cComputer;
class cPlayer;
class cInput;
union tComputerInput; // defined in ai/boarderstate.h or ai/computer.cpp
class cUnknownTextTable;
class tSequenceAnim;

// What the application global holds at 0x730 (unnamed): the running game. Only the pointers the AI follows.
class cBoarder;
class tRosterEntry;
#include "replay/replay.h"

class cBxCamera; // camera/bxcamera.h
class cBoarderHandler;

#include "ai/boardermodel.h"
#include "ai/boarderanim.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"

#include "main/game.h"

// Unnamed functions of the game's own code the AI calls.
// Descriptive name: forgets the rider's sprays, trails and streamers.
void resetHandlerEffects(cBoarderHandler* object);
// Descriptive name: the camera of a view, 0 if there is no such view.
cBxCamera* getCamera(int id);
// Descriptive name: starts the race again: views, replay, lesson, riders.
void restartRace(cGame* game);

// Unnamed globals the AI code reads.
void debug_printf(const char* format, ...); // the game's own printf
// Descriptive name: What a race has to load: animations, sounds and views.
extern tRaceLoadList gRaceLoadList;
// A record of the table at 0x332F28 (0x1C bytes).
// Descriptive name: A course's fixed data: its name and its files.
class tVenueRecord {
public:
    /* 0x00 */ int Unknown00; // the id cModelNameList finds the model by
    /* 0x04 */ const char* Unknown04; // the name the venue screen shows
    /* 0x08 */ const char* Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ const char* Unknown10; // a string read by setTitleString
    /* 0x14 */ const char* Unknown14; // the model's file name
    /* 0x18 */ int Unknown18;
};
// Descriptive name: One record per venue, indexed by tVenue.
extern tVenueRecord gVenueRecords[];

#include "ai/aimanager.h"

#endif /* AI_AI_H */
