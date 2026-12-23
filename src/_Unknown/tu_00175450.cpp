#include "common.h"
// The name of a camera mode.
struct tCamModeName {
    int Mode;
    const char* Name;
};

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "bx/bxutil.h"
#include "camera/camcontrol.h"
#include "camera/camdirector.h"
#include "camera/camregion.h"
#include "object/scriptnode.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "replay/replay.h"
#include "stdio.h"
#include "string.h"

#include "ui/overlaycolours.h"

extern int D_00337774;
// Descriptive name: For each rider, the suffix of its own animations' names, or none.
extern const char* kRiderAnimSuffix[]; // for each rider number, the suffix of the names of its own animations, or none
extern bool D_003365F8;
extern float D_003365FC;
extern float D_00336600;

void PlayNarratorLines(cBXAudio* audio, int id);
int PopPlayedNarratorLines(cBXAudio* audio);
void func_002310C8(cBXAudio* audio, cBoarder* rider, int kind);
int IsNarratorPlaying(cBXAudio* audio);

int bxStringHash(char* name);
t4Vector func_00178078(const t4Matrix& matrix, const t4Vector& vector); // the product

float angleDifference(float angle, float centre);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
// Descriptive name: finds the riders in the first two places, and those before and after the first in the list.
void findLeaders(int* first, int* second, int* before, int* after);

static tRGB CameraMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names
static tRGB CameraPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB CameraBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB CameraNavy = tRGB(0.0f, 0.0f, 0.5f);
cBxCamera D_00335730;
#endif

INCLUDE_ASM("_Unknown/tu_00175450", blendValues__9cBxCameraPCcT1if);
#ifdef SKIP_ASM
int cBxCamera::blendValues(const char* from, const char* to, int arg, float amount)
{
    CamCamera first(from);
    CamCamera second(to);
    CamCamera blend("replay cam");
    tCamData* firstData = first.getPosition();
    tCamData* secondData = second.getPosition();
    tCamData* data = blend.getPosition();
    tCamLook* look = blend.getLook();

    *data->Unknown11C = *firstData->Unknown11C;
    *look->Unknown44 = *first.getLook()->Unknown44;

    float turn = angleDifference(secondData->Unknown11C->Unknown0DC, firstData->Unknown11C->Unknown0DC);
    if (arg) {
        if (turn < 0.0f) {
            turn += 6.2831855f;
        } else {
            turn += -6.2831855f;
        }
    }
    turn = firstData->Unknown11C->Unknown0DC + turn * amount;
    data->Unknown11C->Unknown0DC = turn;
    float angle = firstData->Unknown11C->Unknown100;
    data->Unknown11C->Unknown100 = angle + angleDifference(secondData->Unknown11C->Unknown100, angle) * amount;
    data->Unknown11C->Unknown0CC =
        firstData->Unknown11C->Unknown0CC +
        (secondData->Unknown11C->Unknown0CC - firstData->Unknown11C->Unknown0CC) * amount;

    tCamShot shot;
    data->placeShot(&Unknown484, UnknownB68, Unknown004, 0);
    look->aimShot(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
    shot = Unknown484;
    second.getLook()->aimShot(&shot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
    Unknown484.Unknown0C += angleDifference(shot.Unknown0C, Unknown484.Unknown0C) * amount;
    Unknown484.Unknown10 += angleDifference(shot.Unknown10, Unknown484.Unknown10) * amount;
    Unknown484.Unknown14 += angleDifference(shot.Unknown14, Unknown484.Unknown14) * amount;
    Unknown484.Unknown18 += (shot.Unknown18 - Unknown484.Unknown18) * amount;
    moveView();
    func_00174C58(first);
    if (amount >= 1.0f) {
        Unknown018 = 1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", blendTimed__9cBxCameraPCcT1fffiii);
#ifdef SKIP_ASM
int cBxCamera::blendTimed(const char* from, const char* to, float start, float time, float end, int type,
                             int flag, int arg)
{
    if (time < start) {
        time = start;
    } else if (end < time) {
        time = end;
    }
    float amount = (time - start) / (end - start);
    if (0.0f < amount && amount < 1.0f) {
        switch (type) {
        case 0:
            break;
        case 1:
            amount = hermite(0.0f, 1.0f, 0.0f, 1.0f, amount);
            break;
        case 2:
            amount = hermite(0.0f, 1.0f, 0.0f, 0.0f, amount);
            break;
        case 3:
            amount = hermite(0.0f, 1.0f, 1.0f, 0.0f, amount);
            break;
        }
    }
    if (1.0f < amount) {
        amount = 1.0f;
    }
    int result;
    if (flag) {
        result = blendValues(from, to, arg, amount);
    } else {
        result = blendCameras(from, to, amount);
    }
    if (amount >= 1.0f) {
        libc__strcpy_newlib_(Name, to);
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", startPath__9cBxCameraPCcfi);
#ifdef SKIP_ASM
void cBxCamera::startPath(const char* name, float value, int arg)
{
    Unknown1E4 = 1;
    CamPath path(name);
    Unknown1E8 = path;
    CamPath& current = Unknown1E8;
    current.start(Unknown4E8);
    current.Speed = value;
    current.EaseMode = arg;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", stopPath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::stopPath()
{
    if (Unknown1E4 == 1) {
        restartView();
    }
    Unknown1E4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", updatePath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updatePath()
{
    if (Unknown1E4 == 1) {
        bool ended = false;
        Unknown004 = 1;
        Unknown484 = Unknown1E8.update(Unknown4E8, &ended);
        moveView();
        updateFade();
        if (ended) {
            stopPath();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", startScript__9cBxCameraPCci);
#ifdef SKIP_ASM
void cBxCamera::startScript(const char* name, int arg)
{
    if (arg) {
        stopPath();
        stopScene();
        Unknown00C = 0;
        Unknown020 = 0.0f;
        Unknown038 = false;
        Unknown420 = false;
        Unknown044 = false;
        Unknown034 = 1;
        setScript(name);
        Unknown048 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175E50__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_00175E50()
{
    if (Unknown034 == 1 && Unknown03C == 1 && Unknown040 == 1) {
        return 0;
    }
    return Unknown034;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", setScript__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::setScript(const char* name)
{
    Unknown04C.Time = 0.0f;
    libc__strcpy_newlib_(Unknown04C.Name, name);
    Unknown04C.Index = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", stopScript__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::stopScript(int arg)
{
    if (Unknown034 == 1) {
        if (arg) {
            D_00343050->StopNarrator();
        }
        if (libc__strcmp(Name, "chase near") || Mode != 4) {
            restartView();
        }
    }
    stopScene();
    stopPath();
    UnknownEB0 = false;
    Unknown034 = 0;
    Unknown038 = false;
    Unknown03C = 0;
    Unknown420 = false;
    Unknown044 = false;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382DF0);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E08);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E18);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E28);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E38);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E48);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E58);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E68);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E78);

INCLUDE_ASM("_Unknown/tu_00175450", updateScript__9cBxCamera);
#ifdef SKIP_ASM
// Moves the camera's script on by a frame and does what its cues say. A script that has ended goes back to the one that
// called it.
void cBxCamera::updateScript()
{
    float time = Unknown04C.Time;
    int& index = Unknown04C.Index;
    tCamProgress& current = Unknown04C;
    Unknown03C = 0;
    if (Unknown034 != 1 || Unknown1E4) {
        return;
    }
    current.Time = time + 1.0f / 60.0f;
    CamDirector director(Unknown04C.Name);
    if (!director.Data) {
        stopScript(1);
        return;
    }
    bool moved = false;
    while (director.Data->Cues[index].Start < current.Time) {
        int done = 0;
        if (Unknown044) {
            done = PopPlayedNarratorLines(D_00343050) != 0;
            if (done) {
                Unknown044 = false;
            }
        }
        if (!done) {
            switch (director.Data->Cues[index].Type) {
            case 0:
                if (moved || (index == 0 && time == 0.0f)) {
                    if (libc__strcmp(Name, director.Data->Cues[index].Name) != 0) {
                        restartView();
                    }
                }
                useCamera(director.Data->Cues[index].Name);
                break;
            case 1:
            case 0x1C:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 0, 0);
                break;
            case 2:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 0);
                break;
            case 3:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 1);
                break;
            case 4:
                if (moved || (index == 0 && time == 0.0f)) {
                    startPath(director.Data->Cues[index].Name, director.Data->Cues[index].Unknown18,
                                  director.Data->Cues[index].Unknown14);
                    return;
                }
                break;
            case 5:
                setMode(4);
                break;
            case 6:
                setMode(5);
                break;
            case 0xA:
                if (BXrand() % 100 < fabsf(director.Data->Cues[index].Unknown1C)) {
                    setScript(director.Data->Cues[index].Name);
                    updateScript();
                    return;
                }
                break;
            case 0xB:
                if (Unknown048 < 16) {
                    Unknown064[Unknown048++] = Unknown04C;
                    setScript(director.Data->Cues[index].Name);
                    updateScript();
                    return;
                }
                stopScript(1);
                return;
            case 7:
                Unknown03C = 1;
                Unknown040 = 1;
                useCamera(Name);
                return;
            case 8:
                Unknown038 = true;
                break;
            case 9:
                Unknown038 = false;
                break;
            case 0xD:
                restartView();
                break;
            case 0xE:
                startScene(&director.Data->Cues[index]);
                break;
            case 0xF:
                stopScene();
                break;
            case 0xC:
                if (!Unknown038) {
                    useCamera(Name);
                }
                break;
            case 0x18:
                UnknownEAC = true;
                break;
            case 0x19:
                UnknownEAC = false;
                break;
            case 0x20:
                Unknown034 = 0;
                stopScript(1);
                return;
            case 0x1E:
                UnknownEB0 = true;
                break;
            case 0x1F:
                if (!Resources[0].isDone()) {
                    Unknown040 = 0;
                    Unknown03C = 1;
                    useCamera(Name);
                    return;
                }
                break;
            case 0x1B:
                if (Unknown4E8[0].Boarder && !Unknown4E8[0].Boarder->Unknown114) {
                    stopScript(1);
                    return;
                }
                break;
            case 0x11:
                D_00343050->func_00214E08();
                break;
            case 0x12:
                D_00343050->func_00214E00();
                break;
            case 0x16:
                Unknown424 = director.Data->Cues[index].Unknown1C;
                Unknown420 = true;
                break;
            case 0x17:
                D_003365F8 = true;
                D_003365FC = 0.0f;
                D_00336600 = 0.5f;
                break;
            case 0x21:
                if (!IsNarratorPlaying(D_00343050)) {
                    PlayNarratorLines(D_00343050, director.Data->Cues[index].Unknown28);
                }
                break;
            case 0x22:
                D_00343050->StopNarrator();
                break;
            case 0x28:
                Unknown044 = true;
                break;
            case 0x29:
                func_002310C8(D_00343050, Unknown4E8[0].Boarder, 0);
                break;
            case 0x2A:
                func_002310C8(D_00343050, Unknown4E8[0].Boarder, 2);
                break;
            case 0x2B:
                func_002310C8(D_00343050, Unknown4E8[0].Boarder, 1);
                break;
            case 0x25: {
                char name[32];
                sprintf(name, "CameraScript_%d", director.Data->Cues[index].Unknown28);
                func_0013BAD8(name);
                break;
            }
            case 0x26:
                cAppMan::TheAppMan->Unknown730->Unknown4C = true;
                break;
            case 0x27:
                cAppMan::TheAppMan->Unknown730->Unknown4C = false;
                break;
            case 0x10:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x1A:
            case 0x1D:
            case 0x23:
            case 0x24:
            case 0x2C:
                break;
            }
        }
        if (director.Data->Cues[index].End <= current.Time) {
            done = 1;
        }
        if (!done) {
            break;
        }
        if (Unknown00C == 3) {
            Unknown00C = 0;
        }
        moved = true;
        if (index < director.Data->Count - 1) {
            index++;
        } else {
            for (;;) {
                if (Unknown048 == 0) {
                    stopScript(0);
                    return;
                }
                Unknown04C = Unknown064[Unknown048 - 1];
                Unknown048--;
                CamDirector caller(Unknown04C.Name);
                int last = index++;
                if (last < caller.Data->Count - 1) {
                    updateScript();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", findLeaders__FPiT0T0T0);
#ifdef SKIP_ASM
void findLeaders(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (cAppMan::TheAppMan->Unknown730->getRider(i)->Unknown38 == 0) {
            *first = i;
        }
        if (cAppMan::TheAppMan->Unknown730->getRider(i)->Unknown38 == 1) {
            *second = i;
        }
    }
    if (*first > 0) {
        *before = *first - 1;
    }
    if (*first < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders() - 1) {
        *after = *first + 1;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the index of the rider who is this character, or -1.
static inline int riderOfCharacter(int character)
{
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (cAppMan::TheAppMan->Unknown730->getRider(i)->Unknown464->Unknown38 == character) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F58);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F60);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F68);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F70);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F78);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F80);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F88);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F90);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F98);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382FA0);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382FA8);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382FB0);

INCLUDE_ASM("_Unknown/tu_00175450", startScene__9cBxCameraP15tCamDirectorCue);
#ifdef SKIP_ASM
// 79.7%, see doc/problematic_functions.md
// Starts the scene a cue names: finds the riders for its actors and gives each its animation and its place.
void cBxCamera::startScene(tCamDirectorCue* cue)
{
    stopScene();
    Unknown210 = 1;
    Unknown214 = CamScene(cue->Name);
    CamScene& scene = Unknown214;

    int first = -1;
    int second = -1;
    int before = -1;
    int after = -1;
    findLeaders(&first, &second, &before, &after);

    int others[8];
    int used[8];
    for (int i = 0; i < 8; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (scene.Data->Actors[i].Unknown10) {
            int who = scene.Data->Actors[i].Who;
            if (who == 0) {
                used[first] = 1;
            } else if (who == 10 && second != -1) {
                used[second] = 1;
            } else if (who == 11 && before != -1) {
                used[before] = 1;
            } else if (who == 12 && after != -1) {
                used[after] = 1;
            } else if (who < 26) {
                if (who >= 14) {
                    int found = riderOfCharacter(who - 14);
                    if (found != -1) {
                        used[found] = 1;
                    }
                }
            }
        }
    }
    int count = 0;
    cAI* ai = cAppMan::TheAppMan->Unknown730->Unknown1C;
    for (int i = 0; i < ai->getNumRiders(); i++) {
        if (!used[i]) {
            others[count++] = i;
        }
    }

    int next = 0;
    for (int i = 0; i < 8; i++) {
        if (scene.Data->Actors[i].Unknown10) {
            int rider = -1;
            int who = scene.Data->Actors[i].Who;
            switch (who) {
            case 0:
                if (first != -1) {
                    rider = first;
                }
                break;
            case 10:
                if (second != -1) {
                    rider = second;
                }
                break;
            case 11:
                if (before != -1) {
                    rider = before;
                }
                break;
            case 12:
                if (after != -1) {
                    rider = after;
                }
                break;
            case 13:
                if (others[next] != -1) {
                    rider = others[next++];
                }
                break;
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
                rider = riderOfCharacter(who - 14);
                break;
            }
            if (rider != -1) {
                const char* suffix =
                    kRiderAnimSuffix[cAppMan::TheAppMan->Unknown730->getRider(rider)->Unknown464->Unknown38];
                if (suffix) {
                    Resources[i] = CamAnimation(scene.Data->Actors[i].Name, suffix);
                } else {
                    Resources[i] = CamAnimation(scene.Data->Actors[i].Name);
                }
                t4Vector position;
                float angle = scene.Data->Actors[i].Angle;
                if (scene.Data->Actors[i].Unknown1C == 0) {
                    position = t4Vector(t3Vector(scene.Data->Actors[i].Position.Vector.X,
                                                 scene.Data->Actors[i].Position.Vector.Y,
                                                 scene.Data->Actors[i].Position.Vector.Z), 1.0f);
                } else {
                    float turn = 0.0f;
                    if (!scene.getActorPosition(i, &position, &turn)) {
                        position = t4Vector(t3Vector(scene.Data->Actors[i].Position.Vector.X,
                                                     scene.Data->Actors[i].Position.Vector.Y,
                                                     scene.Data->Actors[i].Position.Vector.Z), 1.0f);
                    }
                    angle = angleDifference(angle + turn, 0.0f);
                }
                if (scene.Data->Actors[i].Unknown18) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    cAppMan::TheAppMan->Unknown730->getRider(rider)->putAt(position, still, 1, angle, 0.0f);
                }
                Resources[i].start(rider, scene.Data->Actors[i].Unknown18 != 0, position, angle);
            } else {
                Resources[i].Unknown10 = 0;
            }
        } else {
            Resources[i].Unknown10 = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", stopScene__9cBxCamera);
#ifdef SKIP_ASM
// 87.2%, see doc/problematic_functions.md
void cBxCamera::stopScene()
{
    if (Unknown210) {
        for (int i = 0; i < 8; i++) {
            if ((Resources + i)->Unknown10) {
                for (int j = 0; j < D_0032B390.getRoster()->Count; j++) {
                    cAppMan::TheAppMan->Unknown730->getRider(j)->Unknown46C0.reset();
                }
                (Resources + i)->Unknown10 = 0;
            }
        }
        Unknown210 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", updateScene__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateScene()
{
    if (Unknown210) {
        CamAnimation* resource = Resources;
        for (int i = 0; i < 8; i++) {
            if (resource->Unknown10) {
                resource->update();
            }
            resource++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", update__9cBxCamera);
#ifdef SKIP_ASM
// Descriptive name: whether the rider has finished (Unknown418 is -1 until then). Inlined in retail: with the test
// written in place, update drops to 98%.
static inline bool hasFinished(cBoarder* boarder)
{
    return boarder->Unknown418 >= 0;
}

// Descriptive name: whether the replay neither runs from the pad's input nor stands at its end. Inlined in retail:
// written in place, update drops to 99%.
static inline bool isReplayIdle(cReplay* replay)
{
    return replay->State != kPlaybackInput && !replay->isEndOfPlayback();
}

// A camera for a mode of the camera.
extern tCamModeName D_00336608[]; // ends with mode 13
extern cBxCamera* D_003365F0;

void* getFirstRecord(void** file, int kind);              // the file's first record of the kind
void* getNextRecord(void** file, void* record, int kind); // the one after it

void cBxCamera::update()
{
    int i = 0;
    updateTargets();
    if (UnknownEA8 == 1 && !UnknownEB0) {
        int single = D_00337774;
        while (i < 3) {
            void** file;
            if (i == 0) {
                file = &D_00336688;
            } else if (i == 1) {
                file = &D_00336690;
            } else {
                file = &D_00336698;
            }
            i++;
            tCamRegionData* data = static_cast<tCamRegionData*>(getFirstRecord(file, 4));
            while (data) {
                CamRegion region(data);
                if ((!single && region.isUnknown164() == true) ||
                    (single == 1 && Mode == 7 && region.isUnknown168() == true)) {
                    int skip = 0;
                    cBoarder* boarder = Unknown4E8[region.Data->Unknown154].Boarder;
                    if (boarder) {
                        if (region.isUnknown16C() == true && !hasFinished(boarder)) {
                            skip = 1;
                        }
                        if (region.Data->Unknown170 && !boarder->Unknown114) {
                            skip = 1;
                        }
                        if (region.Data->Unknown172 && !boarder->func_0011F488()) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        if (region.Data->Unknown15C && region.check(Unknown4E8, Unknown828, 0)) {
                            startScript(region.Data->Unknown120, 1);
                            break;
                        }
                        if (region.Data->Unknown158 && region.check(Unknown4E8, Unknown828, 1)) {
                            startScript(region.Data->Unknown12F, 1);
                            break;
                        }
                        if (region.Data->Unknown160 && !func_00175E50() &&
                            region.check(Unknown4E8, Unknown828, 2)) {
                            if (!Unknown034 || libc__strcmp(region.Data->Unknown13E, Unknown04C.Name)) {
                                startScript(region.Data->Unknown13E, 1);
                            }
                            break;
                        }
                    }
                }
                data = static_cast<tCamRegionData*>(getNextRecord(file, data, 4));
            }
        }
    }

    Unknown010 += 1.0f / 60.0f;
    int running = Unknown034;
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    Unknown01C = 0;
    if (!replay || isReplayIdle(replay) || Unknown004) {
        updateScript();
        updatePath();
        updateScene();
    } else {
        updateFade();
    }
    if (running && Unknown01C) {
        return;
    }

    int mode = Mode;
    if (mode != 1 && !D_00337774 && Unknown4E8[0].Boarder && Unknown4E8[0].Boarder->Unknown428 != CS_GetupFromSit) {
        if (!UnknownEB4 && (Unknown4E8[0].Boarder->getUnknown424() == 5 ||
                            Unknown4E8[0].Boarder->getUnknown424() == 6)) {
            Unknown020 += 0.029166667f;
            if (Unknown020 > 0.98f) {
                Unknown020 = 0.98f;
            }
        } else if (Unknown020 > 0.0f) {
            Unknown020 -= 0.003f;
            if (Unknown020 < 0.0f) {
                Unknown020 = 0.0f;
            }
        }
    }
    if (Unknown4E8[0].Boarder->getUnknown424() != 5 && Unknown4E8[0].Boarder->getUnknown424() != 6) {
        UnknownEB4 = 0;
    }

    const char* name = "replay cam";
    if (!D_00337774) {
        for (int i = 0; D_00336608[i].Mode != 13; i++) {
            if (D_00336608[i].Mode == mode) {
                name = D_00336608[i].Name;
            }
        }
    }
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        useCameraIfFree(name);
        break;
    case 10: {
        {
        const tCamShot* shot = D_003365F0->getSharedShot();
        CamCamera camera("manual target");
        tCamData* data = camera.getPosition();
        tCamLook* look = camera.getLook();
        data->setPosition(shot->Unknown00.Vector.X, shot->Unknown00.Vector.Y, shot->Unknown00.Vector.Z);
        look->func_001730C0(0.0f, 0.0f, 0.0f, shot->Unknown18);
        }
        useCameraIfFree("manual target");
        break;
    }
    case 8:
        useCameraIfFree("replay cam");
        break;
    case 7:
    case 9:
    default:
        useCameraIfFree("chase far");
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", changeMode__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::changeMode(int back)
{
    if (!Unknown034 && Mode != 1) {
        if (back) {
            Mode--;
            if (Mode == 3) {
                Mode--;
            }
            if (Mode < 2) {
                Mode = 6;
            }
        } else {
            Mode++;
            if (Mode == 3) {
                Mode++;
            }
            if (Mode > 6) {
                Mode = 2;
            }
        }
        Unknown004 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", setMode__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setMode(int mode)
{
    if (mode != Mode) {
        Unknown004 = 1;
        Unknown008 = 1;
    }
    Mode = mode;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_001776F0__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_001776F0(int value)
{
    if (!Unknown034 && !D_00337774) {
        if (value == 1 && Mode != 3) {
            PreviousMode = Mode;
            Unknown020 = 0.0f;
            setMode(3);
        } else if (value == 0 && Mode == 3) {
            setMode(PreviousMode);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177758__9cBxCameraff);
#ifdef SKIP_ASM
void cBxCamera::func_00177758(float first, float second)
{
    CamCamera camera(Name);
    camera.getPosition()->func_0016E8F0(first, second * camera.getPosition()->Unknown11C->Unknown0CC);
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", stageAreaToWorld__FiP8t4VectorPf);
#ifdef SKIP_ASM
// Descriptive name: the hash of the name of the start area's model (which: 1) or the finish area's (2).
static inline unsigned int getStageAreaModel(int which)
{
    switch (which) {
    case 0:
        return 0;
    case 1:
        return bxStringHash("Mdl_StageArea_Start_0");
    case 2:
        return bxStringHash("Mdl_StageArea_Finish_0");
    }
}

// Takes a position from the frame of the start area's model (which: 1) or the finish area's (2) to the course's, and
// gives the direction the model faces. Whether there is such a model.
// Descriptive name: takes a position from the start or finish area's frame to the course's.
int stageAreaToWorld(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
        if (matrix) {
            position->Vector.W = 1.0f;
            *position = *matrix * *position;
            t4Vector direction = *matrix * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            *angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
            return 1;
        }
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
// Inverts a matrix whose first three rows are a rotation: the rotation's transpose, and the offset through it (SSX 3's
// t4Matrix::transposeInverse, a PSP name).
static inline void transposeInverse(t4Matrix& matrix)
{
    float swap = matrix.Rows[0].Vector.Y;
    matrix.Rows[0].Vector.Y = matrix.Rows[1].Vector.X;
    matrix.Rows[1].Vector.X = swap;
    swap = matrix.Rows[0].Vector.Z;
    matrix.Rows[0].Vector.Z = matrix.Rows[2].Vector.X;
    matrix.Rows[2].Vector.X = swap;
    swap = matrix.Rows[1].Vector.Z;
    matrix.Rows[1].Vector.Z = matrix.Rows[2].Vector.Y;
    matrix.Rows[2].Vector.Y = swap;
    t4Vector origin = -1.0f * matrix.getOffset();
    origin.Vector.W = 0.0f;
    origin = func_00178078(matrix, origin);
    origin.Vector.W = 1.0f;
    matrix.Rows[3] = origin;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", worldToStageArea__FiP8t4VectorPf);
#ifdef SKIP_ASM
// The other way round: takes a position from the course's frame to the model's.
// Descriptive name: takes a position from the course's frame to the start or finish area's.
int worldToStageArea(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
        if (matrix) {
            t4Matrix inverse = *matrix;
            transposeInverse(inverse);
            *position = inverse * *position;
            t4Vector direction = *matrix * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            position->Vector.W = 0.0f;
            *angle = -EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", _GLOBAL_$D$D_00335730);

INCLUDE_ASM("_Unknown/tu_00175450", _GLOBAL_$I$D_00335730);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00383068);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00383080);

INCLUDE_RODATA("_Unknown/tu_00175450", _vt$9cBxCamera);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177D48);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177D98);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DA8__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_00177DA8()
{
    return Unknown03C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", restartView__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::restartView()
{
    Unknown004 = 1;
    Unknown008 = 1;
    D_00343050->BANKMONITOR_CameraChange();
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", getMode__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::getMode()
{
    return Mode;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", _$_9cBxCamera);
#ifdef SKIP_ASM
cBxCamera::~cBxCamera()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", __tf9cBxCamera);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177F00);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177F50);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177F58);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177FA8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177FB0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178000);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178008);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178010);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178038);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178078__FRC8t4MatrixRC8t4Vector);

INCLUDE_ASM("_Unknown/tu_00175450", func_001780B8);

INCLUDE_ASM("_Unknown/tu_00175450", func_001780E8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178120);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178150);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178180);

extern const char D_00382E08[];
extern const char D_00382E18[];
extern const char D_00382E28[];
extern const char D_00382E38[];
extern const char D_00382E48[];
extern const char D_00382E58[];
extern const char D_00382E68[];
extern const char D_00382DE0[];
extern const char D_00382F58[];
extern const char D_00382F60[];
extern const char D_00382F68[];
extern const char D_00382F70[];
extern const char D_00382F78[];
extern const char D_00382F80[];
extern const char D_00382F88[];
extern const char D_00382F90[];
extern const char D_00382F98[];
extern const char D_00382FA0[];
extern const char D_00382FA8[];
extern const char D_00382FB0[];
tCamModeName D_00336608[8] = {
    { 1, D_00382E08 },
    { 2, D_00382E18 },
    { 3, D_00382E28 },
    { 4, D_00382E38 },
    { 5, D_00382E48 },
    { 6, D_00382E58 },
    { 8, D_00382E68 },
    { 13, D_00382DE0 },
};
int D_00336648 = 0;
int D_0033664C = 0;
const char* kRiderAnimSuffix[14] = {
    D_00382F58, D_00382F60, D_00382F68, D_00382F70, D_00382F78, D_00382F80, D_00382F88, D_00382F90, D_00382F98,
    D_00382FA0, D_00382FA8, D_00382FB0, 0, 0,
};
void* D_00336688 = 0;
int D_0033668C = 0; // nothing refers to it, as 0x336694 and 0x33669C
void* D_00336690 = 0;
int D_00336694 = 0;
void* D_00336698 = 0;
int D_0033669C = 0;
