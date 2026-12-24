#ifndef FE_FE3DSCENELIST_H
#define FE_FE3DSCENELIST_H

#include "ui/uilistops.h"

// Descriptive file name.
// The list of the front end's 3D things (RTTI name). Size 0x24.
class cFE3DScene : public cList {
public:
    virtual ~cFE3DScene() {}
    // Descriptive name: Destroys everything in the scene.
    void destroyThings();
    // Descriptive name: Draws the scene's things, starting from the identity matrix.
    void render();
    // Descriptive name: Draws the text of the scene's things.
    void renderText();
    // Descriptive name: Updates the scene's things.
    void update();
};

// Descriptive name: Finds a thing in a list by the hash of its name.
cListNode* findByHashName(cList* list, unsigned int hash);

#endif /* FE_FE3DSCENELIST_H */
