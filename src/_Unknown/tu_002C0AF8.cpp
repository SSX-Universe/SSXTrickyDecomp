#include "common.h"

#ifdef SKIP_ASM
#include "pathi.h"
#include "stdio.h"
#include "string.h"

int func_002FD260(const char* text); // strlen
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", func_002C0AF8);
#ifdef SKIP_ASM
void func_002C0AF8(void (*callback)(int project, int node))
{
    D_003495CC = callback;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_addmapfile__FPc);
#ifdef SKIP_ASM
// Partial (92.8%, SN compiler): the order of the table size's multiplications and of the last stores.
// Gives a path map its project's slot and finds its tables. Returns the project's number, or -1 when its slot is taken
// or it isn't a path map.
int PATH_addmapfile(char* pmap)
{
    PathMapHeader* map = reinterpret_cast<PathMapHeader*>(pmap);
    int result = -1;

    if (!D_003495D0) {
        PATHI_init();
    }
    if (D_003495D3 >= 0) {
        return -0x12;
    }
    unsigned char project = map->Project;
    if (D_003495E0[project].Map == 0 && map->Magic == 0x50464478 && map->Version == 0x103) {
        D_003495E0[project].Map = map;
        PATHI_switchproject(project);
        result = project;
        PATHPROJECT* state = D_003495C8;
        PathMapHeader* data = state->Map;
        state->NodeOffsets = data->NodeOffsets;
        state->Nodes = reinterpret_cast<PATHFINDNODE*>(state->NodeOffsets + data->NumNodes);
        PATHFINDNODE* last = reinterpret_cast<PATHFINDNODE*>(reinterpret_cast<int*>(data) +
                                                             state->NodeOffsets[data->NumNodes - 1]);
        int size = (data->NumEvents * data->NumSections * data->NumTracks + 3) & ~3;
        state->EventLevels = reinterpret_cast<unsigned char*>(last->Branches + last->NumBranches);
        state->Levels = reinterpret_cast<PathLevel*>(state->EventLevels + size);
        state->RouteOffsets = reinterpret_cast<int*>(state->Levels + data->NumLevels);
        state->TrackOffsets = reinterpret_cast<int*>(data) + state->RouteOffsets[data->NumRoutes];
        state->StreamRecords = reinterpret_cast<PathStreamRecord*>(state->TrackOffsets + data->NumTracks);
        state->ServiceStep = 50;
        state->ServiceStepB = 10;
        state->DefaultController = 0;
        state->Events[0].Tracks = 0;
        state->Events[1].Tracks = 0;
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_createstream__FiiPciPviiT2i);
#ifdef SKIP_ASM
// Makes a track of a project that streams the file at path; the track goes at the start of mem. Returns the track's
// handle, -13 when the track is taken, -18 when the library isn't ready, or the player's error.
int PATH_createstream(int project, int track, char* path, int latency, void* opts, int requests, int maxchunks,
                      char* mem, int size)
{
    int result = -1;

    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return -0x12;
    }
    if (PATHI_switchproject(project) >= 0) {
        result = -0xD;
        if (D_003495C8->Tracks[track] == 0) {
            PATHTRACK* self = reinterpret_cast<PATHTRACK*>(mem);
            PathLevel level;

            mem += sizeof(PATHTRACK);
            self->Requests = reinterpret_cast<PATHREQUEST*>(mem);
            mem += requests * sizeof(PATHREQUEST);
            int used = mem - reinterpret_cast<char*>(self);
            mem += 0x10 - used % 0x10;
            size -= mem - reinterpret_cast<char*>(self);
            for (int i = 0; i < requests; i++) {
                self->Requests[i].Request = -1;
                self->Requests[i].Node = 0;
                self->Requests[i].Part = 0;
            }
            level.Level = -1;
            level.Flags = 0;
            level.Node = -1;
            self->Track = track;
            self->Controller = D_003495C8->DefaultController;
            self->Paused = 0;
            self->Volume = D_003495D2;
            self->Latency = latency;
            self->NextNode = 0;
            self->NumRequests = requests;
            self->Levels[0] = level;
            self->Levels[0].Level = 0x7F;
            self->Levels[1] = level;
            self->Levels[2] = level;
            self->Part = 0;
            self->Unknown07 = 0;
            self->LoopCount = 0;
            self->EndTime = 0;
            self->PartLength = 0;
            self->StartTime = 0;
            self->Request = 0;
            self->NextRequest = 0;
            self->Event = -1;
            self->LoopNode = -1;
            libc__strcpy_newlib_(self->Path, path);
            unsigned char* c;
            for (c = reinterpret_cast<unsigned char*>(path) + func_002FD260(path);
                 c >= reinterpret_cast<unsigned char*>(path); c--) {
                if (*c == '\\' || *c == '/' || *c == ':') {
                    break;
                }
            }
            c++;
            sprintf(self->Name, "%-8s", c);
            for (c = reinterpret_cast<unsigned char*>(self->Name); *c != 0; c++) {
                if (*c == '.') {
                    *c = 0;
                }
            }
            D_003495C8->Tracks[track] = self;
            if (PATH_numtracks(0x0F000000) == 1) {
                func_00223648(PATHI_servicetask, PATHI_servicetimer, reinterpret_cast<void (*)()>(PATH_shutdown));
            }
            self->Sound = func_002231D8(path, static_cast<SNDPLAYOPTS*>(opts), requests, maxchunks, mem, size);
            if (self->Sound < 0) {
                D_003495C8->Tracks[track] = 0;
                result = self->Sound;
            } else {
                self->Request = -1;
                result = (0x1000000 << project) + (1 << track);
            }
        }
    }
    D_003495D3 = -1;
    D_003495C8 = 0;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_streammemsize__Fii);
#ifdef SKIP_ASM
// The memory PATH_createstream needs for a stream with count requests: rounded to 16 bytes, with 16 to spare.
int PATH_streammemsize(int count, int priority)
{
    int size = func_002231A8(count, priority) + sizeof(PATHTRACK);
    size += count * sizeof(PATHREQUEST);
    return size / 16 * 16 + 16;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_setprojectparms__FUiii);
#ifdef SKIP_ASM
// Sets the service periods of the projects a mask selects.
void PATH_setprojectparms(unsigned int projects, int first, int second)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if ((projects & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            D_003495C8->ServiceStep = first;
            D_003495C8->ServiceStepB = second;
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_latency__Fii);
#ifdef SKIP_ASM
int PATH_latency(int trackhandle, int latency)
{
    PATHTRACK* track = PATHI_gettrackptr(trackhandle);
    if (!track) {
        return -8;
    }
    track->Latency = latency;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_getplayer__Fi);
#ifdef SKIP_ASM
int PATH_getplayer(int trackhandle)
{
    PATHTRACK* track = PATHI_gettrackptr(trackhandle);
    if (!track) {
        return -8;
    }
    return track->Sound;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_status__FiP10PATHSTATUS);
#ifdef SKIP_ASM
// Fills in what a track is playing. Returns its current request, -8 without a track, or the player's error.
int PATH_status(int trackhandle, PATHSTATUS* psps)
{
    int result = -8;
    psps->playingnode = -1;
    psps->nodeduration = 0;
    psps->timeleftinnode = 0;
    PATHTRACK* track = PATHI_gettrackptr(trackhandle);
    if (track) {
        int played;
        int left;
        result = func_00223780(track->Sound, &played, &left);
        if (result >= 0) {
            psps->timeleftinnode = left;
            psps->nodeduration = played + left;
            psps->nextnode = track->Levels[0].Node;
            for (int i = 0; i < track->NumRequests; i++) {
                if (track->Requests[i].Request == result) {
                    if (left < 0) {
                        track->Requests[i].Request = -1;
                    } else {
                        psps->playingnode = track->Requests[i].Node;
                        psps->playingpart = track->Requests[i].Part;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_control__FiUi);
#ifdef SKIP_ASM
// Sets the controller of every track of the projects a mask selects; only values below 0x80 are applied.
int PATH_control(int tracks, unsigned int controller)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return -0x12;
    }
    if (controller < 0x80) {
        for (int i = 0; i < 4; i++) {
            if ((tracks & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
                for (int j = 0; j < 24; j++) {
                    PATHTRACK* track = D_003495C8->Tracks[j];
                    if (track) {
                        track->Controller = controller;
                    }
                }
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_clearallevents__Fi);
#ifdef SKIP_ASM
void PATH_clearallevents(int projects)
{
    for (int i = 0; i < 4; i++) {
        if ((projects & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 16; j++) {
                D_003495C8->Events[j].Tracks = 0;
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_numevents__FUi);
#ifdef SKIP_ASM
// The number of pending events of the first loaded project a mask selects.
int PATH_numevents(unsigned int projects)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if ((projects & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 16; j++) {
                if (D_003495C8->Events[j].Tracks) {
                    count++;
                }
            }
            break;
        }
    }
    D_003495D3 = -1;
    D_003495C8 = 0;
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", func_002C1500);
#ifdef SKIP_ASM
// The number of the first pending event of the projects a mask selects, and when it is due.
int func_002C1500(int projects, unsigned int* time)
{
    int event = -1;
    for (int i = 0; i < 4; i++) {
        if ((projects & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            if (D_003495C8->Events[0].Tracks) {
                if (time) {
                    *time = D_003495C8->Events[0].Time;
                }
                event = D_003495C8->Events[0].Id;
                break;
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
    return event;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_event__Fisi);
#ifdef SKIP_ASM
// Partial (99.0%, SN compiler): registers in the loop that moves the queue.
// Queues an event (bits 8-11 of its id: the project) for the tracks a mask selects, ahead of the queued ones with a
// lower priority. Priority 2 stops everything first if the event is the first in the queue; a negative one takes the
// tracks back from the event instead.
int PATH_event(int tracks, short eventID, int priority)
{
    int slot = 16;

    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return -0x12;
    }
    int project = (eventID & 0xF00) >> 8;
    eventID &= 0xFF;
    if (PATHI_switchproject(project) >= 0 && eventID < D_003495C8->Map->NumEvents) {
        PATHEVENT event;

        event.Id = eventID;
        event.Tracks = -1;
        event.Priority = priority;
        event.Immediate = 0;
        event.Track = 0;
        event.Time = 0;
        event.EndTime = 0;
        for (int i = 0; i < 24; i++) {
            if (D_003495C8->Tracks[i] && ((tracks >> i) & 1)) {
                PathMapHeader* map = D_003495C8->Map;
                PathLevel level = D_003495C8->Levels[D_003495C8->EventLevels[(i * map->NumEvents + eventID) *
                                                                             map->NumSections]];
                event.Tracks -= 1 << i;
                if (level.Flags & 0x80) {
                    event.Immediate = 1;
                }
            }
        }
        if (priority < 0) {
            func_002BFA78(eventID);
        } else {
            for (int k = 0; k < 16; k++) {
                if (D_003495C8->Events[k].Tracks == 0 || D_003495C8->Events[k].Priority < priority) {
                    slot = k;
                    break;
                }
            }
            if (slot < 16) {
                for (int j = 15; j > slot; j--) {
                    int from = j - 1;
                    D_003495C8->Events[j] = D_003495C8->Events[from];
                }
                D_003495C8->Events[slot] = event;
                if (event.Priority == 2) {
                    D_003495C8->Events[slot].Immediate = 1;
                    D_003495C8->Events[slot].Priority = 1;
                    if (slot == 0) {
                        D_003495D3 = -1;
                        D_003495C8 = 0;
                        PATH_stop(-1);
                        PATH_pause(-1, 0);
                    }
                }
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_branchto__FiiSc);
#ifdef SKIP_ASM
// Descriptive name: puts an event with the id ~node first in the queue of each project a mask selects. Stops when the
// node isn't in the project's map or belongs to a track the mask doesn't select first.
static inline void postBranch(int tracks, int node, signed char immediate)
{
    for (int i = 0; i < 4; i++) {
        if ((tracks & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            if (node < 0 || node > D_003495C8->Map->NumNodes) {
                return;
            }
            for (int j = 0; j < 24; j++) {
                int bit = 1 << j;
                if (tracks & bit) {
                    PATHFINDNODE* target = reinterpret_cast<PATHFINDNODE*>(
                        reinterpret_cast<int*>(D_003495C8->Map) + D_003495C8->NodeOffsets[node]);
                    if (!target) {
                        return;
                    }
                    int track = 1 << target->Track;
                    if (track != bit) {
                        return;
                    }
                    PATHEVENT event;
                    event.Track = track;
                    event.Tracks = ~track;
                    event.Id = -node - 1;
                    event.Priority = 1;
                    event.Immediate = immediate;
                    event.Time = 0;
                    event.EndTime = 0;
                    D_003495C8->Events[0] = event;
                    D_003495C8->Events[1].Tracks = 0;
                }
            }
        }
    }
}

// Sends the tracks a mask selects to a node.
int PATH_branchto(int tracks, int node, signed char immediate)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return -0x12;
    }
    postBranch(tracks, node, immediate);
    D_003495C8 = 0;
    D_003495D3 = -1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_destroy__Fi);
#ifdef SKIP_ASM
// Descriptive name: takes the first track a handle selects from its project and closes its player.
static inline PATHTRACK* removeTrack(int trackhandle)
{
    PATHTRACK* track = 0;
    for (int i = 0; i < 4; i++) {
        if ((trackhandle & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 24; j++) {
                track = D_003495C8->Tracks[j];
                if (track && ((trackhandle >> j) & 1)) {
                    int player = track->Sound;
                    D_003495C8->Tracks[j] = 0;
                    func_00223450(player);
                    if (PATH_numtracks(0x1000000 << i) == 0) {
                        D_003495C8->Map = 0;
                    }
                    return track;
                }
            }
        }
    }
    return track;
}

// Partial (93.9%, SN compiler): retail clears track before the first test.
// Closes the first track a handle selects, frees its project when it was the last one, and shuts the player down when
// nothing is left. Returns the closed track.
int PATH_destroy(int trackhandle)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return 0;
    }
    PATHTRACK* track = removeTrack(trackhandle);
    int left = PATH_numtracks(0x0F000000);
    if (D_003495D0 != 0 && left == 0) {
        func_00223710();
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
    return reinterpret_cast<int>(track);
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_pause__FiSc);
#ifdef SKIP_ASM
// Pauses or resumes the tracks a mask selects; -1 also pauses the whole library.
void PATH_pause(int tracks, signed char pause)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return;
    }
    if (static_cast<unsigned int>(tracks) == 0xFFFFFFFF) {
        D_003495D1 = pause;
    }
    for (int i = 0; i < 4; i++) {
        if ((tracks & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 24; j++) {
                PATHTRACK* track = D_003495C8->Tracks[j];
                if (track && ((tracks >> j) & 1)) {
                    func_00223B78(track->Sound, pause);
                    track->Paused = pause;
                }
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_stop__Fi);
#ifdef SKIP_ASM
// Stops every track of the projects a mask selects.
void PATH_stop(int tracks)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if ((tracks & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 24; j++) {
                PATHTRACK* track = D_003495C8->Tracks[j];
                if (track) {
                    func_00223C40(track->Sound);
                    track->Levels[0].Node = -1;
                }
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_volume__FiSc);
#ifdef SKIP_ASM
// Sets the volume percent of the tracks a mask selects; -1 also sets it for new tracks.
void PATH_volume(int tracks, signed char scale)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return;
    }
    if (scale > 100) {
        scale = 100;
    }
    if (scale < 0) {
        scale = 0;
    }
    if (static_cast<unsigned int>(tracks) == 0xFFFFFFFF) {
        D_003495D2 = scale;
    }
    for (int i = 0; i < 4; i++) {
        if ((tracks & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 24; j++) {
                PATHTRACK* track = D_003495C8->Tracks[j];
                if (track && ((tracks >> j) & 1)) {
                    track->Volume = scale;
                    func_00223B70(track->Sound, track->Levels[0].Level * scale / 100);
                }
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C0AF8", PATH_fade__Fiii);
#ifdef SKIP_ASM
// Fades the tracks a mask selects to a level, which their volume percents scale.
void PATH_fade(int tracks, int volume, int milliseconds)
{
    if (D_003495D0 == 0 || D_003495D3 >= 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if ((tracks & (0x1000000 << i)) && PATHI_switchproject(i) >= 0) {
            for (int j = 0; j < 24; j++) {
                PATHTRACK* track = D_003495C8->Tracks[j];
                if (track && ((tracks >> j) & 1)) {
                    func_00223AC0(track->Sound, volume * track->Volume / 100, milliseconds);
                }
            }
        }
    }
    D_003495C8 = 0;
    D_003495D3 = -1;
}
#endif
