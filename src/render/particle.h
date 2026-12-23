#ifndef RENDER_PARTICLE_H
#define RENDER_PARTICLE_H

#include "math/vector.h"

struct tParticleData;

// A box from its lowest to its highest corner (SSX 3's, in its vector.h). Size 0x20.
struct tBoundBox {
    // Grows the box to take in the point.
    void add(const t4Vector& point)
    {
        if (point.x() < MinPoint.x()) {
            MinPoint.x() = point.x();
        }
        if (point.y() < MinPoint.y()) {
            MinPoint.y() = point.y();
        }
        if (point.z() < MinPoint.z()) {
            MinPoint.z() = point.z();
        }
        if (point.x() > MaxPoint.x()) {
            MaxPoint.x() = point.x();
        }
        if (point.y() > MaxPoint.y()) {
            MaxPoint.y() = point.y();
        }
        if (point.z() > MaxPoint.z()) {
            MaxPoint.z() = point.z();
        }
    }

    /* 0x00 */ t4Vector MinPoint;
    /* 0x10 */ t4Vector MaxPoint;
};

// The parameters and seeds of one static particle emitter, as the graphics manager draws it: slot 74 copies its 20
// quadwords into the packet. The layout and the names are SSX 3's (render/particle.h), whose version has one more
// quadword (SizeFinalDelta and three unused floats). Size 0x140.
struct tParticleEmitter {
    void init(int numParticles, int numBlur, float endTime, float blurStep, const t4Vector& force, float damp);
    void randomize();
    void setSize(float minSize, float maxSize);
    void setLife(float minLife, float maxLife);
    void setEternal();
    void setPoint(const t4Vector& point);
    void setLine(const t4Vector& start, const t4Vector& end);
    void setPlane(const t4Vector& center, const t4Vector& axis0, const t4Vector& axis1);
    void setMotion(const t4Vector& motion, float duration);
    void stopMotion();
    void setVelocity(const t4Vector& velocity, float spread);
    void setVelocity(const t4Vector& velocity, const t4Vector& range0, const t4Vector& range1, const t4Vector& range2);
    void setColour(const t4Vector& start, const t4Vector& end, const t4Vector& range0, const t4Vector& range1,
                   float duration);
    void setTime(float time);
    void step(float time);
    static float nextRand(float& seed); // returns the new seed (left in $f0)
    void stepContinous(float time);
    void calcBoundBox(tBoundBox& box);

    /* 0x00 */ int NumParticles;
    /* 0x04 */ int NumBlur;
    /* 0x08 */ float EndTime;
    /* 0x0C */ float TimeStep;
    /* 0x10 */ float SizeR;
    /* 0x14 */ float LifeR;
    /* 0x18 */ float Size0;
    /* 0x1C */ float Life0;
    /* 0x20 */ float BlurAlpha;
    /* 0x24 */ float BlurStep;
    /* 0x28 */ float SeedX0;
    /* 0x2C */ float SeedX1;
    /* 0x30 */ float SeedV0;
    /* 0x34 */ float SeedV1;
    /* 0x38 */ float SeedV2;
    /* 0x3C */ float Damp;
    /* 0x40 */ float SeedC0;
    /* 0x44 */ float SeedC1;
    /* 0x48 */ float SeedSize;
    /* 0x4C */ float SeedLife;
    /* 0x50 */ t4Vector Force;
    /* 0x60 */ t4Vector V0;
    /* 0x70 */ t4Vector Vr0;
    /* 0x80 */ t4Vector Vr1;
    /* 0x90 */ t4Vector Vr2;
    /* 0xA0 */ t4Vector Position;
    /* 0xB0 */ t4Vector Xr0;
    /* 0xC0 */ t4Vector Xr1;
    /* 0xD0 */ t4Vector Xi;
    /* 0xE0 */ t4Vector C0;
    /* 0xF0 */ t4Vector Cr0;
    /* 0x100 */ t4Vector Cr1;
    /* 0x110 */ t4Vector Ct;
    /* 0x120 */ t4Vector UpperUV;
    /* 0x130 */ t4Vector LowerUV;
};

#endif /* RENDER_PARTICLE_H */
