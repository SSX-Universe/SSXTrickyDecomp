#ifndef OBJECT_NODEREPLAY_H
#define OBJECT_NODEREPLAY_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "ai/airefman.h"

// How the object nodes save what they point to (replay/replay.cpp). The first parameter is not used.

// Reads a reference to an instance, 0 for none.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* data);
void writeReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, tInstanceRecord* item, cBxReplayFrame* data);
void writeReplayInstance(cBxReplayFrame* unused, tInstanceRecord* item, cBxReplayFrame* data);
// Descriptive names: the pointer to the data a node was made from. It is saved as an offset from the course's scripts.
char* readReplayEmitterData(cBxReplayFrame* unused, cBxReplayFrame* data);
char* readReplayNodeData(cBxReplayFrame* unused, cBxReplayFrame* data);
void writeReplayEmitterData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data);
void writeReplayNodeData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data);

#endif /* OBJECT_NODEREPLAY_H */
