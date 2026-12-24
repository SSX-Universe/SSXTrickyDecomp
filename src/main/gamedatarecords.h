#ifndef MAIN_GAMEDATARECORDS_H
#define MAIN_GAMEDATARECORDS_H

class tRecordEntry;
class tRecordTable;

// The record tables of main/gamedata.

// Puts an entry in its place by its value; returns where, or 0 if it isn't good enough.
// Descriptive name: puts an entry in its place in a table of bests.
tRecordEntry* insertRecord(tRecordTable* table, int value, const tRecordEntry* entry);

#endif /* MAIN_GAMEDATARECORDS_H */
