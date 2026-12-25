#ifndef OBJECT_NODEREPLAY_H
#define OBJECT_NODEREPLAY_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "ai/airefman.h"

// How the object nodes save what they point to (replay/replay.cpp). The first parameter is not used.

// Reads a reference to an instance, 0 for none.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* frame);
void writeReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, tInstanceRecord* instance, cBxReplayFrame* frame);
void writeReplayInstance(cBxReplayFrame* unused, tInstanceRecord* instance, cBxReplayFrame* frame);
// Descriptive names: the pointer to the data a node was made from. It is saved as an offset from the course's scripts.
char* readReplayEmitterData(cBxReplayFrame* unused, cBxReplayFrame* frame);
char* readReplayNodeData(cBxReplayFrame* unused, cBxReplayFrame* frame);
void writeReplayEmitterData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* frame);
void writeReplayNodeData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* frame);

#endif /* OBJECT_NODEREPLAY_H */
