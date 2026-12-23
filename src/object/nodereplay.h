#ifndef OBJECT_NODEREPLAY_H
#define OBJECT_NODEREPLAY_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "ai/airefman.h"

// The replay helpers the controller nodes share (unnamed, defined in replay/replay.cpp). Each takes the frame
// twice. One declaration of each, here: scriptnode.h and railmannode.h both include this header.

// Reads a pointer back from the replay (stored relative to the level's data).
char* func_00192EC0(cBxReplayFrame* frame, cBxReplayFrame* frame2);
cAIUnknownRefItem* readReplayInstance(cBxReplayFrame* frame, cBxReplayFrame* frame2);
char* func_00192EF8(cBxReplayFrame* frame, cBxReplayFrame* frame2);
// Writes a pointed-to value of a node to the replay.
void func_00192FE8(cBxReplayFrame* frame, char* data, cBxReplayFrame* frame2);
void func_00193020(cBxReplayFrame* frame, char* data, cBxReplayFrame* frame2);
// Saves what an entry of the game's reference table (the node at 0xE4 of a script node) holds.
void writeReplayInstance(cBxReplayFrame* frame, cBxObjNode* node, cAIUnknownRefItem* item, cBxReplayFrame* data);
void writeReplayInstance(cBxReplayFrame* frame, cAIUnknownRefItem* item, cBxReplayFrame* frame2);

#endif /* OBJECT_NODEREPLAY_H */
