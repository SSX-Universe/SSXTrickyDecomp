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

// The STL's: throw() gives retail's null test.
inline void* operator new(unsigned int, void* place) throw() { return place; }

// A pose's pointer is saved relative to its table (descriptive names).
inline void makeRelative(tScriptPose& pose)
{
    pose.Unknown30 = reinterpret_cast<void*>(reinterpret_cast<int>(pose.Unknown30) -
                                             reinterpret_cast<int>(gCourseData.SphereTrees));
}
inline void makeAbsolute(tScriptPose& pose)
{
    pose.Unknown30 = reinterpret_cast<void*>(reinterpret_cast<int>(gCourseData.SphereTrees) +
                                             reinterpret_cast<int>(pose.Unknown30));
}

inline void cScriptNodeState::write(cBxReplayFrame* data)
{
    makeRelative(End);
    StateSize = sizeof(cScriptNodeState);
    StateMarker = 0xDEADBF01;
    data->write(reinterpret_cast<const char*>(this), sizeof(cScriptNodeState));
    makeAbsolute(End);
}

inline void cScriptNodeState::read(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), sizeof(cScriptNodeState));
    makeAbsolute(End);
}

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const int script, void* unknown, tScriptRider* rider,
                         const tScriptPose* start, const tScriptPose* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    setRider(rider, start, end);
    Instance = static_cast<tInstanceRecord*>(unknown);
    Script = getWScriptScript(&gCourseData, script);
    Unknown3C = 0;
    Unknown40 = 0.0f;
    Unknown38 = 0;
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiPCcP12tScriptRiderPC11tScriptPoseT4);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const char* name, tScriptRider* rider, const tScriptPose* start,
                         const tScriptPose* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    setRider(rider, start, end);
    Script = getNamedScript(&gCourseData, findNamedScript(&gCourseData, name));
    Unknown3C = 0;
    Unknown40 = 0.0f;
    Unknown38 = 0;
    runCommands();
}
#endif

INCLUDE_ASM("object/scriptnode", setRider__11cScriptNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Keeps the rider and copies of the poses the script starts from and ends at; a missing pose is cleared.
void cScriptNode::setRider(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    Rider = rider;
    Flag0D0 = 0;
    Flag0D4 = 0;
    if (start) {
        MEM_copy(&Start, start, sizeof(Start));
        Flag0D0 = 1;
    } else {
        MEM_fill(&Start, 0, sizeof(Start));
    }
    if (end) {
        MEM_copy(&End, end, sizeof(End));
        Flag0D4 = 1;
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
        new ("Script", 0x40000000) cScriptNode(kBucket_Objects, name, 0, 0, 0);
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
    tScriptData* data = getNamedScript(&gCourseData, script);
    if (data) {
        cBxObjNode* node = gBucketMan.first(kBucket_Objects);
        while (node) {
            cBxTypeObjNode* typed = static_cast<cBxTypeObjNode*>(node);
            if (isNodeType(typed, ATYPE_SCRIPT)) {
                cScriptNode* scriptNode = static_cast<cScriptNode*>(typed);
                if (scriptNode->Script == data) {
                    delete scriptNode;
                    return;
                }
            }
            node = gBucketMan.next(node, kBucket_Objects);
        }
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiiP12tScriptRiderPC11tScriptPoseT4);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const int script, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
    : cBxSortObjNode(bucket, ATYPE_SCRIPT)
{
    setRider(rider, start, end);
    Instance = 0;
    Script = getNamedScript(&gCourseData, script);
    Unknown3C = 0;
    Unknown40 = 0.0f;
    Unknown38 = 0;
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

INCLUDE_ASM("object/scriptnode", onInstanceCollide__FP15tInstanceRecordP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Starts the collision script of an instance, or tells the node that drives it about the collision.
void onInstanceCollide(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (inst->m_pActiveNode == 0 || inst->m_pActiveNode->func_0013B7D0()) {
        int script = getWScriptHeaderId(&gCourseData, inst, 1);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, script, inst, rider, start, end);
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
    if (Unknown40 > 0.0f) {
        Unknown40 = Unknown40 - 1.0f / 60.0f;
        if (Unknown40 >= 0.0f) {
            return;
        }
        Unknown40 = 0.0f;
    }
    if (Script == 0 || !(Unknown38 < Script->NumCommands)) {
        delete this;
        return;
    }
    while (Unknown38 < Script->NumCommands) {
        int result = runCommand();
        if (result == 0) {
            Unknown3C += reinterpret_cast<tScriptCommand*>(Script->Commands + Unknown3C)->Size;
            Unknown38++;
            break;
        }
        if (result == -1) {
            delete this;
            return;
        }
        Unknown3C += reinterpret_cast<tScriptCommand*>(Script->Commands + Unknown3C)->Size;
        Unknown38++;
    }
    if (Unknown38 < Script->NumCommands) {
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
    tScriptArgCommand* command = reinterpret_cast<tScriptArgCommand*>(Script->Commands + Unknown3C);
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
    case 9: {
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
        Unknown40 = command->Args[0].Real;
        return 0;
    case kScript_Check:
        switch (command->Args[0].Integer) {
        case kScriptCheck_IsPlayer:
            if (reinterpret_cast<cBoarder*>(Rider)->Driver == kDriver_Computer) {
                return -1;
            }
            break;
        case kScriptCheck_IsIdle:
            if (Instance->m_pActiveNode) {
                return -1;
            }
            break;
        case kScriptCheck_Speed:
            if (Rider) {
                float speed = ~static_cast<t4Vector&>(reinterpret_cast<cBoarder*>(Rider)->Velocity);
                if (command->Args[1].Integer == 0) {
                    if (speed > command->Args[2].Real) {
                        return -1;
                    }
                } else if (command->Args[1].Integer == 1) {
                    if (speed < command->Args[2].Real * 27.777777f) {
                        return -1;
                    }
                }
            }
            break;
        case kScriptCheck_Random:
            if (command->Args[1].Integer == 0) {
                if (AIfrand(0.0f, 1.0f) > command->Args[2].Real) {
                    return -1;
                }
            } else if (command->Args[1].Integer == 1) {
                if (AIfrand(0.0f, 1.0f) < command->Args[2].Real) {
                    return -1;
                }
                return 1;
            }
            break;
        }
        break;
    case kScript_AddPoints:
        reinterpret_cast<cBoarder*>(Rider)->flagEventAddPoints(command->Args[0].Integer);
        break;
    case kScript_RunScriptOnOther: {
        cAIUnknownRefItem* other = gCourseData.Resolver.RefMan.getInstance(command->Args[0].Integer);
        if (other) {
            const tScriptPose* start = Flag0D0 ? &Start : 0;
            const tScriptPose* end = Flag0D4 ? &End : 0;
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, command->Args[1].Integer, other, Rider, start, end);
        }
        break;
    }
    case kScript_PlaySound:
        gpBXAudio->WorldSound(Instance, command->Args[0].Integer);
        break;
    case kScript_ResetRider:
        reinterpret_cast<cBoarder*>(Rider)->Unknown304 = 1;
        reinterpret_cast<cBoarder*>(Rider)->resetToPath(101.460693f);
        break;
    case kScript_TrickMultiplier:
        reinterpret_cast<cBoarder*>(Rider)->flagEventTrickMultiplier(command->Args[0].Real);
        break;
    case kScript_BoostPowerUp:
        reinterpret_cast<cBoarder*>(Rider)->func_0011E958(command->Args[0].Real);
        break;
    case kScript_TimeBonus:
        reinterpret_cast<cBoarder*>(Rider)->flagEventTimeBonus(command->Args[0].Real);
        break;
    case kScript_SpeedBoost:
        reinterpret_cast<cBoarder*>(Rider)->limitSpeedBoost(command->Args[0].Real);
        PlaySpeedBoost(gpBXAudio, reinterpret_cast<cBoarder*>(Rider));
        break;
    case 18:
        reinterpret_cast<cBoarder*>(Rider)->func_0011E930(command->Args[0].Real);
        func_00234308(gpBXAudio, reinterpret_cast<cBoarder*>(Rider));
        break;
    case kScript_RunScript:
        if (command->Args[0].Integer >= 0) {
            const tScriptPose* start = Flag0D0 ? &Start : 0;
            const tScriptPose* end = Flag0D4 ? &End : 0;
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, command->Args[0].Integer, Rider, start, end);
        }
        return 1;
    case kScript_ShakeCamera:
        if (reinterpret_cast<cBoarder*>(Rider)->getViewCamera()) {
            reinterpret_cast<cBoarder*>(Rider)->getViewCamera()->startShake(command->Args[1].Real,
                                                                             command->Args[0].Real);
        }
        break;
    case kScript_MoveRider: {
        cAIUnknownRefItem* other = gCourseData.Resolver.RefMan.getInstance(command->Args[0].Integer);
        if (other) {
            reinterpret_cast<cBoarder*>(Rider)->putAtStart(
                reinterpret_cast<tInstanceRecord*>(other)->m_fmTransform);
        }
        break;
    }
    case kScript_AddRail:
        cRailManNode::addRail(command->Args[0].Integer, command->Args[1].Integer);
        break;
    case kScript_RunScriptAlone:
        if (command->Args[0].Integer >= 0) {
            new ("Script", 0x40000000) cScriptNode(kBucket_Objects, command->Args[0].Integer, 0, 0, 0);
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
    const tCollideInfo* collide = reinterpret_cast<const tCollideInfo*>(&Start);
    const tCollideInfo* start = Flag0D0 ? collide : 0;
    if (node) {
        if (node->ObjNodeType == ATYPE_DEAD) {
            return;
        }
        if (node->func_0013B7D0()) {
            if (node->func_0017DD88(command->Args[0].Integer)) {
                node->func_0013B7C0();
                return;
            }
        } else if (node->func_0017DD88(command->Args[0].Integer)) {
            return;
        }
        if (command->Args[0].Integer == ATYPE_MESHANIM) {
            new (new ("cMeshAnim", 0x60000000) char[sizeof(cMeshAnimNode)])
                cMeshAnimNode(3, Instance, reinterpret_cast<tMakeMeshAnimData*>(command), start, node);
            delete node;
            return;
        }
        delete node;
    }
    switch (command->Args[0].Integer) {
    case ATYPE_ROLLER:
        new ("Roller", 0x40000000)
            cRollerNode(kBucket_Objects, Instance, reinterpret_cast<cBoarder*>(Rider), collide, &End,
                        reinterpret_cast<tMakeRollerData*>(command));
        break;
    case ATYPE_DEBOUNCE:
        new ("Debounce", 0x40000000) cDebounceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeDebounceData*>(command));
        break;
    case ATYPE_ANIMOBJECT:
        new ("AnimObject", 0x40000000)
            cAnimObjectNode(kBucket_Objects, ATYPE_ANIMOBJECT, Instance, reinterpret_cast<tAnimObjectData*>(command),
                            reinterpret_cast<int>(start), 1);
        break;
    case ATYPE_ANIMDELTA:
        new ("AnimDelta", 0x40000000)
            cAnimDeltaNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case ATYPE_ANIMCOMBO:
        new ("AnimCombo", 0x40000000)
            cAnimComboNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command), reinterpret_cast<int>(start));
        break;
    case ATYPE_DEAD:
        makeDead(Instance, reinterpret_cast<tMakeDeadData*>(command));
        break;
    case ATYPE_COUNTER:
        new ("Counter", 0x40000000) cCounterNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCounterData*>(command));
        break;
    case ATYPE_BOOST:
        new ("Boost", 0x40000000)
            cBoostNode(kBucket_Objects, ATYPE_BOOST, Instance, reinterpret_cast<tMakeBoostData*>(command));
        break;
    case ATYPE_TIMER:
        new ("Timer", 0x40000000) cTimerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTimerData*>(command));
        break;
    case ATYPE_RAIL:
        new ("Rail", 0x40000000) cRailNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRailData*>(command));
        break;
    case ATYPE_UVSCROLL:
        new ("UVScroll", 0x40000000)
            cUVScrollNode(kBucket_Objects, ATYPE_UVSCROLL, Instance, reinterpret_cast<tMakeUVScrollData*>(command));
        break;
    case ATYPE_TEXFLIP:
        new ("TexFlip", 0x40000000) cTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTexFlipData*>(command));
        break;
    case ATYPE_UVSCROLLTEXFLIP:
        new ("UVScrollTexFlip", 0x40000000)
            cUVScrollTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tMakeUVScrollTexFlipData*>(command));
        break;
    case ATYPE_FENCE:
        new ("Fence", 0x40000000) cFenceNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFenceData*>(command), collide);
        break;
    case ATYPE_FLAG:
        new ("Flag", 0x40000000) cFlagNode(kBucket_Objects, Instance, reinterpret_cast<tMakeFlagData*>(command));
        break;
    case ATYPE_CRACKED:
        new ("Cracked", 0x40000000)
            cCrackedNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCrackedData*>(command), collide);
        break;
    case ATYPE_LAPBOOST:
        new ("LapBoost", 0x40000000) cLapBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeLapBoostData*>(command));
        break;
    case ATYPE_RANDOMBOOST:
        new ("RandomBoost", 0x40000000)
            cRandomBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeRandomBoostData*>(command));
        break;
    case ATYPE_CROWDBOX:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(kBucket_Objects, Instance, reinterpret_cast<tMakeCrowdBoxData*>(command));
        break;
    case ATYPE_ZBOOST:
        new ("ZBoost", 0x40000000) cZBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeZBoostData*>(command));
        break;
    case ATYPE_ANIMTEXFLIP:
        new ("AnimTexFlip", 0x40000000)
            cAnimTexFlipNode(kBucket_Objects, Instance, reinterpret_cast<tAnimObjectData*>(command),
                reinterpret_cast<int>(start));
        break;
    case ATYPE_MESHANIM:
        new (new ("cMeshAnim", 0x60000000) char[sizeof(cMeshAnimNode)])
            cMeshAnimNode(3, Instance, reinterpret_cast<tMakeMeshAnimData*>(command), start, 0);
        break;
    case ATYPE_TRICKTRIGGER:
        if (reinterpret_cast<cBoarder*>(Rider)) {
            new ("TrickTrigger", 0x40000000)
                cTrickTriggerNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTrickTriggerData*>(command),
                                  reinterpret_cast<cBoarder*>(Rider));
        }
        break;
    case ATYPE_PARTICLE:
        new ("Particle", 0x40000000) cParticleNode(kBucket_Objects, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case ATYPE_MOVIE:
        new ("Movie", 0x40000000) cMovieNode(kBucket_Objects, Instance, reinterpret_cast<tMakeNodeData*>(command));
        break;
    case ATYPE_TUBEENDBOOST:
        new ("TubeEndBoost", 0x40000000)
            cTubeEndBoostNode(kBucket_Objects, Instance, reinterpret_cast<tMakeTubeEndBoostData*>(command));
        break;
    }
}
#endif

INCLUDE_ASM("object/scriptnode", makeCamera__11cScriptNodeP15tMakeCameraData);
#ifdef SKIP_ASM
void cScriptNode::makeCamera(tMakeCameraData* data)
{
    new ("Camera", 0x40000000) cCameraNode(kBucket_Objects, data);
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
        new (new ("Emitter", 0x60000000) char[sizeof(cEmitterNode)])
            cEmitterNode(4, Instance, reinterpret_cast<tMakeParticleData*>(command));
        break;
    case kScriptEffect_CollideEmitter:
        if (canAddEmitter(reinterpret_cast<cBoarder*>(Rider))) {
            new (new ("CollideEmitter", 0x60000000) char[sizeof(cCollideEmitterNode)]) cCollideEmitterNode(
                4, Instance, reinterpret_cast<cBoarder*>(Rider), &Start,
                reinterpret_cast<tMakeParticleData*>(command));
        }
        break;
    case kScriptEffect_SplinePath:
        if (command->Args[1].Integer != -1) {
            new ("SplinePath", 0x40000000)
                cSplinePathNode(kBucket_Objects, Instance, reinterpret_cast<tSplinePathData*>(command));
        }
        break;
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    read(data);
    int saved[2];
    data->read(reinterpret_cast<char*>(saved), 8);
    Script = reinterpret_cast<tScriptData*>(reinterpret_cast<int>(gCourseData.Scripts) + saved[1]);
    if (saved[0] == -1) {
        Rider = 0;
    } else {
        Rider = reinterpret_cast<tScriptRider*>(cAppMan::TheAppMan->Game->AI->Boarders[saved[0]]);
    }
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, data));
}
#endif

INCLUDE_ASM("object/scriptnode", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the state block, with the script and pose pointers made relative to their tables, then the rider's index,
// the script's offset and whatever writeReplayInstance saves for the node.
void cScriptNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    write(data);
    int saved[2];
    saved[1] = reinterpret_cast<int>(Script) - reinterpret_cast<int>(gCourseData.Scripts);
    if (Rider) {
        saved[0] = Rider->Index;
    } else {
        saved[0] = -1;
    }
    data->write(reinterpret_cast<const char*>(saved), 8);
    writeReplayInstance(data, reinterpret_cast<cAIUnknownRefItem*>(Instance), data);
}
#endif

INCLUDE_ASM("object/scriptnode", _GLOBAL_$I$__11cScriptNodeiiPvP12tScriptRiderPC11tScriptPoseT5);

INCLUDE_ASM("object/scriptnode", startScript__11cScriptNodeiPv);

INCLUDE_ASM("object/scriptnode", getRider__11cScriptNode);

INCLUDE_RODATA("object/scriptnode", _vt$11cScriptNode);

INCLUDE_ASM("object/scriptnode", __tf11cScriptNode);

INCLUDE_RODATA("object/scriptnode", D_0036C0A0);

INCLUDE_ASM("object/scriptnode", __tf16cScriptNodeState);

INCLUDE_ASM("object/scriptnode", func_0013D680);
