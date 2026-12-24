#ifndef UTIL_MODELNAMELIST_H
#define UTIL_MODELNAMELIST_H

// Descriptive file name.

// One model in the application's list. Size 0x84.
// Descriptive name: An entry of the list of the courses' model names.
struct tModelNameEntry {
    /* 0x00 */ char Path[0x40]; // "data/models/%s.big"
    /* 0x40 */ char Name[0x40];
    /* 0x80 */ int Unknown80;
};

// What the application keeps at 0x64: the list of the models' names. Size 0x634.
// Descriptive name: The list of the courses' model names.
class cModelNameList {
public:
    cModelNameList();
    ~cModelNameList();
    // Descriptive name: empties the list.
    void clear();
    // Descriptive name: the number of the entry with this name, or how many entries there are.
    int findName(const char* name);
    // Descriptive name: fills the list with the models of the character table.
    int fill();
    // Descriptive name: the file of an entry.
    char* getPath(int index);
    // Descriptive name: the number of the entry with this id, or -1.
    int findId(int value);
    // Descriptive name: the id of an entry, at most 13.
    int getId(int index);

    /* 0x000 */ int Unknown000; // how many entries are filled in
    /* 0x004 */ tModelNameEntry Unknown004[12];
};
// Descriptive name: the name of a model in the list.
const char* getModelEntryName(cModelNameList* list, int index);

#endif /* UTIL_MODELNAMELIST_H */
