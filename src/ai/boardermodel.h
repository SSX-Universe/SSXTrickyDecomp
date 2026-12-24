// Descriptive file name. The rider's skeletons and models, apart from ai/ai.h: retail has files that use these but have no type
// name of the rider's states or of the AI manager (animation/boardermodel).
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

// One of the skeletons the rider's sequences move: it takes up to ten animations at a time.
// Descriptive name: One of the skeletons the rider's animations move.
class cBoarderSkeleton {
public:
    // Descriptive name. By value: cSpinControl::loseFocus makes a copy before it takes the height.
    t3Vector getUnknown108() const { return JointPositions[0]; }

    cBoarderSkeleton() : Scale(1.0f), Unknown384(-1), Unknown390(0) {}
    // Descriptive name: Removes all animations from the blend.
    void reset();
    // Descriptive name: Adds an animation with its weight to the blend.
    void addAnim(tSequenceAnim* anim, float frame, float weight, float value, bool isMirrored, int count);
    // Descriptive name: mixes the animations into the joints, or into the morph targets without a skeleton.
    void mixAnimations();
    // Descriptive name: adds up the weights that the animations give the morph targets.
    void mixMorphs();
    // Descriptive name: mixes the animations into the angles and positions of the joints.
    void mixJoints();
    // Descriptive name.
    int getNumJoints() { return Joints ? NumJoints : 0; }
    t3Vector getMiddle() const { return JointPositions[0]; } // descriptive name

    // Descriptive name: Clears the joints' angles.
    void clearJointAngles() { MEM_fill(JointAngles, 0, sizeof(JointAngles)); }

    // Descriptive name: The joints' angles.
    /* 0x000 */ t3Vector JointAngles[22]; // the joints' angles
    // Descriptive name: The joints' positions, the first one the middle of the rider's turns.
    /* 0x108 */ t3Vector JointPositions[22]; // the joints' positions; the first is the middle of the rider's turns
    // Descriptive name: The weights of the morph targets.
    /* 0x210 */ float MorphWeights[30];    // the morph targets' weights
    /* 0x288 */ int Unknown288;          // set once the weights are filled
    // Descriptive name: The number of animations that move the skeleton in this frame.
    /* 0x28C */ int NumAnims; // the count of the animations
    // Descriptive name: The animations that move the skeleton in this frame.
    /* 0x290 */ tSequenceAnim* Anims[10];
    // Descriptive name: The frame each animation is at.
    /* 0x2B8 */ float AnimFrames[10];
    // Descriptive name: How much each animation counts.
    /* 0x2E0 */ float AnimWeights[10];
    /* 0x308 */ float Unknown308[10];
    // Descriptive name: Whether each animation is mirrored.
    /* 0x330 */ bool AnimMirrored[10];
    // Descriptive name: The joints each animation moves, one bit each.
    /* 0x358 */ int AnimMasks[10];
    // Descriptive name: The scale of the joints' positions.
    /* 0x380 */ float Scale;
    /* 0x384 */ int Unknown384; // which of an animation's children it takes (tSequenceFrames's Unknown08)
    // Descriptive name: The joints, 0 for a skeleton that only has weights.
    /* 0x388 */ tAnimJoint* Joints; // the joints; 0 for a skeleton with weights only
    // Descriptive name: The number of joints or weights.
    /* 0x38C */ int NumJoints;         // how many joints or weights there are
    /* 0x390 */ int Unknown390; // the number of its first joint's bit in cAIUnknown46C0's GraftingMask
};

// What the rider keeps at 0x79C: a pair of timers first (0x3F24 bytes, up to the next member).
// Descriptive name: The model of a rider: its skeletons, parts and meshes.
class cBoarderModel {
public:
    cBoarderModel();
    ~cBoarderModel();
    // Descriptive name: forgets the models and the animations.
    void reset();
    // Descriptive name: Draws the model's shadow with the player's shadow projection.
    void renderShadow(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2);
    // Descriptive name: Poses the bones of the board part.
    void poseBoard(t4Matrix* matrix);
    // Descriptive name: Poses the bones of the body part.
    void poseBody(t4Matrix* matrix);
    // Descriptive name: Poses the bones of the body part with two limbs solved to reach two points.
    void poseBodyWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    // Descriptive name: Works out the matrix of a hot spot on a part.
    t4Vector transformHotSpot(int part, int index, t4Matrix* matrices);
    // Descriptive name: Blends the bone matrices of a model and draws it.
    void render(int index);
    void func_00207E50(int index);
    // Descriptive name: blends the bones' matrices and draws the most detailed model.
    void drawFullDetail(int index);
    // Descriptive name: Gives the other parts the bone matrices of the parts they hang on.
    void copyBones();
    // Descriptive name. cFE3DCharacter's func_002663F8 needs it for the order of the address (w11).
    // Descriptive name. Retail has it in line in cAIUnknown46C0::setupAnimation: with the member read in place that is 93.9%.
    int getNumSkeletons() const { return NumSkeletons; }
    cBoarderSkeleton* getSkeleton(int index) { return &Skeletons[index]; }
    // Descriptive name. In line six times in func_00127D08 and about 50 times in the controls at 0x1000B8-0x108378: the bit of one
    // of the skeleton's bones in cAIUnknown46C0's GraftingMask.
    int getMask(int index, int bit) const
    {
        if (index < 0) {
            return 0;
        }
        return 1 << ((Skeletons + index)->Unknown390 + bit);
    }
    // Descriptive name. In line in functions 0x116AB8 and 0x2021F8, which read it through a pointer to this object.
    int isLoaded() const { return Loaded; }
    // Descriptive name: gives each part its skeleton and matrices.
    void setupParts(t4Matrix* matrices, float value);
    // Descriptive name: Allocates this many character models from the first pool.
    void allocModels(int count); // makes that many models
    // Descriptive name: Sets the scale of the skeleton and of every model.
    void setScale(float value);
    // Descriptive name: Adds the texture names of every model to the texture list.
    void addTextureNames(cBoarderTextures* textures);
    // Descriptive name: Finds the texture ids of every model.
    void resolveTextures(cBoarderTextures* textures);
    // Descriptive names: the rider loader has both inlined (without them its code differs).
    tCharModel* getModels() { return Models; }
    void setLoaded(int loaded) { Loaded = loaded; }
    t4Matrix* getBoneMatrices() { return BoneMatrices; }
    cBoarderSkeleton* getSkeletons() { return Skeletons; }

    void func_00123060(int first, int second)
    {
        First.create(first);
        Second.create(second);
    }

    /* 0x00 */ cMdfMemBank First;
    /* 0x10 */ cMdfMemBank Second;
    // Descriptive name: The number of skeletons in use.
    /* 0x0020 */ int NumSkeletons; // the count of Skeletons
    // Descriptive name: The skeletons the parts are posed with.
    /* 0x0024 */ cBoarderSkeleton Skeletons[17];
    // Descriptive name: The parts of the model by their id, 0 for one he doesn't have.
    /* 0x3CF8 */ cBoarderModelPart* Parts[17]; // the parts by their ID, 0 for the ones he doesn't have
    // Descriptive name: The number of the skeleton each part is posed with, -1 for none.
    /* 0x3D3C */ int PartSkeletons[17]; // which of Skeletons each part is posed with, by its ID, -1 for none
    // Descriptive name: The matrices of the bones.
    /* 0x3D80 */ t4Matrix* BoneMatrices; // the bones' matrices
    /* 0x3D84 */ char Unknown3D84[0x190];
    // Descriptive name: Whether the model is loaded.
    /* 0x3F14 */ int Loaded;
    // Descriptive name: The models, the most detailed first.
    /* 0x3F18 */ tCharModel* Models; // the models, most detailed first
    // Descriptive name: The number of models.
    /* 0x3F1C */ int NumModels;         // how many there are
    // Descriptive name: The model the shadow is made from.
    /* 0x3F20 */ tCharModel* ShadowModel; // the shadow's
};

#endif /* AI_BOARDERMODEL_H */
