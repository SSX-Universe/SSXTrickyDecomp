#ifndef FE_FE3DSCENELIST_H
#define FE_FE3DSCENELIST_H

#include "ui/uilistops.h"

// The list of the front end's 3D things (RTTI cFE3DScene, derived from cList; at 0x80 of cFE3D). Size 0x24; its two slots
// are cList's. A header of its own, with a descriptive file name: retail's file of its functions writes the type names of
// this class and of the list operators, but none of bx/appman.h, which fe/fe3dscene.h needs.
class cFE3DScene : public cList {
public:
    virtual ~cFE3DScene() {}
    // Descriptive name: Destroys everything in the scene.
    void destroyThings();
    // Descriptive name: Draws the scene's things, starting from the identity matrix.
    void render(); // draws the things
    // Descriptive name: Draws the text of the scene's things.
    void renderText(); // draws their text
    // Descriptive name: Updates the scene's things.
    void update(); // updates them
};

// Finds a thing by the hash of its name.
// Descriptive name: Finds a thing in a list by the hash of its name.
cListNode* findByHashName(cList* list, unsigned int hash);

#endif /* FE_FE3DSCENELIST_H */
