#ifndef UTIL_MODELNAMELIST_H
#define UTIL_MODELNAMELIST_H

// Descriptive file name.

// Descriptive name: a course in the list.
struct tModelNameEntry {
    /* 0x00 */ char Path[0x40]; // "data/models/<name>.big"
    /* 0x40 */ char Name[0x40]; // the name its files begin with
    /* 0x80 */ int Venue; // tVenue
};

// Descriptive name: the list of the courses and the files with their models.
class cModelNameList {
public:
    cModelNameList();
    ~cModelNameList();
    // Descriptive name: empties the list.
    void clear();
    // Descriptive name: returns the number of the entry with this name, or how many entries there are.
    int findName(const char* name);
    // Descriptive name: fills the list with the courses of gVenueRecords.
    int fill();
    // Descriptive name: returns an entry's file.
    char* getPath(int index);
    // Descriptive name: returns the number of a venue's entry, or -1.
    int findId(int venue);
    // Descriptive name: returns an entry's venue, at most COURSE_NONE.
    int getId(int index);

    /* 0x000 */ int NumEntries;
    /* 0x004 */ tModelNameEntry Entries[12];
};
// Descriptive name: returns the name that a course's files begin with.
const char* getModelEntryName(cModelNameList* list, int index);

#endif /* UTIL_MODELNAMELIST_H */
