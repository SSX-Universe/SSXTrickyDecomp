#ifndef OBJECT_ANIMRECORD_H
#define OBJECT_ANIMRECORD_H

// The animations and cameras of a loaded course.

// One piece of a channel: a cubic over a stretch of time (PSP names). Size 0x18.
struct tSegmentRecord {
    /* 0x00 */ float m_fvInv[4]; // the cubic's coefficients
    /* 0x10 */ float m_fStart;
    /* 0x14 */ float m_fEnd;
};

// One channel: its segments. Size 0x8.
struct tChannelRecord {
    /* 0x0 */ int m_NumSegments;
    /* 0x4 */ tSegmentRecord* m_pSegment; // an offset from the channel until the course is resolved
};

// Descriptive name: an entry of an animation's table of channels.
union tChannelRef {
    int Offset; // from the animation, until the course is resolved
    tChannelRecord* Pointer;
};

// An animation of an object or a camera.
struct tAnimRecord {
    /* 0x00 */ float StartValues[6]; // descriptive name: the first values of channels 0-5, the angles in degrees
    /* 0x18 */ int m_ChannelMask;
    /* 0x1C */ int m_NumChannels;
    /* 0x20 */ tChannelRef* m_pChannels; // an offset from the animation until resolved
};

// A camera of the course. The cameras follow each other, each starting with its length. The names are the resolver's
// debug strings.
struct tPS2Camera {
    /* 0x00 */ int Length;
    /* 0x04 */ float Translation[3];
    /* 0x10 */ float Rotation[3];
    /* 0x1C */ int Type;
    /* 0x20 */ int FocalLength;
    /* 0x24 */ float AspectRatio;
    /* 0x28 */ float Aperture[2];
    /* 0x30 */ float ClipPlane[2];
    /* 0x38 */ float InterestPoint[3];
    /* 0x44 */ float UpVector[3];
    /* 0x50 */ float AnimLength; // descriptive name: frames
    union {
        /* 0x54 */ int AnimationOffset; // from the camera, until the course is resolved
        /* 0x54 */ tAnimRecord* Animation;
    };
};

#endif /* OBJECT_ANIMRECORD_H */
