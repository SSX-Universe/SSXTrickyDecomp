#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
// Retail's type names at the end of .rodata (0x38C2B0) show these two headers, in this order.
#include "object/objunknown346488.h"
#include "bx/appman.h"
#endif
#include "filesys_internal.h"
#include "path/pathsys.h"
#ifdef SKIP_ASM
#include "realmem.h"
#endif

INCLUDE_ASM("path/pathsys", loadPaths__8cPathSysPCc);
#ifdef SKIP_ASM
// Loads the path file: a version, then blocks of a type (0 the riders' paths, 1 the event paths), a size and the
// contents.
void cPathSys::loadPaths(const char* fileName)
{
    NumAIPaths = 0;
    NumTrackPaths = 0;
    char* data = static_cast<char*>(FILE_loadpack(fileName, 0));
    Data = data;
    int value;
    pathREAD_tInt32(&value, data);
    data += 4;
    pathREAD_tInt32(&value, data);
    data += 4;
    int numBlocks = value;
    for (int i = 0; i < numBlocks; i++) {
        pathREAD_tInt32(&value, data);
        data += 4;
        int type = value;
        pathREAD_tInt32(&value, data);
        data += 4;
        int size = value;
        if (type == 0) {
            loadAIPaths(data);
        }
        if (type == 1) {
            loadTrackPaths(data);
        }
        data += size;
    }
}
#endif

INCLUDE_ASM("path/pathsys", purgePaths__8cPathSys);
#ifdef SKIP_ASM
void cPathSys::purgePaths()
{
    delete[] AIPaths;
    AIPaths = 0;
    delete[] TrackPaths;
    TrackPaths = 0;
    delete[] Data;
    Data = 0;
}
#endif

INCLUDE_ASM("path/pathsys", getMainPath__8cPathSys);
#ifdef SKIP_ASM
cEventPath* cPathSys::getMainPath()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("path/pathsys", getStartPath__8cPathSysi);
#ifdef SKIP_ASM
cAIPath* cPathSys::getStartPath(int index)
{
    return StartPaths[index];
}
#endif

INCLUDE_ASM("path/pathsys", getNearResetPaths__8cPathSysRC6t4vectPP7cAIPathi);
#ifdef SKIP_ASM
// SSX 3's getNearResetPaths.
int cPathSys::getNearResetPaths(const t4vect& position, cAIPath** paths, int count)
{
    return getNearAIPaths(position, paths, count, 1);
}
#endif

INCLUDE_ASM("path/pathsys", getNearAIPaths__8cPathSysRC6t4vectPP7cAIPathii);
#ifdef SKIP_ASM
// Fills paths with up to maxPaths AI paths: first those position is within, then the nearest others. With
// resetOnly, paths that aren't reset paths are left out of the first pass and ranked as taken (SSX 3's
// getNearAIPaths).
int cPathSys::getNearAIPaths(const t4vect& position, cAIPath** paths, int maxPaths, int resetOnly)
{
    if (NumAIPaths < maxPaths) {
        maxPaths = NumAIPaths;
    }
    float distances[200];
    int count = 0;
    int i;
    for (i = 0; i < NumAIPaths; i++) {
        distances[i] = AIPaths[i].getProximity(position);
        if (resetOnly && !AIPaths[i].IsResetPath) {
            distances[i] = 1e37f; // taken
        }
        if (distances[i] == 0.0f) {
            distances[i] = 1e37f;
            paths[count] = &AIPaths[i];
            count++;
            if (count == maxPaths) {
                break;
            }
        }
    }
    for (; count < maxPaths; count++) {
        float nearestDistance = distances[0];
        int nearest = 0;
        for (i = 1; i < NumAIPaths; i++) {
            if (distances[i] < nearestDistance) {
                nearestDistance = distances[i];
                nearest = i;
            }
        }
        distances[nearest] = 1e37f;
        paths[count] = &AIPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", getNearTrackPaths__8cPathSysRC6t4vectPP10cEventPathi);
#ifdef SKIP_ASM
// The event paths' version of getNearAIPaths (SSX 3's getNearTrackPaths).
int cPathSys::getNearTrackPaths(const t4vect& position, cEventPath** paths, int maxPaths)
{
    int wanted = maxPaths;
    if (NumTrackPaths < maxPaths) {
        wanted = NumTrackPaths;
    }
    float distances[50];
    int count = 0;
    int i;
    for (i = 0; i < NumTrackPaths; i++) {
        distances[i] = TrackPaths[i].getProximity(position);
        if (distances[i] == 0.0f) {
            distances[i] = 1e37f; // taken
            paths[count] = &TrackPaths[i];
            count++;
            if (count == wanted) {
                break;
            }
        }
    }
    for (; count < wanted; count++) {
        float nearestDistance = distances[0];
        int nearest = 0;
        for (i = 1; i < NumTrackPaths; i++) {
            if (distances[i] < nearestDistance) {
                nearestDistance = distances[i];
                nearest = i;
            }
        }
        distances[nearest] = 1e37f;
        paths[count] = &TrackPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", findTrackPathAt__8cPathSysP6t4vectf);
#ifdef SKIP_ASM
// The first event path that reaches a distance from the end of the course, with its position there, or 0.
cEventPath* cPathSys::findTrackPathAt(t4vect* position, float distance)
{
    float left = Unknown10->BaseDistanceLeft;
    if (distance > left) {
        distance = left;
    }
    for (int i = 0; i < NumTrackPaths; i++) {
        left = TrackPaths[i].BaseDistanceLeft - distance;
        if (left < 0.0f || TrackPaths[i].getLength() < left) {
            continue;
        }
        *position = TrackPaths[i].getPathPos(left, 0);
        return &TrackPaths[i];
    }
    return 0;
}
#endif

INCLUDE_ASM("path/pathsys", loadTrackPaths__8cPathSysPc);
#ifdef SKIP_ASM
// Reads the event paths, a count and then each path; returns the bytes used.
int cPathSys::loadTrackPaths(char* data)
{
    char* start = data;
    int count;
    pathREAD_tInt32(&count, data);
    data += 4;
    NumTrackPaths = count;
    TrackPaths = new ("EventPaths", 0) cEventPath[count];
    pathREAD_tInt32(&count, data);
    data += 4;
    Unknown10 = &TrackPaths[count];
    for (int i = 0; i < NumTrackPaths; i++) {
        data += TrackPaths[i].initPath(data);
    }
    return data - start;
}
#endif

INCLUDE_ASM("path/pathsys", loadAIPaths__8cPathSysPc);
#ifdef SKIP_ASM
// Reads the riders' paths: a count, the paths the starts use, then each path; returns the bytes used.
int cPathSys::loadAIPaths(char* data)
{
    char* start = data;
    int count;
    pathREAD_tInt32(&count, data);
    data += 4;
    NumAIPaths = count;
    pathREAD_tInt32(&count, data);
    data += 4;
    int starts = count;
    AIPaths = new ("AIPaths", 0) cAIPath[NumAIPaths];
    for (int i = 0; i < starts; i++) {
        pathREAD_tInt32(&count, data);
        data += 4;
        StartPaths[i] = &AIPaths[count];
    }
    for (int i = 0; i < NumAIPaths; i++) {
        data += AIPaths[i].initPath(data);
    }
    return data - start;
}
#endif

INCLUDE_ASM("path/pathsys", getTrackPathIndex__8cPathSysP10cEventPath);
#ifdef SKIP_ASM
// The index of an event path, or -1 (SSX 3's getTrackPathIndex).
int cPathSys::getTrackPathIndex(cEventPath* path)
{
    if (path) {
        for (int i = 0; i < NumTrackPaths; i++) {
            if (&TrackPaths[i] == path) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("path/pathsys", getAIPathIndex__8cPathSysP7cAIPath);
#ifdef SKIP_ASM
// The index of an AI path, or -1 (SSX 3's getAIPathIndex).
int cPathSys::getAIPathIndex(cAIPath* path)
{
    if (path) {
        for (int i = 0; i < NumAIPaths; i++) {
            if (&AIPaths[i] == path) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_t3Vector__FP8t3VectorPCc);
#ifdef SKIP_ASM
void pathREAD_t3Vector(t3Vector* dest, const char* src)
{
    if (reinterpret_cast<const char*>(dest) != src) {
        MEM_copy(dest, src, sizeof(t3Vector));
    }
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_tInt32__FPiPCc);
#ifdef SKIP_ASM
void pathREAD_tInt32(int* dest, const char* src)
{
    if (reinterpret_cast<const char*>(dest) != src) {
        MEM_copy(dest, src, sizeof(int));
    }
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_float__FPfPCc);
#ifdef SKIP_ASM
void pathREAD_float(float* dest, const char* src)
{
    if (reinterpret_cast<const char*>(dest) != src) {
        MEM_copy(dest, src, sizeof(float));
    }
}
#endif

INCLUDE_ASM("path/pathsys", _GLOBAL_$I$loadPaths__8cPathSysPCc);
#ifdef SKIP_ASM
// Descriptive name: a colour the file makes, unused here.
static const t3Vector PathSysMagenta = t3Vector(1.0f, 0.0f, 1.0f);
// Descriptive name: a colour the file makes, unused here.
static const t3Vector PathSysPurple = t3Vector(0.5f, 0.0f, 0.5f);
// Descriptive name: a colour the file makes, unused here.
static const t3Vector PathSysBlue = t3Vector(0.0f, 0.0f, 1.0f);
// Descriptive name: a colour the file makes, unused here.
static const t3Vector PathSysDarkBlue = t3Vector(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("path/pathsys", func_001987D0__FPv);

cPathSys gPaths;
