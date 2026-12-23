#include "common.h"
#include "filesys_internal.h"
#include "path/pathsys.h"

INCLUDE_ASM("_Unknown/tu_00197DA0", loadPaths__8cPathSysPCc);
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

INCLUDE_ASM("_Unknown/tu_00197DA0", purgePaths__8cPathSys);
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

INCLUDE_ASM("_Unknown/tu_00197DA0", func_00197EF0__8cPathSys);
#ifdef SKIP_ASM
cEventPath* cPathSys::func_00197EF0()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00197DA0", func_00197EF8__8cPathSysi);
#ifdef SKIP_ASM
cAIPath* cPathSys::func_00197EF8(int index)
{
    return StartPaths[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00197DA0", func_00197F08__8cPathSysRC6t4vectPP7cAIPathi);
#ifdef SKIP_ASM
// SSX 3's getNearResetPaths.
int cPathSys::func_00197F08(const t4vect& position, cAIPath** paths, int count)
{
    return func_00197F28(position, paths, count, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00197DA0", func_00197F28__8cPathSysRC6t4vectPP7cAIPathii);
#ifdef SKIP_ASM
// Fills paths with up to maxPaths AI paths: first those position is within, then the nearest others. With
// resetOnly, paths that aren't reset paths are left out of the first pass and ranked as taken (SSX 3's
// getNearAIPaths).
int cPathSys::func_00197F28(const t4vect& position, cAIPath** paths, int maxPaths, int resetOnly)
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

INCLUDE_ASM("_Unknown/tu_00197DA0", func_00198110__8cPathSysRC6t4vectPP10cEventPathi);

INCLUDE_ASM("_Unknown/tu_00197DA0", func_001982D0__8cPathSysP6t4vectf);
#ifdef SKIP_ASM
// The first event path that reaches a distance from the end of the course, with its position there, or 0.
cEventPath* cPathSys::func_001982D0(t4vect* position, float distance)
{
    float left = Unknown10->Unknown38;
    if (distance > left) {
        distance = left;
    }
    for (int i = 0; i < NumTrackPaths; i++) {
        left = TrackPaths[i].Unknown38 - distance;
        if (left < 0.0f || TrackPaths[i].getLength() < left) {
            continue;
        }
        *position = TrackPaths[i].getPathPos(left, 0);
        return &TrackPaths[i];
    }
    return 0;
}
#endif
