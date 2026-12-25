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
class cGraphicsMan;
union tControlCmd;
struct tCollideInfo;
struct tCharModel;

// Brings in all of the riders: their animations, model, motions and controls, and the AI manager with its states.

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "animation/bdrload.h"
#include "animation/boardermodel.h"
#include "visualfx/transitionman.h"
#include "ai/boarderstate.h"
#include "ai/trickname.h"
#include "ai/aistate.h"
#include "ai/aistatehandler.h"
#include "ai/riderscore.h"
#include "main/raceopening.h"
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
class tSequenceAnim;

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

// Descriptive name: forgets the rider's sprays, trails and streamers.
void resetHandlerEffects(cBoarderHandler* rider);
// Descriptive name: the camera of a view, 0 if there is no such view.
cBxCamera* getCamera(int id);
// Descriptive name: starts the race again: views, replay, lesson, riders.
void restartRace(cGame* game);

// Descriptive name: What a race has to load: animations, sounds and views.
extern tRaceLoadList gRaceLoadList;

#include "ai/aimanager.h"

#endif /* AI_AI_H */
