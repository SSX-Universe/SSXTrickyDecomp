#ifndef MAIN_GAMEDATARECORDS_H
#define MAIN_GAMEDATARECORDS_H

class tRecordEntry;
class tRecordTable;

// The record tables of main/gamedata.

// Descriptive name: the share of the points and stats, as they are kept, that the player is shown. It is rounded.
static const float kShownShare = 0.4f;

// Descriptive name: puts an entry in its place by its value; returns where, or 0 if it isn't good enough.
tRecordEntry* insertRecord(tRecordTable* table, int value, const tRecordEntry* entry);

#endif /* MAIN_GAMEDATARECORDS_H */
