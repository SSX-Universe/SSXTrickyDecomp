#ifndef UNKNOWN_TU_001F8C98_H
#define UNKNOWN_TU_001F8C98_H

#include "common.h"
#include "ui/overlayrecord.h"

// The pictures of the menus and the race display (the application keeps it at 0x728, allocated as "shpMngr"). The
// texture files hold several shapes each, looked up by four-letter names. Only the members used are declared.
// Descriptive name: The pictures of the menus and the race display.
class cPictureMan {
public:
    cPictureMan() : LoadHandle(0)
    {
        Unknown1610 = 0;
    }
    ~cPictureMan() {}

    // Set the pictures of one part of the game: which part of which texture each one shows (in _Unknown/tu_001F1520).
    void func_001F1520(); // none
    void func_001F1580(); // the menus'
    void func_001F4440(); // the race display's
    void func_001F7F28(); // the loading screens'

    // Give the shapes of a loaded file to the pictures; one function per file.
    // Descriptive name: gives the pictures of the front end their textures from a loaded file.
    void setFrontEndPictures(void* shapes);
    // Descriptive name: gives the pictures of the overlays their textures from a loaded file.
    void setOverlayPictures(void* shapes);
    // Descriptive name: gives the pictures of the loading screens their textures from a loaded file.
    void setLoadingPictures(void* shapes);
    // Descriptive name: puts the pictures of a trick book page into the textures kept for them.
    void setTrickPagePictures(void* shapes);
    // Descriptive name: puts the first picture of a file into the texture kept for the trick book.
    void setTrickBookPicture(void* shapes);
    // Descriptive name: puts the pictures of a rider's profile into the textures kept for them.
    void setProfilePictures(void* shapes);
    // Descriptive name: puts the pictures of the DVD content into the textures kept for them.
    void setDVDPictures(void* shapes);

    // Load file `file` of the table and use it at once, or with `async` set only start loading it
    // (finishPictureLoad finishes).
    // Descriptive name: loads the file for setFrontEndPictures, at once or in the background.
    void loadFrontEndPictures(int file, int async);
    // Descriptive name: loads the file for setOverlayPictures, at once or in the background.
    void loadOverlayPictures(int file, int async);
    // Descriptive name: loads the file for setLoadingPictures, at once or in the background.
    void loadLoadingPictures(int file, int async);
    // Descriptive name: loads the file for setTrickPagePictures, at once or in the background.
    void loadTrickPagePictures(int file, int async);
    // Descriptive name: loads the file for setTrickBookPicture, at once or in the background.
    void loadTrickBookPicture(int file, int async);
    // Descriptive name: loads the file for setProfilePictures, at once or in the background.
    void loadProfilePictures(int file, int async);

    tOverlayRecord* func_001F9E78(int index);
    // Descriptive name: Copies one picture's record to another.
    void copyPicture(int to, int from);
    // Descriptive name: sets a picture by its index.
    void setPicture(int index, const tOverlayRecord& picture);
    // Descriptive name: makes the textures that are filled from files later.
    void createSpareTextures(); // makes the textures that are replaced later

    /* 0x0000 */ int Unknown0000; // which of the functions above gets the file being loaded
    // Descriptive name: The handle of the texture file being loaded, 0 for none.
    /* 0x0004 */ int LoadHandle; // the handle of the file being loaded, 0 for none
    // Descriptive name: The pictures, each with its texture, size and texture coordinates.
    /* 0x0008 */ tOverlayRecord Pictures[200];
    // Descriptive name: The texture ids of the shapes in the file loaded last.
    /* 0x15E8 */ int TextureIds[10]; // texture ids of the current file
    /* 0x1610 */ tOverlayRecord* Unknown1610;
};

// Finishes a load that was only started: 1 when nothing is left to load.
// Descriptive name: finishes a load in the background.
int finishPictureLoad(void* pictures);

#endif /* UNKNOWN_TU_001F8C98_H */
