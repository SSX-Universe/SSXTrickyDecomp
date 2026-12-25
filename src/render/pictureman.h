#ifndef RENDER_PICTUREMAN_H
#define RENDER_PICTUREMAN_H

#include "common.h"
#include "ui/overlayrecord.h"

// Which pictures a file has (our names).
enum ePictureSet {
    PICTURES_FRONT_END = 0,
    PICTURES_OVERLAY = 1,
    PICTURES_LOADING = 2,
    PICTURES_TRICK_PAGE = 3,
    PICTURES_TRICK_BOOK = 4,
    PICTURES_PROFILE = 5,
    PICTURES_DVD = 6,
};

// Descriptive names: how many pictures there are, how many textures a file has at most, and how many pictures are kept for
// textures that are replaced later.
#define NUM_PICTURES 200
#define MAX_PICTURE_TEXTURES 10
#define NUM_SPARE_PICTURES 10

// Descriptive name: the pictures of the menus and the race display. The texture files hold several shapes each, looked up by
// names of four letters.
class cPictureMan {
public:
    cPictureMan() : LoadHandle(0)
    {
        SparePictures = 0;
    }
    ~cPictureMan() {}

    // Descriptive names: set the pictures of one part of the game, that is which part of its texture each one shows
    // (render/picturecoords). The race display's are the overlay ones.
    void clearPictures();
    void placeFrontEndPictures();
    void placeOverlayPictures();
    void placeLoadingPictures();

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

    // Descriptive name: one of the pictures whose textures are replaced later.
    tOverlayPicture* getSparePicture(int index);
    // Descriptive name: Copies one picture's record to another.
    void copyPicture(int to, int from);
    // Descriptive name: sets a picture by its index.
    void setPicture(int index, const tOverlayPicture& picture);
    // Descriptive name: makes the textures that are filled from files later.
    void createSpareTextures();

    /* 0x0000 */ int LoadingSet; // which pictures the file being loaded is for
    /* 0x0004 */ int LoadHandle; // the handle of the file being loaded, 0 for none
    /* 0x0008 */ tOverlayPicture Pictures[NUM_PICTURES];
    /* 0x15E8 */ int TextureIds[MAX_PICTURE_TEXTURES]; // texture ids of the current file
    /* 0x1610 */ tOverlayPicture* SparePictures; // those of Pictures whose textures are replaced later
};

// Descriptive name: finishes a load in the background; 1 when nothing is left to load.
int finishPictureLoad(void* pictures);

#endif /* RENDER_PICTUREMAN_H */
