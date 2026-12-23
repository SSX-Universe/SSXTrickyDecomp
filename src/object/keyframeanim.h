#ifndef OBJECT_KEYFRAMEANIM_H
#define OBJECT_KEYFRAMEANIM_H
// Inline functions have out-of-line copies in object/keyframeanim (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "replay/recordheader.h"

// The animation data in a loaded chunk (PSP names). Size 0x18.
struct tSegmentRecord {
    /* 0x00 */ float m_fvInv[4]; // the cubic's coefficients
    /* 0x10 */ float m_fStart;
    /* 0x14 */ float m_fEnd;
};

// One channel: its segments. Size 0x8.
struct tChannelRecord {
    /* 0x0 */ int m_NumSegments;
    /* 0x4 */ tSegmentRecord* m_pSegment;
};

// An animation. Only the members used by decompiled code are declared.
struct tAnimRecord {
    /* 0x00 */ float Unknown00[6]; // the first values of channels 0-5, the angles in degrees
    /* 0x18 */ int m_ChannelMask;
    /* 0x1C */ int m_NumChannels;
    /* 0x20 */ tChannelRecord** m_pChannels;
};

// Small methods over the segment and channel records (no data of their own).
class cAnimSegment : public tSegmentRecord {
public:
    // The segment's cubic at time, which is held inside the segment. SSX 3's returns the value; Tricky's stores it in
    // each branch (returned, cAnimFrame::update drops from a match to 92.2%).
    void getValue(const float time, float& value) const
    {
        if (time < m_fStart) {
            value = ((m_fvInv[0] * m_fStart + m_fvInv[1]) * m_fStart + m_fvInv[2]) * m_fStart + m_fvInv[3];
        } else if (m_fEnd < time) {
            value = ((m_fvInv[0] * m_fEnd + m_fvInv[1]) * m_fEnd + m_fvInv[2]) * m_fEnd + m_fvInv[3];
        } else {
            value = ((m_fvInv[0] * time + m_fvInv[1]) * time + m_fvInv[2]) * time + m_fvInv[3];
        }
    }
    bool checkTime(const float time) const { return m_fStart <= time && time < m_fEnd; }
    bool checkEndTime(const float time) const { return time < m_fEnd; }
};

class cAnimChannel : public tChannelRecord {
public:
    cAnimSegment* getSegment(int segnum) { return static_cast<cAnimSegment*>(&m_pSegment[segnum]); }
    // Steps seg to the segment holding time (the next one, else a search from the start); returns it.
    cAnimSegment* nextSegment(int& seg, const float time);
};

// What an animation frame saves to the replay (RTTI name). Size 0x8C.
class cAnimFrameState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Seg[16]; // each active channel's current segment
    /* 0x48 */ const tAnimRecord* AnimRecord;
    /* 0x4C */ float Vals[16];
};

// The current values of one keyframed animation (names from the SSX 3 decomp, which has the PSP names). Size
// 0x90 with the vtable pointer, which sits after the members (GCC 2.x layout).
class cAnimFrame : private cAnimFrameState {
public:
    // The base is private in retail's type info; the derived classes, the camera nodes and the front end read the last
    // two, and cMeshAnimFrame writes the header.
    using cAnimFrameState::StateSize;
    using cAnimFrameState::StateMarker;
    using cAnimFrameState::AnimRecord;
    using cAnimFrameState::Vals;

    cAnimFrame() { init(); }
    cAnimFrame(const tAnimRecord* record, float time);
    virtual ~cAnimFrame();
    virtual void update(float time);
    void init();
    // SSX 3 name; Tricky's also updates the animation to time.
    void setAnimRecord(const tAnimRecord* record, float time);
};

// A keyframed animation that also builds a transform matrix for a mesh.
class cMeshAnimFrame : public cAnimFrame {
public:
    cMeshAnimFrame() { init(); }
    cMeshAnimFrame(const tAnimRecord* record, float time);
    void transform(const t4Matrix& matrix); // PSP name
    void writeToReplayFrame(class cBxReplayFrame* data);
    void readFromReplayFrame(class cBxReplayFrame* data);
    virtual ~cMeshAnimFrame();
    virtual void update(float time);
    void init();
    const t4Matrix& getFrameMatrix() const { return FrameMatrix; } // PSP name

    /* 0x90 */ t4Matrix FrameMatrix;
};

// A keyframed camera animation.
class cCamAnimFrame : public cAnimFrame {
public:
    cCamAnimFrame() {} // inlined in the camera nodes, as in SSX 3
    cCamAnimFrame(const tAnimRecord* record, float time);
    virtual ~cCamAnimFrame();
    virtual void update(float time);
    // The time is ignored (the PSP build's linkonce version does the same).
    void setAnimRecord(tAnimRecord* record, float time);
    void getAngles(t3Vector& angles) const { angles = t3Vector(Vals[3], Vals[4], Vals[5]); } // channels 3-5
    void getPosition(t4Vector& position) const { position = t4Vector(Vals[0], Vals[1], Vals[2], 1.0f); } // channels 0-2
    void getFocalLength(float& focalLength) const; // channel 11
};

#endif /* OBJECT_KEYFRAMEANIM_H */
