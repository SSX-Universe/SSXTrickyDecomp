// Descriptive file name (the real one isn't known).
#include "common.h"
#include "object/objunknown346488.h"
#include "ai/boardercache.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "sound/bxaudio.h"
#include "main/lessonman.h"
#include "camera/camera.h"
#include "object/splinepathnode.h"
#include "object/animobject.h"
#include "sound/ssxSpeech.h"
#include "bx/bxutil.h"
#include "ai/ai.h"
#include "camera/bxcamera.h"
#include "realmem.h"
#include "string.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

// The STL's construct. The match needs the throw().
inline void* operator new(unsigned int, void* place) throw() { return place; }

// Descriptive names, for the next two: the replay keeps the sphere tree as its place in the course's table.
inline void makeRelative(tIntersectInfo& hit)
{
    hit.SphTree = reinterpret_cast<bxSphereTree*>(reinterpret_cast<int>(hit.SphTree) -
                                                  reinterpret_cast<int>(gCourseData.SphereTrees));
}

inline void makeAbsolute(tIntersectInfo& hit)
{
    hit.SphTree = reinterpret_cast<bxSphereTree*>(reinterpret_cast<int>(gCourseData.SphereTrees) +
                                                  reinterpret_cast<int>(hit.SphTree));
}

inline void cScriptNodeState::write(cBxReplayFrame* frame)
{
    makeRelative(End);
    StateSize = sizeof(cScriptNodeState);
    StateMarker = kStateMarker_ScriptNode;
    frame->write(reinterpret_cast<const char*>(this), sizeof(cScriptNodeState));
    makeAbsolute(End);
}

inline void cScriptNodeState::read(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(cScriptNodeState));
    makeAbsolute(End);
}

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiiPvP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const int script, void* instance, cBoarder* rider,
                         const tCollideInfo* start, const tIntersectInfo* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    setRider(rider, start, end);
    Instance = static_cast<tInstanceRecord*>(instance);
    Script = getWScriptScript(&gCourseData, script);
    CommandOffset = 0;
    Delay = 0.0f;
    CommandIndex = 0;
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiPCcP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const char* name, cBoarder* rider, const tCollideInfo* start,
                         const tIntersectInfo* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    setRider(rider, start, end);
    Script = getNamedScript(&gCourseData, findNamedScript(&gCourseData, name));
    CommandOffset = 0;
    Delay = 0.0f;
    CommandIndex = 0;
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", setRider__11cScriptNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
// Keeps the rider and a copy of the hit that started the script; a missing part is cleared.
void cScriptNode::setRider(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    Rider = rider;
    HasStart = 0;
    HasEnd = 0;
    if (start) {
        MEM_copy(&Start, start, sizeof(Start));
        HasStart = 1;
    } else {
        MEM_fill(&Start, 0, sizeof(Start));
    }
    if (end) {
        MEM_copy(&End, end, sizeof(End));
        HasEnd = 1;
    } else {
        MEM_fill(&End, 0, sizeof(End));
    }
}
#endif

INCLUDE_ASM("object/scriptnode", restartScript__FPCc);
#ifdef SKIP_ASM
// Starts the script of this name, ending any node that already plays it.
void restartScript(const char* name)
{
    int script = findNamedScript(&gCourseData, name);
    if (script >= 0) {
        stopScript(script);
        new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, name, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", stopScript__FPCc);
#ifdef SKIP_ASM
void stopScript(const char* name)
{
    int script = findNamedScript(&gCourseData, name);
    if (script >= 0) {
        stopScript(script);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", stopScript__Fi);
#ifdef SKIP_ASM
void stopScript(int script)
{
    tScriptData* wanted = getNamedScript(&gCourseData, script);
    if (wanted) {
        cBxObjNode* node = gBucketMan.first(kBucket_Objects);
        while (node) {
            cBxTypeObjNode* typed = static_cast<cBxTypeObjNode*>(node);
            if (isNodeType(typed, ATYPE_SCRIPT)) {
                cScriptNode* scriptNode = static_cast<cScriptNode*>(typed);
                if (scriptNode->Script == wanted) {
                    delete scriptNode;
                    return;
                }
            }
            node = gBucketMan.next(node, kBucket_Objects);
        }
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiiP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const int script, cBoarder* rider, const tCollideInfo* start,
                         const tIntersectInfo* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    setRider(rider, start, end);
    Instance = 0;
    Script = getNamedScript(&gCourseData, script);
    CommandOffset = 0;
    Delay = 0.0f;
    CommandIndex = 0;
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", _$_11cScriptNode);
#ifdef SKIP_ASM
cScriptNode::~cScriptNode()
{
}
#endif

INCLUDE_ASM("object/scriptnode", update__11cScriptNode);
#ifdef SKIP_ASM
void cScriptNode::update()
{
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", onInstanceCollide__FP15tInstanceRecordP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
// Starts the collision script of an instance, or tells the node that drives it about the collision.
void onInstanceCollide(tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    if (inst->m_pActiveNode == 0 || inst->m_pActiveNode->isIdle()) {
        int script = getWScriptHeaderId(&gCourseData, inst, kInstanceScript_OnCollide);
        if (script != -1) {
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, inst, rider, start, end);
        }
    } else {
        inst->m_pActiveNode->onCollide(rider, start, end);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", runCommands__11cScriptNode);
#ifdef SKIP_ASM
// Counts the delay down, then runs the script's commands until one has to wait or the script ends; then deletes the node.
void cScriptNode::runCommands()
{
    if (Delay > 0.0f) {
        Delay -= 1.0f / 60.0f;
        if (Delay >= 0.0f) {
            return;
        }
        Delay = 0.0f;
    }
    if (Script == 0 || !(CommandIndex < Script->NumCommands)) {
        delete this;
        return;
    }
    while (CommandIndex < Script->NumCommands) {
        int result = runCommand();
        if (result == 0) {
            CommandOffset += reinterpret_cast<tScriptCommand*>(Script->Commands + CommandOffset)->Size;
            CommandIndex++;
            break;
        }
        if (result == -1) {
            delete this;
            return;
        }
        CommandOffset += reinterpret_cast<tScriptCommand*>(Script->Commands + CommandOffset)->Size;
        CommandIndex++;
    }
    if (CommandIndex < Script->NumCommands) {
        return;
    }
    delete this;
}
#endif

INCLUDE_RODATA("object/scriptnode", D_0036B600);

INCLUDE_ASM("object/scriptnode", runCommand__11cScriptNode);
#ifdef SKIP_ASM
// Runs the current command. Returns 1 to go on with the next one, 0 to wait and -1 to end the script.
int cScriptNode::runCommand()
{
    tScriptArgCommand* command = reinterpret_cast<tScriptArgCommand*>(Script->Commands + CommandOffset);
    switch (command->Type) {
    case kScript_MakeNode:
        makeNode(command);
        break;
    case kScript_MakeCamera:
        makeCamera(reinterpret_cast<tMakeCameraData*>(command));
        break;
    case kScript_MakeEffect:
        makeEffect(command);
        break;
    case kScript_Signal:
        if (Instance == 0) {
            break;
        }
        // falls through
    case kScript_SignalUnchecked: {
        cControllerNode* node = Instance->m_pActiveNode;
        if (node) {
            node->signal(command->Args[0].Integer, command->Args[1].Real);
        }
        break;
    }
    case kScript_Expire:
        if (Instance) {
            cControllerNode* node = Instance->m_pActiveNode;
            if (node) {
                if (command->Args[0].Integer == 0) {
                    node->expire(false);
                } else if (command->Args[0].Integer == 1) {
                    node->expire(true);
                }
            }
        }
        return 1;
    case kScript_LoseFocus:
        if (Instance) {
            cControllerNode* node = Instance->m_pActiveNode;
            if (node && command->Args[0].Integer == 0) {
                node->loseFocus();
            }
        }
        break;
    case kScript_Wait:
        Delay = command->Args[0].Real;
        return 0;
    case kScript_Check:
        switch (command->Args[0].Integer) {
        case kScriptCheck_IsPlayer:
            if (Rider->Driver == kDriver_Computer) {
                return -1;
            }
            break;
        case kScriptCheck_HasNoNode:
            if (Instance->m_pActiveNode) {
                return -1;
            }
            break;
        case kScriptCheck_Speed:
            if (Rider) {
                float speed = ~static_cast<t4Vector&>(Rider->Velocity);
                // Only the lower limit is turned from km/h into cm/s.
                if (command->Args[1].Integer == kScriptLimit_AtMost) {
                    if (speed > command->Args[2].Real) {
                        return -1;
                    }
                } else if (command->Args[1].Integer == kScriptLimit_AtLeast) {
                    if (speed < kph2cps(command->Args[2].Real)) {
                        return -1;
                    }
                }
            }
            break;
        case kScriptCheck_Random:
            if (command->Args[1].Integer == kScriptLimit_AtMost) {
                if (AIfrand(0.0f, 1.0f) > command->Args[2].Real) {
                    return -1;
                }
            } else if (command->Args[1].Integer == kScriptLimit_AtLeast) {
                if (AIfrand(0.0f, 1.0f) < command->Args[2].Real) {
                    return -1;
                }
                return 1;
            }
            break;
        }
        break;
    case kScript_AddPoints:
        Rider->flagEventAddPoints(command->Args[0].Integer);
        break;
    case kScript_RunScriptOnOther: {
        tInstanceRecord* other = gCourseData.Resolver.RefMan.getInstance(command->Args[0].Integer);
        if (other) {
            const tCollideInfo* start = HasStart ? &Start : 0;
            const tIntersectInfo* end = HasEnd ? &End : 0;
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, command->Args[1].Integer, other, Rider, start, end);
        }
        break;
    }
    case kScript_PlaySound:
        gpBXAudio->WorldSound(Instance, command->Args[0].Integer);
        break;
    case kScript_ResetRider:
        Rider->IsResetFree = 1;
        Rider->resetToPath(kResetHeight);
        break;
    case kScript_TrickMultiplier:
        Rider->flagEventTrickMultiplier(command->Args[0].Real);
        break;
    case kScript_BoostPowerUp:
        Rider->addShowoffBoost(command->Args[0].Real);
        break;
    case kScript_TimeBonus:
        Rider->flagEventTimeBonus(command->Args[0].Real);
        break;
    case kScript_SpeedBoost:
        Rider->extendSpeedBoost(command->Args[0].Real);
        PlaySpeedBoost(gpBXAudio, Rider);
        break;
    case kScript_TrickBoost:
        Rider->extendTrickBoost(command->Args[0].Real);
        PlayTrickBoost(gpBXAudio, Rider);
        break;
    case kScript_RunScript:
        if (command->Args[0].Integer >= 0) {
            const tCollideInfo* start = HasStart ? &Start : 0;
            const tIntersectInfo* end = HasEnd ? &End : 0;
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, command->Args[0].Integer, Rider, start, end);
        }
        return 1;
    case kScript_ShakeCamera:
        if (Rider->getViewCamera()) {
            Rider->getViewCamera()->startShake(command->Args[1].Real, command->Args[0].Real);
        }
        break;
    case kScript_MoveRider: {
        tInstanceRecord* other = gCourseData.Resolver.RefMan.getInstance(command->Args[0].Integer);
        if (other) {
            Rider->putAtStart(other->m_fmTransform);
        }
        break;
    }
    case kScript_AddRail:
        cRailManNode::addRail(command->Args[0].Integer, command->Args[1].Integer);
        break;
    case kScript_RunScriptAlone:
        if (command->Args[0].Integer >= 0) {
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, command->Args[0].Integer, 0, 0, 0);
        }
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("object/scriptnode", makeNode__11cScriptNodeP17tScriptArgCommand);
#ifdef SKIP_ASM
// Makes the node a command asks for on the script's instance, in place of the one that drives it now.
void cScriptNode::makeNode(tScriptArgCommand* command)
{
    cControllerNode* node = Instance->m_pActiveNode;
    const tCollideInfo* start = HasStart ? &Start : 0;
    if (node) {
        if (node->ObjNodeType == ATYPE_DEAD) {
            return;
        }
        if (node->isIdle()) {
            if (node->isType(command->Args[0].Integer)) {
                node->wakeUp();
                return;
            }
        } else if (node->isType(command->Args[0].Integer)) {
            return;
        }
        if (command->Args[0].Integer == ATYPE_MESHANIM) {
            new (new ("cMeshAnim", MEMF_POOL | MEMF_MAYFAIL) char[sizeof(cMeshAnimNode)])
                cMeshAnimNode(kBucket_Objects, Instance, reinterpret_cast<tMakeMeshAnimData*>(command), start, node);
            delete node;
            return;
        }
        delete node;
    }
    switch (command->Args[0].Integer) {
    case ATYPE_ROLLER:
        new ("Roller", MEMF_POOL)
            cRollerNode(kBucket_Objects, Instance, Rider, &Start, &End,
                        reinterpret_cast<tMakeRollerData*>(command));
        break;
    case ATYPE_DEBOUNCE:
        new ("Debounce", MEMF_POOL)
            cDebounceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeDebounceData*>(command));
        break;
    case ATYPE_ANIMOBJECT:
        new ("AnimObject", MEMF_POOL)
            cAnimObjectNode(kBucket_Objects, ATYPE_ANIMOBJECT, Instance, reinterpret_cast<tAnimObjectData*>(command),
                            reinterpret_cast<int>(start), 1);
        break;
    case ATYPE_ANIMDELTA:
        new ("AnimDelta", MEMF_POOL)
            cAnimDeltaNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case ATYPE_ANIMCOMBO:
        new ("AnimCombo", MEMF_POOL)
            cAnimComboNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case ATYPE_DEAD:
        makeDead(Instance, reinterpret_cast<tMakeDeadData*>(command));
        break;
    case ATYPE_COUNTER:
        new ("Counter", MEMF_POOL)
            cCounterNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCounterData*>(command));
        break;
    case ATYPE_BOOST:
        new ("Boost", MEMF_POOL)
            cBoostNode(kBucket_Objects, ATYPE_BOOST, Instance, reinterpret_cast<tMakeBoostData*>(command));
        break;
    case ATYPE_TIMER:
        new ("Timer", MEMF_POOL) cTimerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTimerData*>(command));
        break;
    case ATYPE_RAIL:
        new ("Rail", MEMF_POOL) cRailNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRailData*>(command));
        break;
    case ATYPE_UVSCROLL:
        new ("UVScroll", MEMF_POOL)
            cUVScrollNode(kBucket_Objects, ATYPE_UVSCROLL, Instance, reinterpret_cast<tMakeUVScrollData*>(command));
        break;
    case ATYPE_TEXFLIP:
        new ("TexFlip", MEMF_POOL)
            cTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTexFlipData*>(command));
        break;
    case ATYPE_UVSCROLLTEXFLIP:
        new ("UVScrollTexFlip", MEMF_POOL)
            cUVScrollTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeUVScrollTexFlipData*>(command));
        break;
    case ATYPE_FENCE:
        new ("Fence", MEMF_POOL)
            cFenceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFenceData*>(command), &Start);
        break;
    case ATYPE_FLAG:
        new ("Flag", MEMF_POOL) cFlagNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFlagData*>(command));
        break;
    case ATYPE_CRACKED:
        new ("Cracked", MEMF_POOL)
            cCrackedNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCrackedData*>(command), &Start);
        break;
    case ATYPE_LAPBOOST:
        new ("LapBoost", MEMF_POOL)
            cLapBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeLapBoostData*>(command));
        break;
    case ATYPE_RANDOMBOOST:
        new ("RandomBoost", MEMF_POOL)
            cRandomBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRandomBoostData*>(command));
        break;
    case ATYPE_CROWDBOX:
        new ("CrowdBox", MEMF_POOL)
            cCrowdBoxNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCrowdBoxData*>(command));
        break;
    case ATYPE_ZBOOST:
        new ("ZBoost", MEMF_POOL) cZBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeZBoostData*>(command));
        break;
    case ATYPE_ANIMTEXFLIP:
        new ("AnimTexFlip", MEMF_POOL)
            cAnimTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command),
                             reinterpret_cast<int>(start));
        break;
    case ATYPE_MESHANIM:
        new (new ("cMeshAnim", MEMF_POOL | MEMF_MAYFAIL) char[sizeof(cMeshAnimNode)])
            cMeshAnimNode(kBucket_Objects, Instance, reinterpret_cast<tMakeMeshAnimData*>(command), start, 0);
        break;
    case ATYPE_TRICKTRIGGER:
        if (Rider) {
            new ("TrickTrigger", MEMF_POOL)
                cTrickTriggerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTrickTriggerData*>(command),
                                  Rider);
        }
        break;
    case ATYPE_PARTICLE:
        new ("Particle", MEMF_POOL)
            cParticleNode(kBucket_Objects, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case ATYPE_MOVIE:
        new ("Movie", MEMF_POOL) cMovieNode(kBucket_Objects, Instance, reinterpret_cast<tMakeNodeData*>(command));
        break;
    case ATYPE_TUBEENDBOOST:
        new ("TubeEndBoost", MEMF_POOL)
            cTubeEndBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTubeEndBoostData*>(command));
        break;
    }
}
#endif

INCLUDE_ASM("object/scriptnode", makeCamera__11cScriptNodeP15tMakeCameraData);
#ifdef SKIP_ASM
void cScriptNode::makeCamera(tMakeCameraData* data)
{
    new ("Camera", MEMF_POOL) cCameraNode(kBucket_Objects, data);
}
#endif

INCLUDE_ASM("object/scriptnode", makeEffect__11cScriptNodeP17tScriptArgCommand);
#ifdef SKIP_ASM
// Makes the emitter or the spline path a command asks for.
void cScriptNode::makeEffect(tScriptArgCommand* command)
{
    if (Instance && Instance->m_pActiveNode && Instance->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
        return;
    }
    switch (command->Args[0].Integer) {
    case kScriptEffect_Emitter:
        new (new ("Emitter", MEMF_POOL | MEMF_MAYFAIL) char[sizeof(cEmitterNode)])
            cEmitterNode(kBucket_Emitters, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case kScriptEffect_CollideEmitter:
        if (canAddEmitter(Rider)) {
            new (new ("CollideEmitter", MEMF_POOL | MEMF_MAYFAIL) char[sizeof(cCollideEmitterNode)])
                cCollideEmitterNode(kBucket_Emitters, Instance, Rider, &Start,
                                    reinterpret_cast<tMakeParticleData*>(command));
        }
        break;
    case kScriptEffect_SplinePath:
        if (command->Args[1].Integer != -1) {
            new ("SplinePath", MEMF_POOL)
                cSplinePathNode(kBucket_Objects, Instance, reinterpret_cast<tSplinePathData*>(command));
        }
        break;
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, cBxReplayFrame* frame) : cBxSortObjNode(bucket, frame)
{
    read(frame);
    int saved[2];
    frame->read(reinterpret_cast<char*>(saved), sizeof(saved));
    Script = reinterpret_cast<tScriptData*>(reinterpret_cast<int>(gCourseData.Scripts) + saved[1]);
    if (saved[0] == -1) {
        Rider = 0;
    } else {
        Rider = cAppMan::TheAppMan->Game->AI->Boarders[saved[0]];
    }
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(frame, frame));
}
#endif

INCLUDE_ASM("object/scriptnode", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the state block, then the rider's index, the script's place in the table and the instance.
void cScriptNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxSortObjNode::writeToReplayFrame(frame);
    write(frame);
    int saved[2];
    saved[1] = reinterpret_cast<int>(Script) - reinterpret_cast<int>(gCourseData.Scripts);
    if (Rider) {
        saved[0] = Rider->AIIndex;
    } else {
        saved[0] = -1;
    }
    frame->write(reinterpret_cast<const char*>(saved), sizeof(saved));
    writeReplayInstance(frame, Instance, frame);
}
#endif

INCLUDE_ASM("object/scriptnode", _GLOBAL_$I$__11cScriptNodeiiPvP8cBoarderPC12tCollideInfoPC14tIntersectInfo);

INCLUDE_ASM("object/scriptnode", startScript__11cScriptNodeiPv);

INCLUDE_ASM("object/scriptnode", getRider__11cScriptNode);

INCLUDE_RODATA("object/scriptnode", _vt$11cScriptNode);

INCLUDE_ASM("object/scriptnode", __tf11cScriptNode);

INCLUDE_RODATA("object/scriptnode", D_0036C0A0);

INCLUDE_ASM("object/scriptnode", __tf16cScriptNodeState);

INCLUDE_ASM("object/scriptnode", func_0013D680);
