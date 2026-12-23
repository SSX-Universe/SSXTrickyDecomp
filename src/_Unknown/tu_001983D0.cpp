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
#ifdef SKIP_ASM
// The index of an event path, or -1 (SSX 3's getTrackPathIndex).
int cPathSys::func_00198688(cEventPath* path)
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

INCLUDE_ASM("_Unknown/tu_001983D0", func_001986D8__8cPathSysP7cAIPath);
#ifdef SKIP_ASM
// The index of an AI path, or -1 (SSX 3's getAIPathIndex).
int cPathSys::func_001986D8(cAIPath* path)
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

INCLUDE_ASM("_Unknown/tu_001983D0", pathREAD_t3Vector__FP8t3VectorPCc);
#ifdef SKIP_ASM
void pathREAD_t3Vector(t3Vector* dest, const char* src)
{
    if (reinterpret_cast<const char*>(dest) != src) {
        MEM_copy(dest, src, sizeof(t3Vector));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001983D0", pathREAD_tInt32__FPiPCc);
#ifdef SKIP_ASM
void pathREAD_tInt32(int* dest, const char* src)
{
    if (reinterpret_cast<const char*>(dest) != src) {
        MEM_copy(dest, src, sizeof(int));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001983D0", func_00198750__FPfPCc);
#ifdef SKIP_ASM
void func_00198750(float* dest, const char* src)
{
    if (reinterpret_cast<const char*>(dest) != src) {
        MEM_copy(dest, src, sizeof(float));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001983D0", _GLOBAL_$I$loadTrackPaths__8cPathSysPc);
#ifdef SKIP_ASM
static const t3Vector D_003CE268 = t3Vector(1.0f, 0.0f, 1.0f);
static const t3Vector D_003CE258 = t3Vector(0.5f, 0.0f, 0.5f);
static const t3Vector D_003CE248 = t3Vector(0.0f, 0.0f, 1.0f);
static const t3Vector D_003CE238 = t3Vector(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("_Unknown/tu_001983D0", func_001987D0__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_001987D0(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
