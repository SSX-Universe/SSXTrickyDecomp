#include "common.h"
#ifdef SKIP_ASM
#include "path/pathsys.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001983D0", loadTrackPaths__8cPathSysPc);
#ifdef SKIP_ASM
// 97.4%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_001983D0", loadAIPaths__8cPathSysPc);
#ifdef SKIP_ASM
// 96.6%, see doc/problematic_functions.md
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
