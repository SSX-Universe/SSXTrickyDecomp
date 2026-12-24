#ifndef MAIN_GAMEDATARECORDS_H
#define MAIN_GAMEDATARECORDS_H

class tRecordEntry;
class tRecordTable;

// The record tables of main/gamedata.

// Descriptive name: the points shown to the player for points or a stat as they are kept, rounded. A macro, for the match.
#define SHOWN_POINTS(scaled) static_cast<int>((scaled) * 0.4f + 0.5f)

// Descriptive name: puts an entry in its place by its value; returns where, or 0 if it isn't good enough.
tRecordEntry* insertRecord(tRecordTable* table, int value, const tRecordEntry* entry);

#endif /* MAIN_GAMEDATARECORDS_H */
