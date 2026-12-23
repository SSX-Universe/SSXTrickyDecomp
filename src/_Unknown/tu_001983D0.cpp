#include "common.h"
#ifdef SKIP_ASM
#include "path/pathsys.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001983D0", loadTrackPaths__8cPathSysPc);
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

INCLUDE_ASM("_Unknown/tu_001983D0", loadAIPaths__8cPathSysPc);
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

INCLUDE_ASM("_Unknown/tu_001983D0", func_00198688__8cPathSysP10cEventPath);

INCLUDE_ASM("_Unknown/tu_001983D0", func_001986D8__8cPathSysP7cAIPath);

INCLUDE_ASM("_Unknown/tu_001983D0", func_00198720);

INCLUDE_ASM("_Unknown/tu_001983D0", pathREAD_tInt32__FPiPCc);

INCLUDE_ASM("_Unknown/tu_001983D0", func_00198750__FPfPCc);

INCLUDE_ASM("_Unknown/tu_001983D0", func_00198768);

INCLUDE_ASM("_Unknown/tu_001983D0", func_001987D0);
