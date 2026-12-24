#ifndef SOUND_ICEPICK_WORLDSOUND_H
#define SOUND_ICEPICK_WORLDSOUND_H

#include "common.h"
#include "math/vector.h"
#include "math/vector2.h"
#include "object/counternode.h"

// The volume types (SSX 3's eAudioVolumeType, PSP names).
enum eAudioVolumeType {
    kAUDIO_VOLUME_SPHERE = 0,
    kAUDIO_VOLUME_ELLIPSE = 1,
    kAUDIO_VOLUME_CONE = 2,
    kAUDIO_VOLUME_AMBIENT = 3,
};

// One audio volume record. The records vary in size by type; names and layouts are SSX 3's (PSP names), and the sizes
// (0x1C, 0x30, 0x30, 0x18) are the same here.
struct tAudioVolume {
    /* 0x0 */ eAudioVolumeType m_eType;
    /* 0x4 */ int m_eTrigger;
};

struct tAudioVolumeSphere : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_fRadius;
    /* 0x18 */ float m_fDecayRate;
};

// Radii along m_f3dir and two axes at right angles to it.
struct tAudioVolumeEllipse : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_f3radius[3];
    /* 0x20 */ float m_f3dir[3];
    /* 0x2C */ float m_fDecayRate;
};

// Inside it when nearer than m_fRadius and within the cone around m_f3dir whose cosine is m_fcoscone.
struct tAudioVolumeCone : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_fRadius;
    /* 0x18 */ float m_f3dir[3];
    /* 0x24 */ float m_fDecayRate;
    /* 0x28 */ float m_fcoscone;
    /* 0x2C */ float m_fDropOff;
};

struct tAudioVolumeAmbient : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_fRadius;
};

// Descriptive name: moves cursor from a volume record of this type to the next one. Used by the three functions that go
// through an instance's records.
#define SKIP_AUDIO_VOLUME(cursor, type) \
    switch (type) { \
    case kAUDIO_VOLUME_SPHERE: \
        cursor += sizeof(tAudioVolumeSphere); \
        break; \
    case kAUDIO_VOLUME_ELLIPSE: \
        cursor += sizeof(tAudioVolumeEllipse); \
        break; \
    case kAUDIO_VOLUME_CONE: \
        cursor += sizeof(tAudioVolumeCone); \
        break; \
    case kAUDIO_VOLUME_AMBIENT: \
        cursor += sizeof(tAudioVolumeAmbient); \
        break; \
    }

// What tInstanceAudio points to (SSX 3 has a word more in front; the name is SSX 3's).
struct tInstanceAudioData {
    /* 0x0 */ int CollisionTrigger; // descriptive name: the tAudioTrigger of a collision with the instance
    /* 0x4 */ int NumVolumes;
    /* 0x8 */ char Volumes[1]; // the volume records
};

// An instance's audio. Size 8 (SSX 3's is a node of its octree; Tricky's is in a flat grid).
struct tInstanceAudio {
    /* 0x0 */ tInstanceRecord* Instance;
    /* 0x4 */ tInstanceAudioData* Data;
};

// The file's start. In the file an instance is its key and its data an offset (descriptive name).
struct tWorldAudioFile {
    /* 0x0 */ char m_cEndian; // SSX 3's name: 0 for a file this build can read
    /* 0x4 */ float Version; // must be 1.0f
    /* 0x8 */ int NumInstances;
    /* 0xC */ tInstanceAudio Instances[1];
};

// A link of a grid cell's list. Size 8 (descriptive name; "GRID NODES" is the allocation tag).
struct tAudioGridNode {
    /* 0x0 */ tInstanceAudio* Audio;
    /* 0x4 */ tAudioGridNode* Next;
};

// A cell of the audio grid. Size 0x14 (descriptive name; the allocation tag is "AudioTGroups").
struct tAudioGridCell {
    /* 0x00 */ t2Vector Min;
    /* 0x08 */ t2Vector Max;
    /* 0x10 */ tAudioGridNode* Head;
};

// The world's audio emitters, SSX 3's cWorldSound with a grid over the course instead of an octree. Size 0x34.
class cWorldSound {
public:
    cWorldSound(bool dynamicMode); // SSX 3's parameter; the constructor doesn't read it, and its one caller passes 0
    ~cWorldSound();
    // SSX 3's names.
    int InitWorldAudioFile(const char* name);
    void PurgeWorldAudioFile();
    int ResolveAudioFile();
    int CreateAudioGrid();
    void CalcInstAudioBoundingBox(tInstanceAudio* audio, t3Vector& min, t3Vector& max);
    void CalcAudioVolumeBox(tAudioVolume* volume, t3Vector& min, t3Vector& max);
    void AddInstanceToGrid(tInstanceAudio* audio);
    void TriggerWorldAudio(const t4Vector& position, int view);
    float CalculateVolume(float curve, float distance);

    /* 0x00 */ char* File;
    /* 0x04 */ int FileSize; // descriptive name
    /* 0x08 */ int NumInstances;
    /* 0x0C */ tInstanceAudio* Instances;
    /* 0x10 */ int Width; // in cells
    /* 0x14 */ int Height;
    /* 0x18 */ tAudioGridCell* Cells;
    /* 0x1C */ t2Vector Origin;
    /* 0x24 */ float CellSize;
    /* 0x28 */ int MaxNodes;
    /* 0x2C */ tAudioGridNode* Nodes;
    /* 0x30 */ int NumNodes;
};

#endif /* SOUND_ICEPICK_WORLDSOUND_H */
