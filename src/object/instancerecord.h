#ifndef OBJECT_INSTANCERECORD_H
#define OBJECT_INSTANCERECORD_H

// The records of the instances and models of a loaded course.

#include "math/matrix.h"
#include "math/vector.h"
#include "object/materialrecord.h"

class cBxObjNode;
class cControllerNode;
struct tMeshQuadRecord;

// One mesh of a model. Size 0x18.
struct tModelMesh {
    /* 0x00 */ int Unknown00; // the parent mesh, -1 for none
    /* 0x04 */ tMeshQuadRecord* Data; // 0 for none
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ struct tAnimRecord* Unknown10; // its animation, 0 for none
    /* 0x14 */ const t4Matrix* Unknown14; // its place when it has no animation, 0 for none
};

// A model, as far as the controller nodes use it (the SSX 3 decomp's tModelRecord has a resource ID, then the
// mesh count, then the mesh table).
struct tModelRecord {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int m_iNumMeshes;
    union {
        /* 0x8 */ int m_iMeshes; // an offset until the course is resolved
        /* 0x8 */ tModelMesh* m_Meshes;
    };
    /* 0xC */ tMaterialBlockRecord* UnknownC; // the material block its instances are drawn with (renderModels)
    /* 0x10 */ int Unknown10; // flags; bit 0: a crowd
    /* 0x14 */ float Unknown14; // the length of its animation in 30ths of a second
    /* 0x18 */ t3Vector Unknown18; // the scale of the packed vertices
};

// Descriptive names: bits of tInstanceRecord::m_iFlags. The low half is the state while the course is played.
enum tInstanceFlags {
    INST_CAN_BE_HIT = 0x20, // the intersection tests skip an instance without it
    INST_SOLID = 0x80,      // it pushes back a rider who hits it
};

// A world instance, as far as the controller nodes use it (the SSX 3 decomp's tInstanceRecord; Tricky's is
// larger and laid out differently).
struct tInstanceRecord {
    /* 0x00 */ t4Matrix m_fmTransform;
    /* 0x40 */ t4Matrix Unknown40; // passed to the graphics manager as the model's animation matrices
    /* 0x80 */ char Unknown80[0x40];
    // An ID or offset in the file, a pointer once the course is resolved (a union in SSX 3 too: m_ModelID, m_pModel).
    union {
        /* 0xC0 */ int m_iModel;
        /* 0xC0 */ tModelRecord* m_Model;
    };
    // Descriptive names: the fences on either side, for a fence. Indices or -1 until the course is resolved, then 0 for none.
    union {
        /* 0xC4 */ int PrevInstanceIndex;
        /* 0xC4 */ tInstanceRecord* PrevInstance;
    };
    union {
        /* 0xC8 */ int NextInstanceIndex;
        /* 0xC8 */ tInstanceRecord* NextInstance;
    };
    /* 0xCC */ t3Vector m_fvMin; // the bounding box
    /* 0xD8 */ t3Vector m_fvMax;
    /* 0xE4 */ cControllerNode* m_pActiveNode; // the node driving the instance
    /* 0xE8 */ int m_iFlags;
    /* 0xEC */ struct tInstanceScripts* UnknownEC;
    union {
        /* 0xF0 */ int m_iMaterialBlock; // the block's number until the course is resolved
        /* 0xF0 */ tMaterialBlockRecord* m_MaterialBlock;
    };
    /* 0xF4 */ struct tInstanceAudio* Audio; // descriptive name: the sound code's record (sound/icepick/worldsound.h)

    // Descriptive name: where the transform puts the origin.
    t4Vector getPosition() const
    {
        t4Vector position = m_fmTransform.Rows[3];
        return position;
    }
};

#endif /* OBJECT_INSTANCERECORD_H */
