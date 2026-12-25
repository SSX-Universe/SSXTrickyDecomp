// Descriptive file name. The rider's skeletons and models, apart from ai/ai.h: animation/boardermodel needs only these.
#ifndef AI_BOARDERMODEL_H
#define AI_BOARDERMODEL_H

#include "math/vector.h"
#include "math/matrix.h"
#include "ai/animbank.h"
#include "realmem.h"
#include "animation/boardermodel.h"

class cPlayerShadow;
class tSequenceAnim;
struct tARGB;
struct tCharModel;

// The joints of a rider's skeleton that the code asks for by number. Descriptive names, from what is done with each; which
// side of the body 0 and 1 are isn't known.
enum tRiderJoint {
    kRiderJoint_Spine1 = 1, // from the hips up
    kRiderJoint_Spine2 = 2,
    kRiderJoint_Spine3 = 3,
    kRiderJoint_Head = 4,
    kRiderJoint_Shoulder0 = 5,
    kRiderJoint_Elbow0 = 6,
    kRiderJoint_Wrist0 = 7,
    kRiderJoint_Hand0 = 8,
    kRiderJoint_Shoulder1 = 9,
    kRiderJoint_Elbow1 = 10,
    kRiderJoint_Wrist1 = 11,
    kRiderJoint_Hand1 = 12,
    kRiderJoint_Hip0 = 13,
    kRiderJoint_Knee0 = 14,
    kRiderJoint_Foot0 = 15,
    kRiderJoint_Hip1 = 16,
    kRiderJoint_Knee1 = 17,
    kRiderJoint_Foot1 = 18
};

// One of the skeletons the rider's animations move. All the names of this class and the next are descriptive.
class cBoarderSkeleton {
public:
    cBoarderSkeleton() : Scale(1.0f), PartId(-1), FirstMaskBit(0) {}
    // Removes all animations from the blend.
    void reset();
    // Adds an animation to the blend; mask has a bit for each joint it may move.
    void addAnim(tSequenceAnim* anim, float frame, float weight, float heading, bool isMirrored, int mask);
    // Mixes the animations into the joints, or into the morph targets without a skeleton.
    void mixAnimations();
    // Adds up the weights that the animations give the morph targets.
    void mixMorphs();
    // Mixes the animations into the angles and positions of the joints.
    void mixJoints();
    int getNumJoints() { return Joints ? NumJoints : 0; }
    // The first joint, which the rider turns about.
    t3Vector getMiddle() const { return JointPositions[0]; }
    void clearJointAngles() { MEM_fill(JointAngles, 0, sizeof(JointAngles)); }

    enum { kMaxJoints = 22, kMaxMorphs = 30, kMaxAnims = 10 };

    /* 0x000 */ t3Vector JointAngles[kMaxJoints];
    /* 0x108 */ t3Vector JointPositions[kMaxJoints];
    /* 0x210 */ float MorphWeights[kMaxMorphs];
    /* 0x288 */ int HasMorphWeights;
    // The animations that move the skeleton in this frame.
    /* 0x28C */ int NumAnims;
    /* 0x290 */ tSequenceAnim* Anims[kMaxAnims];
    /* 0x2B8 */ float AnimFrames[kMaxAnims];
    /* 0x2E0 */ float AnimWeights[kMaxAnims];
    /* 0x308 */ float AnimHeadings[kMaxAnims]; // how far each one turns the rider, in radians
    /* 0x330 */ bool AnimMirrored[kMaxAnims];
    /* 0x358 */ int AnimMasks[kMaxAnims]; // the joints each one moves, a bit each
    /* 0x380 */ float Scale; // of the joints' positions
    /* 0x384 */ int PartId; // the model part it poses; it takes the animations made for that part
    /* 0x388 */ tAnimJoint* Joints; // 0 for a skeleton that only has morph targets
    /* 0x38C */ int NumJoints; // of the joints or of the morph targets
    /* 0x390 */ int FirstMaskBit; // the bit of its first joint in AnimMasks
};

// The model of a rider: its skeletons, parts and meshes.
class cBoarderModel {
public:
    cBoarderModel();
    ~cBoarderModel();
    // Forgets the models and the animations.
    void reset();
    // Draws the model's shadow with the player's shadow projection.
    void renderShadow(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2);
    void poseBoard(t4Matrix* matrix);
    void poseBody(t4Matrix* matrix);
    // Poses the body with the legs bent so that the feet reach two points.
    void poseBodyWithIK(t4Matrix* matrix, const t4Vector* foot1, const t4Vector* foot0);
    // The position of a hot spot of a part, moved by the part's matrix.
    t4Vector transformHotSpot(int part, int index, t4Matrix* matrices);
    // Blends the bones' matrices of a model and draws it.
    void render(int index);
    void updateMorphWeights(int index); // descriptive name; the graphics manager does nothing with them
    // Blends the bones' matrices and draws the most detailed model.
    void drawFullDetail(int index);
    // Poses the parts that hang on the body and on each other, from the third on.
    void poseOtherParts();
    int getNumSkeletons() const { return NumSkeletons; }
    cBoarderSkeleton* getSkeleton(int index) { return &Skeletons[index]; }
    // The bit of a skeleton's joint in the mask of an animation (cBoarderAnim's GraftingMask), 0 without a skeleton.
    int getMask(int index, int joint) const
    {
        if (index < 0) {
            return 0;
        }
        // Not Skeletons[index]: the code needs the array's address first.
        return 1 << ((Skeletons + index)->FirstMaskBit + joint);
    }
    int isLoaded() const { return Loaded; }
    // Gives each part its skeleton and matrices.
    void setupParts(t4Matrix* matrices, float modelScale);
    void allocModels(int count);
    // Sets the scale of the skeletons and of every model.
    void setScale(float scale);
    // Adds the texture names of every model to the texture list.
    void addTextureNames(cBoarderTextures* textures);
    // Finds the texture ids of every model.
    void resolveTextures(cBoarderTextures* textures);
    tCharModel* getModels() { return Models; }
    void setLoaded(int loaded) { Loaded = loaded; }
    t4Matrix* getBoneMatrices() { return BoneMatrices; }
    cBoarderSkeleton* getSkeletons() { return Skeletons; }
    // Takes the memory of the two banks, sizes in bytes.
    void createBanks(int modelSize, int boardSize)
    {
        ModelBank.create(modelSize);
        BoardBank.create(boardSize);
    }

    enum { kMaxParts = NUM_MODEL_PARTS };

    /* 0x0000 */ cMdfMemBank ModelBank; // descriptive names
    /* 0x0010 */ cMdfMemBank BoardBank; // for the board, which can be changed alone
    /* 0x0020 */ int NumSkeletons;
    /* 0x0024 */ cBoarderSkeleton Skeletons[kMaxParts];
    /* 0x3CF8 */ cBoarderModelPart* Parts[kMaxParts]; // by their id, 0 for one the rider doesn't have
    /* 0x3D3C */ int PartSkeletons[kMaxParts]; // the index of each part's skeleton, by the part's id, -1 for none
    /* 0x3D80 */ t4Matrix* BoneMatrices;
    /* 0x3D84 */ char Unknown3D84[0x190]; // nothing uses it
    /* 0x3F14 */ int Loaded;
    /* 0x3F18 */ tCharModel* Models; // the most detailed first
    /* 0x3F1C */ int NumModels;
    /* 0x3F20 */ tCharModel* ShadowModel;
};

#endif /* AI_BOARDERMODEL_H */
