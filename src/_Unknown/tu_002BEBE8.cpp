#include "common.h"

#ifdef SKIP_ASM
#include "pathi.h"

// Descriptive name: a node of the selected project's map (the same steps are inlined all over the two units).
static inline PATHFINDNODE* getNode(int node)
{
    return reinterpret_cast<PATHFINDNODE*>(reinterpret_cast<int*>(D_003495C8->Map) + D_003495C8->NodeOffsets[node]);
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_error__FPCce);
#ifdef SKIP_ASM
// Stops the game; the message isn't printed in this build.
void PATHI_error(const char*, ...)
{
    D_003495D3 = 'B';
    func_002F5450(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_printf__FPce);
#ifdef SKIP_ASM
// Does nothing in this build.
void PATHI_printf(char*, ...)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_debugprintf__FPce);
#ifdef SKIP_ASM
// Does nothing in this build.
void PATHI_debugprintf(char*, ...)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_init__Fv);
#ifdef SKIP_ASM
int PATHI_init(void)
{
    if (D_003495D3 >= 0) {
        return -0x12;
    }
    for (int i = 0; i < 4; i++) {
        D_003495E0[i].Map = 0;
        for (int j = 0; j < 24; j++) {
            D_003495E0[i].Tracks[j] = 0;
        }
    }
    D_003495D0 = 1;
    D_003495D3 = -1;
    D_003495C8 = 0;
    D_003495D1 = 0;
    *D_00349D30 = 'P';
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_switchproject__Fi);
#ifdef SKIP_ASM
// Selects a project if it is loaded. Returns its number, or -1.
int PATHI_switchproject(int index)
{
    D_003495D3 = 0;
    if (static_cast<unsigned int>(index) < 4 && D_003495E0[index].Map) {
        D_003495C8 = &D_003495E0[index];
        D_003495D3 = index;
        return index;
    }
    D_003495D3 = -1;
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATH_shutdown__Fv);
#ifdef SKIP_ASM
int PATH_shutdown(void)
{
    PATH_destroy(-1);
    D_003495D0 = 0;
    D_003495D3 = -1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_gettrackptr__FUi);
#ifdef SKIP_ASM
// The track a handle names: a project bit and a track bit.
PATHTRACK* PATHI_gettrackptr(unsigned int trackhandle)
{
    unsigned int group = trackhandle & 0x0F000000;
    unsigned int bits = trackhandle & 0x00FFFFFF;
    for (int i = 0; i < 4; i++) {
        if ((0x1000000 << i) == group && D_003495E0[i].Map) {
            for (int j = 0; j < 24; j++) {
                if ((1 << j) == bits) {
                    return D_003495E0[i].Tracks[j];
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATH_numtracks__FUi);
#ifdef SKIP_ASM
// The number of open tracks in the projects a handle selects.
int PATH_numtracks(unsigned int trackhandle)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if ((trackhandle & (0x1000000 << i)) && D_003495E0[i].Map) {
            for (int j = 0; j < 24; j++) {
                if (D_003495E0[i].Tracks[j]) {
                    count++;
                }
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", func_002BEF08);
#ifdef SKIP_ASM
// Sets the player volume of the tracks a mask selects, or fades to it over half a second.
void func_002BEF08(int tracks)
{
    for (int i = 0; i < 24; i++) {
        PATHTRACK* track = D_003495C8->Tracks[i];
        if (track && ((tracks >> i) & 1) && track->Levels[0].Node >= 0) {
            int volume = track->Levels[0].Level * track->Volume / 100;
            if (track->Levels[0].Flags & 0x40) {
                func_00223AC0(track->Sound, volume, 500);
            } else {
                func_00223B70(track->Sound, volume);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_sampleoffset__Fi);
#ifdef SKIP_ASM
// The stream offset of a node's sample; 0 for a control node or a node out of range.
int PATHI_sampleoffset(int index)
{
    int result = 0;
    if (index < 0 || index >= D_003495C8->Map->NumNodes) {
        return 0;
    }
    PATHFINDNODE* node = getNode(index);
    if (node->Sample > 0) {
        result = D_003495C8->StreamRecords[node->Sample - 1].ByteOffset;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_nextnode__FsUc);
#ifdef SKIP_ASM
// Picks the node that follows a node for a selector value: the first branch whose range holds it, or -1. A track that
// loops the node uses its remaining loop count as the selector and counts it down.
short PATHI_nextnode(short node, unsigned char selector)
{
    short result = -1;
    PATHFINDNODE* record = getNode(node);
    PATHFINDBRANCH* branches = record->Branches;
    PATHTRACK* track = D_003495C8->Tracks[record->Track];

    if (track->LoopNode == node) {
        selector = track->LoopCount & 0x7F;
        if (record->LoopCount) {
            if (--track->LoopCount == -1) {
                track->LoopNode = -1;
            }
        }
    }
    for (short i = 0; i < record->NumBranches; i++) {
        if (selector >= branches[i].Low && branches[i].High >= selector) {
            result = branches[i].Node;
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_enternode__FssUc);
#ifdef SKIP_ASM
// Follows the path from a node through its control nodes to a node with a sample, and returns it.
short PATHI_enternode(short current, short target, unsigned char selector)
{
    short index = PATHI_routenode(current, target);
    PATHFINDNODE* node = getNode(index);
    PATHTRACK* track = D_003495C8->Tracks[node->Track];

    while (node->Sample <= 0) {
        if (node->Sample == 0) {
            track->NextNode = node;
            if (D_003495CC) {
                D_003495CC(D_003495D3, index);
            }
        } else if (node->Sample == -1) {
            if (node->LoopCount && index != track->LoopNode) {
                track->LoopCount = node->LoopCount;
                track->LoopNode = index;
            }
        }
        index = PATHI_routenode(current, PATHI_nextnode(index, selector));
        node = getNode(index);
    }
    return PATHI_routenode(current, index);
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_routenode__Fii);
#ifdef SKIP_ASM
// Maps a node through the route list of node index: a list of (from, to) pairs.
int PATHI_routenode(int index, int value)
{
    if (index < 0) {
        return value;
    }
    PATHPROJECT* project = D_003495C8;
    int list = reinterpret_cast<PATHFINDNODE*>(reinterpret_cast<int*>(project->Map) + project->NodeOffsets[index])->Route;
    if (!list) {
        return value;
    }
    int start = project->RouteOffsets[list - 1];
    int count = project->RouteOffsets[list] - start;
    int* pairs = reinterpret_cast<int*>(project->Map) + start;
    for (int i = 0; i < count; i++) {
        int pair = pairs[i];
        if (value == pair >> 16) {
            value = pair & 0xFFFF;
        }
    }
    return value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", func_002BF320);
#ifdef SKIP_ASM
// Looks up what an event does to a track, in the section of the node the track plays (or, when it plays none, the
// first playing track's). Returns the table index.
short func_002BF320(short event, short track, PathLevel* level)
{
    PATHFINDNODE* node = 0;
    if (D_003495C8->Tracks[track] && D_003495C8->Tracks[track]->Levels[0].Node >= 0) {
        node = getNode(D_003495C8->Tracks[track]->Levels[0].Node);
    }
    int index = track * D_003495C8->Map->NumSections * D_003495C8->Map->NumEvents + event * D_003495C8->Map->NumSections;
    for (track = 0; !node && track < 24; track++) {
        if (D_003495C8->Tracks[track] && D_003495C8->Tracks[track]->Levels[0].Node >= 0) {
            node = getNode(D_003495C8->Tracks[track]->Levels[0].Node);
        }
    }
    if (node) {
        index += node->Section & 0x7F;
    }
    *level = D_003495C8->Levels[D_003495C8->EventLevels[index]];
    if (level->Node >= 0) {
        node = getNode(level->Node);
        if (node->Section & 0x80) {
            level->Flags |= 4;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", func_002BF490);
#ifdef SKIP_ASM
// Gets what an event does to a track; level is left alone when it changes nothing. Returns the node, or -1.
short func_002BF490(short event, PATHTRACK* track, PathLevel* level)
{
    PathLevel found;
    if (func_002BF320(event, track->Track, &found) < 0) {
        return -1;
    }
    if ((found.Flags & 3) || found.Level >= 0) {
        *level = found;
    }
    return found.Node;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", func_002BF508);
#ifdef SKIP_ASM
// Runs the first event of the queue on a track. Returns the track's node, or -1 when nothing was queued.
int func_002BF508(int index)
{
    int part = 1;
    int result = 0;
    short event = D_003495C8->Events[0].Id;
    PATHTRACK* track = D_003495C8->Tracks[index];
    PATHFINDNODE* node;
    short target;
    PATHTRACK save = *track;
    PathLevel old = track->Levels[0];
    PathLevel level = old;
    level.Flags = 0;

    if (event < 0) {
        target = -event - 1;
        node = getNode(target);
        track->Levels[0].Node = PATHI_enternode(track->Levels[0].Node, target, track->Controller);
        result = PATHI_queuenode(track, D_003495C8->Events[0].Immediate);
        if (node->Sample == 0) {
            track->NextNode = node;
        }
    } else {
        target = func_002BF490(event, track, &level);
        if (level.Level >= 0) {
            if (level.Flags & 4) {
                track->Levels[1].Flags = 0;
                track->Levels[1].Node = -1;
                track->Event = -1;
            } else {
                track->Levels[0].Level = level.Level;
                track->Event = event;
                track->Levels[1] = old;
            }
        }
        if (level.Flags & 0x40) {
            track->Levels[0].Flags |= 0x40;
        }
        if (!(level.Flags & 3)) {
            result = -1;
        } else {
            track->EndTime = 0;
            track->Unknown07 = 0;
            if (target >= 0) {
                if (level.Flags & 4) {
                    track->Levels[1].Flags = 0;
                    track->Levels[1].Node = -1;
                    track->Event = -1;
                } else {
                    track->Levels[1].Flags = track->NextNode ? 1 : 2;
                    track->Event = event;
                    track->Levels[1].Node = target;
                }
                target = PATHI_enternode(track->Levels[0].Node, target, track->Controller);
            }
            if (target >= 0) {
                node = getNode(target);
                if (index != D_003495C8->MasterTrack) {
                    part = PATHI_calcwaitbeat(node, track->NextNode, &track->EndTime);
                }
                if (track->EndTime > 0) {
                    track->EndTime += func_00223158();
                    if (D_003495C8->Events[0].EndTime < track->EndTime) {
                        D_003495C8->Events[0].EndTime = track->EndTime;
                    }
                }
                track->Levels[0].Node = target;
                track->Part = part;
                if (track->EndTime == 0) {
                    result = PATHI_queuenode(track, D_003495C8->Events[0].Immediate);
                }
            } else {
                if (track->Levels[0].Flags & 0x40) {
                    return -1;
                }
                if (old.Node >= 0) {
                    if (D_003495C8->Events[0].Immediate) {
                        func_00223C40(track->Sound);
                    } else if (D_003495C8->Events[0].Time < D_003495C8->Events[0].EndTime) {
                        D_003495C8->Events[0].Time = D_003495C8->Events[0].EndTime;
                        *track = save;
                        return -1;
                    }
                }
                track->NextNode = 0;
                track->Request = -1;
                track->Levels[0].Node = -1;
            }
        }
    }
    D_003495C8->Events[0].Tracks |= 1 << track->Track;
    if (result < 0) {
        if (level.Level < 0) {
            *track = save;
        }
        return -1;
    }
    return track->Levels[0].Node;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", func_002BFA78);
#ifdef SKIP_ASM
// Takes the tracks that an event changed back to what they did before it.
void func_002BFA78(short event)
{
    for (int i = 0; i < 24; i++) {
        PATHTRACK* track = D_003495C8->Tracks[i];
        if (track && track->NextNode && event >= 0 && track->Event == event) {
            int volume = track->Levels[1].Level & 0x7F;
            func_00223B70(track->Sound, volume * track->Volume / 100);
            track->Levels[0].Level = volume;
            if (track->Levels[1].Flags & 2) {
                track->Request = -1;
                track->Levels[0].Node = -1;
                track->EndTime = 0;
                track->NextNode = 0;
            } else if (track->Levels[1].Flags & 1) {
                track->Levels[0].Node = PATHI_enternode(0, track->Levels[1].Node, track->Controller);
                track->Levels[0].Flags = track->Levels[1].Flags;
                track->Part = 1;
                track->EndTime = 0;
                PATHI_queuenode(track, 0);
            }
            track->Event = -1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_seeknextnode__Fi);
#ifdef SKIP_ASM
// Moves a track on to its next part or node and queues it. The track is restored when queueing fails.
void PATHI_seeknextnode(int index)
{
    short next = -1;
    int part = 1;
    PATHTRACK* track = D_003495C8->Tracks[index];
    PATHTRACK save = *track;
    PATHFINDNODE* node = getNode(track->Levels[0].Node);

    if (track->Part > 0 && node->Bars >= track->Part) {
        next = track->Levels[0].Node;
        part = track->Part;
    } else if (track->Levels[0].Node >= 0) {
        next = PATHI_nextnode(track->Levels[0].Node, track->Controller);
    }
    if (next >= 0) {
        next = PATHI_enternode(track->Levels[0].Node, next, track->Controller);
    }
    track->Part = part;
    track->EndTime = 0;
    track->Levels[0].Node = next;
    if (PATHI_queuenode(track, 0) < 0) {
        *track = save;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_queuenode__FP9PATHTRACKSc);
#ifdef SKIP_ASM
// Queues a track's current node, or its next part, on the track's stream. Returns the stream request, or 0 when the
// track has no node.
int PATHI_queuenode(PATHTRACK* track, signed char purge)
{
    int priority = 100;
    int now = func_00223158();
    int part;

    if (track->Levels[0].Node >= 0) {
        int left = func_002235A0(track->Sound);
        unsigned char volume;
        if (track->Latency >= 50) {
            if (left <= 0) {
                track->StartTime = now + track->Latency;
                if (track->EndTime > 0) {
                    track->StartTime = track->EndTime;
                }
                priority = -1;
            }
            track->Part = 0;
        } else if (track->Part == 0) {
            track->Part = 1;
        }
        part = track->Part;
        if (D_003495C8->Events[0].Tracks && left) {
            volume = 0xFF;
        } else {
            volume = track->Levels[0].Level * track->Volume / 100;
        }
        track->Request = pathxSND_play(track->Sound, priority, track->Path, PATHI_sampleoffset(track->Levels[0].Node), volume,
                                       track->Part, purge);
        if (track->Latency < 50) {
            PATHFINDNODE* node = getNode(track->Levels[0].Node);
            track->PartLength = D_003495C8->StreamRecords[node->Sample - 1].Duration;
            if (node->Bars) {
                track->PartLength /= node->Bars;
            }
            track->EndTime = (now + track->PartLength + left) / 10 * 10;
            track->StartTime = 0;
            if (track->Part++ >= node->Bars) {
                track->Part = 0;
            }
        } else {
            track->PartLength = 0;
        }
    } else {
        track->Request = -1;
        if (track->NextNode) {
            func_002BFA78(track->Event);
        }
        return 0;
    }
    if (track->Request >= 0) {
        track->Requests[track->NextRequest].Request = track->Request;
        track->Requests[track->NextRequest].Node = track->Levels[0].Node;
        track->Requests[track->NextRequest].Part = part;
        track->NextRequest++;
        if (track->NextRequest >= track->NumRequests) {
            track->NextRequest = 0;
        }
    }
    return track->Request;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_calcwaitbeat__FP12PATHFINDNODET0Pi);
#ifdef SKIP_ASM
// Partial (98.4%, SN compiler): retail also divides position by beat before adding the latency and drops the result.
// Works out how long the target node has to wait to start on a beat of the master track, by the sync mode of node.
// Returns the part of the target to start with.
int PATHI_calcwaitbeat(PATHFINDNODE* target, PATHFINDNODE* node, int* wait)
{
    int result = 1;
    int position;
    int left;

    *wait = 0;
    if (D_003495C8->MasterTrack < 0) {
        return 0;
    }
    PATHTRACK* track = D_003495C8->Tracks[D_003495C8->MasterTrack];
    if (!track->NextNode || !node->Sync) {
        return 0;
    }
    PATHFINDNODE* playing = getNode(track->Levels[0].Node);
    PathStreamRecord record = D_003495C8->StreamRecords[playing->Sample - 1];
    PathStreamRecord targetRecord = D_003495C8->StreamRecords[target->Sample - 1];
    int beat = record.Duration;
    if (playing->Bars) {
        beat /= playing->Bars * playing->Beats;
    }
    int bar = record.Duration / playing->Beats;
    int targetBeat = targetRecord.Duration;
    if (target->Bars) {
        targetBeat /= target->Bars * target->Beats;
    }
    func_00223780(track->Sound, &position, &left);
    if (position < 0 || left < 0) {
        return 0;
    }
    if (track->PartLength) {
        if (track->Part) {
            int parts = reinterpret_cast<PATHFINDNODE*>(reinterpret_cast<int*>(D_003495C8->Map) +
                                                        D_003495C8->NodeOffsets[track->Levels[0].Node])->Bars -
                        (track->Part - 1);
            left += parts * track->PartLength;
        }
        position = record.Duration - left;
    }
    PATHTRACK* targetTrack = D_003495C8->Tracks[target->Track];
    signed char sync = node->Sync;
    position += targetTrack->Latency;
    if (sync == 0x7F) {
        *wait = left - targetRecord.Duration;
        while (*wait < targetTrack->Latency) {
            *wait += record.Duration;
        }
    } else if (sync == -1) {
        position %= targetRecord.Duration;
        int part = position / targetBeat;
        result = part + 2;
        *wait = part * targetBeat + targetBeat - position;
    } else if (playing->Bars && node->SyncStart && node->SyncStep) {
        beat = static_cast<int>(beat * (static_cast<double>(playing->Sync) / node->Sync));
        int phase = position % bar;
        int start = (node->SyncStart - 1) * beat;
        *wait = -phase;
        if (start > 0) {
            *wait += start;
        }
        while (*wait < 0) {
            *wait += node->SyncStep * beat;
        }
        *wait += position - phase;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_servicetask__Fv);
#ifdef SKIP_ASM
// Whether a track plays a node (SSX 3's IsValidTrack).
static inline int isValidTrack(PATHTRACK* track)
{
    return track->Levels[0].Node >= 0 && track->NextNode != 0;
}

// Descriptive name: how long a time is ahead, 0 when it isn't set (inlined in both service functions).
static inline int timeUntil(unsigned int time, int now)
{
    int wait = time - now;
    if (!time) {
        wait = 0;
    }
    return wait;
}

// Partial (97.1%, SN compiler): the loop that moves the event queue steps two offsets in retail, one here.
// Services the projects' tracks: releases the ones on hold, runs the first event on the tracks it is due on, and
// queues the next node of the tracks that are about to run out.
void PATHI_servicetask(void)
{
    int now = 0;

    if (D_003495D0 && !D_003495D1 && D_003495D3 < 0) {
        for (int i = 0; i < 4; i++) {
            if (PATHI_switchproject(i) < 0) {
                continue;
            }
            PATHTRACK* track;
            int valid;
            int j;
            PATHEVENT* event = &D_003495C8->Events[0];
            D_003495C8->MasterTrack = -1;
            D_003495C8->MasterPosition = 0;
            // The master track: the playing track with the largest latency.
            for (j = 0; j < 24; j++) {
                track = D_003495C8->Tracks[j];
                if (track && !track->Paused) {
                    valid = isValidTrack(track);
                    if (valid && D_003495C8->MasterPosition < track->Latency) {
                        D_003495C8->MasterPosition = track->Latency;
                        D_003495C8->MasterTrack = j;
                    }
                }
            }
            for (j = 0; j < 24; j++) {
                track = D_003495C8->Tracks[j];
                if (!track || track->Paused) {
                    continue;
                }
                now = func_00223158();
                int end = now + track->Latency;
                valid = isValidTrack(track);
                int pending = event->Tracks && ((event->Tracks >> j) & 1) == 0;
                if (pending && (event->Immediate || event->Time)) {
                    int wait = timeUntil(event->Time, end);
                    if (D_003495C8->ServiceStep >= wait) {
                        if (func_002BF508(j) < 0) {
                            continue;
                        }
                        valid = 1;
                    }
                }
                if (!valid) {
                    continue;
                }
                if (track->StartTime) {
                    if (now >= track->StartTime) {
                        func_00223A90(track->Sound, 0);
                        track->StartTime = 0;
                    }
                    continue;
                }
                if (!func_002234E0(track->Sound)) {
                    continue;
                }
                int left = func_002235A0(track->Sound);
                if (pending && !event->Immediate) {
                    int nodeLeft = left;
                    if (track->PartLength && track->Part) {
                        int parts = reinterpret_cast<PATHFINDNODE*>(reinterpret_cast<int*>(D_003495C8->Map) +
                                                                    D_003495C8->NodeOffsets[track->Levels[0].Node])->Bars -
                                    (track->Part - 1);
                        nodeLeft = parts * track->PartLength + left;
                    }
                    unsigned int due = now + nodeLeft;
                    if (event->Track == j || due < event->Time || (event->Time == 0 && D_003495C8->MasterTrack == j)) {
                        event->Time = due;
                        event->Track = j;
                    }
                }
                int waiting;
                if (track->EndTime > 0) {
                    end += track->Latency >= 50 ? D_003495C8->ServiceStep : D_003495C8->ServiceStepB;
                    waiting = end < track->EndTime;
                } else {
                    waiting = track->Latency < left;
                }
                if (waiting) {
                    continue;
                }
                if (pending && (!track->Part || !track->PartLength) && func_002BF508(j) >= 0) {
                    continue;
                }
                PATHI_seeknextnode(j);
            }
            if (event->Tracks == -1 && event->EndTime < now) {
                func_002BEF08(0xFFFFFF);
                for (int k = 0; k < 15; k++) {
                    D_003495C8->Events[k] = D_003495C8->Events[k + 1];
                }
                D_003495C8->Events[15].Tracks = 0;
            }
        }
        D_003495C8 = 0;
        D_003495D3 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATHI_servicetimer__Fv);
#ifdef SKIP_ASM
// Queues the next node of the low-latency tracks, except where an event is due soon.
void PATHI_servicetimer(void)
{
    if (D_003495D0 && !D_003495D1 && D_003495D3 < 0) {
        for (int i = 0; i < 4; i++) {
            if (PATHI_switchproject(i) < 0) {
                continue;
            }
            PATHTRACK* track;
            int valid;
            int j;
            PATHEVENT* event = &D_003495C8->Events[0];
            D_003495C8->MasterTrack = -1;
            D_003495C8->MasterPosition = 0;
            // The master track: the playing track with the largest latency.
            for (j = 0; j < 24; j++) {
                track = D_003495C8->Tracks[j];
                if (track && !track->Paused) {
                    valid = isValidTrack(track);
                    if (valid && D_003495C8->MasterPosition < track->Latency) {
                        D_003495C8->MasterPosition = track->Latency;
                        D_003495C8->MasterTrack = j;
                    }
                }
            }
            for (j = 0; j < 24; j++) {
                track = D_003495C8->Tracks[j];
                if (!track || track->Paused || track->Latency >= 50) {
                    continue;
                }
                int end = func_00223158() + track->Latency;
                valid = isValidTrack(track);
                int pending = D_003495C8->Events[0].Tracks && ((D_003495C8->Events[0].Tracks >> j) & 1) == 0;
                if (pending && (event->Immediate || event->Time)) {
                    int wait = timeUntil(event->Time, end);
                    if (D_003495C8->ServiceStep >= wait) {
                        continue;
                    }
                }
                if (!valid) {
                    continue;
                }
                int left = func_002235A0(track->Sound);
                if (track->EndTime > 0 ? end < track->EndTime : track->Latency < left) {
                    continue;
                }
                PATHI_seeknextnode(j);
            }
        }
        D_003495C8 = 0;
        D_003495D3 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002BEBE8", PATH_version__Fv);
#ifdef SKIP_ASM
char* PATH_version(void)
{
    return D_00349D30;
}
#endif
