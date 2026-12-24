#ifndef CAMERA_CAMANIMATION_H
#define CAMERA_CAMANIMATION_H

#include "math/vector.h"
#include "camera/offlineobject.h"

// Descriptive name: an animation script's record in a file, the numbers of the animations, below zero after the last one.
struct tCamAnimationList {
    int Ids[1];
};

// The animations of a rider in a camera scene.
class CamAnimation : public cOfflineObject {
public:
    CamAnimation() {}
    CamAnimation(const char* name);
    CamAnimation(const char* name, const char* suffix);
    // Descriptive name: starts the first animation of a rider in the scene, at a place if there is one.
    void start(int rider, bool isPlaced, const t4Vector& position, float angle);
    // Descriptive name: goes to the next animation when one has ended, and starts again after the last.
    void update();
    // Descriptive name: whether the rider's animation has ended.
    bool isDone();

    /* 0x04 */ tCamAnimationList* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int IsPlaying;
    /* 0x14 */ int IsPlaced; // whether the rider is kept at the position
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Angle;
};

#endif /* CAMERA_CAMANIMATION_H */
