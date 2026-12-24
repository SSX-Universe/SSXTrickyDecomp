#ifndef UNKNOWN_TU_001F8C98_H
#define UNKNOWN_TU_001F8C98_H

#include "common.h"
#include "ui/overlayrecord.h"

// The pictures of the menus and the race display (unnamed; the application keeps it at 0x728, allocated as "shpMngr"). The
// texture files hold several shapes each, looked up by four-letter names. Only the members used are declared.
class cUnknown1F8C98 {
public:
    cUnknown1F8C98() : Unknown0004(0)
    {
        Unknown1610 = 0;
    }
    ~cUnknown1F8C98() {}

    // Set the pictures of one part of the game: which part of which texture each one shows (in _Unknown/tu_001F1520).
    void func_001F1520(); // none
    void func_001F1580(); // the menus'
    void func_001F4440(); // the race display's
    void func_001F7F28(); // the loading screens'

    // Give the shapes of a loaded file to the pictures; one function per file.
    void func_001F8C98(void* shapes);
    void func_001F9080(void* shapes);
    void func_001F93C8(void* shapes);
    void func_001F9550(void* shapes);
    void func_001F9608(void* shapes);
    void func_001F9660(void* shapes);
    void func_001F9798(void* shapes);

    // Load file `file` of the table and use it at once, or with `async` set only start loading it
    // (func_001F9D28 finishes).
    void func_001F9970(int file, int async);
    void func_001F99F8(int file, int async);
    void func_001F9A80(int file, int async);
    void func_001F9B08(int file, int async);
    void func_001F9B90(int file, int async);
    void func_001F9C18(int file, int async);

    tOverlayRecord* func_001F9E78(int index);
    // Descriptive name: Copies one picture's record to another.
    void copyPicture(int to, int from);
    void func_001F9EE8(int index, const tOverlayRecord& picture);
    void func_001F9F38(); // makes the textures that are replaced later

    /* 0x0000 */ int Unknown0000; // which of the functions above gets the file being loaded
    /* 0x0004 */ int Unknown0004; // the handle of the file being loaded, 0 for none
    /* 0x0008 */ tOverlayRecord Unknown0008[200];
    /* 0x15E8 */ int Unknown15E8[10]; // texture ids of the current file
    /* 0x1610 */ tOverlayRecord* Unknown1610;
};

// Finishes a load that was only started: 1 when nothing is left to load.
int func_001F9D28(void* pictures);

#endif /* UNKNOWN_TU_001F8C98_H */
