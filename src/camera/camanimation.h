#ifndef CAMERA_CAMANIMATION_H
#define CAMERA_CAMANIMATION_H

#include "math/vector.h"
#include "camera/offlineobject.h"

// A camera file's record of kind 1 (unnamed): the numbers of the animations, below zero after the last one.
struct tCamAnimationList {
    int Ids[1];
};

// CamAnimation derives from cOfflineObject (RTTI at 0x16DC68). Its vtable is at 0x37EE70.
class CamAnimation : public cOfflineObject {
public:
    CamAnimation() {}
    CamAnimation(const char* name);
    CamAnimation(const char* name, const char* suffix);
    // Descriptive name: starts the first animation of a rider in the scene, at a place if there is one.
    void start(int rider, bool flag, const t4Vector& position, float value);
    // Descriptive name: goes to the next animation when one has ended, and starts again after the last.
    void update();
    // Descriptive name: whether the rider's animation has ended.
    bool isDone();

    /* 0x04 */ tCamAnimationList* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Unknown30;
};

#endif /* CAMERA_CAMANIMATION_H */
