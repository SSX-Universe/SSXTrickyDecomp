// Descriptive file name (the real one isn't known).
#ifndef RENDER_PS2DRAWSTATEMAN_H
#define RENDER_PS2DRAWSTATEMAN_H

// The PS2's draw state manager, apart from render/bxps2tex.h: more units include that than have tPS2DrawState's type name in retail.
#include "render/graphicsman.h"
#include "render/ps2drawstate.h"

// descriptive name: one pair of textures with the draw states used with it (0x10 bytes).
struct tTexStateNode {
    /* 0x00 */ int TextureA;
    /* 0x04 */ int TextureB;
    /* 0x08 */ struct tDrawStateNode* DrawStates; // the draw states used with these textures
    /* 0x0C */ tTexStateNode* Next; // the next node of its hash bucket
};

// descriptive name: one draw state in the pool (0x40 bytes).
struct tDrawStateNode {
    /* 0x00 */ tPS2DrawState State;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ tTexStateNode* TexState;
    /* 0x28 */ int SortKey;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ unsigned long* Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ tDrawStateNode* Unknown38;
    /* 0x3C */ tDrawStateNode* Next; // the next draw state of its texture pair
};

// Descriptive name: Returns whether two draw states have the same settings, textures aside.
bool isSameDrawState(const tPS2DrawState* a, const tPS2DrawState* b); // whether the two states are the same
// Descriptive name: Returns whether a texture state is for these two textures.
bool hasTextures(tTexStateNode* node, int a, int b); // whether the node holds this texture pair

// One cached set of view matrices, the graphics manager's from ViewMatrix to ScreenOffset (SSX 3's stand-in names,
// where its PS2 defer manager keeps them). Size 0x180.
struct tDeferViewState {
    /* 0x000 */ t4Matrix World;
    /* 0x040 */ t4Matrix View;
    /* 0x080 */ t4Matrix WorldView;
    /* 0x0C0 */ t4Vector GuardScale;
    /* 0x0D0 */ t4Vector GuardOffset;
    /* 0x0E0 */ t4Matrix ViewProj;
    /* 0x120 */ t4Matrix WorldClip;
    /* 0x160 */ t4Vector ScreenScale;
    /* 0x170 */ t4Vector ScreenOffset;
};

// descriptive name: the PS2 draw state manager. It pools the texture pairs and draw states of the frame's draw calls,
// remembers the state last applied (Current) and builds the GS packets that change it. Size 0xFA70.
class cPS2DrawStateMan {
public:
    // Descriptive name: Allocates the texture state and draw state pools and clears the manager.
    void Init();
    // Descriptive name: Frees the texture state and draw state pools.
    void Purge();
    // Descriptive name: Empties the manager for a new frame and sets the default draw state.
    void Clear();
    // Descriptive name: Writes the default values into a draw state.
    void SetDefaultState(tPS2DrawState* state);
    // Descriptive name: Empties the 512 texture state buckets.
    void ClearBuckets();
    // Descriptive name: Sorts the draw states by their key, the low half first and then the high half.
    void SortDrawStates();
    // Descriptive name: Selects the node for the current two textures, or adds it.
    void SelectTexState();
    // Descriptive name: Selects the node with the current draw state under the current texture state, or adds it.
    void SelectDrawState(int linked);
    // Descriptive name: Sets the format and the page of the Z buffer.
    void SetZBuffer(int a, int b);
    // Descriptive name: Selects the view state for a matrix.
    void SelectViewState(const t4Matrix* matrices); // finds or adds the view state (SSX 3's SelectViewState)
    // Descriptive name: Selects the window with this rectangle, or adds it.
    void SetScissor(tWindowRect* window);
    // Descriptive name: Sets the two current textures.
    void SetTextures(int a, int b);
    // Descriptive name: makes a state the current one, and notes whether anything changed.
    void setState(tPS2DrawState* state);
    // Descriptive name: Links a DMA packet to the node of the current textures and draw state.
    void AddDMA(unsigned long* start, unsigned long* end, int linked); // queues a DMA packet with the current state
    // Descriptive name: Sets the current draw state and its two textures.
    void SetStateAndTextures(tPS2DrawState* state);
    // Descriptive name: Builds the frame's DMA chain from the sorted draw states.
    unsigned long* BuildChain(unsigned long*& chain); // closes the frame's draw call list and links it into the packet chain at chain
    // Descriptive name: Adds packets that set the default draw state.
    void WriteDrawState(unsigned long*& packet); // builds the packet that sets every register to the default state
    // Descriptive name: Adds packets for the settings that differ from the current draw state.
    void SetupDrawState(tDrawStateNode* node, int viewState, int window, unsigned long*& packet); // applies a draw state
    // Descriptive name: Works out the key that the draw states are sorted by.
    int getSortKey();
    // Descriptive name: Adds the packets that set up a shader's VU1 program.
    void WriteVu1ProgramSetup(int shader, int stage, int microprogram, unsigned long*& packet); // sends a microprogram and its constants
    // Descriptive name: Adds a packet that sets the scissor rectangle of both contexts to a window.
    void WriteScissor(int window, unsigned long*& packet); // sets both scissors to the window
    // Descriptive name: Adds a packet that sets the blend equation of a context.
    void WriteAlpha(int mode, int context, unsigned long*& packet); // sets the alpha blending
    // Descriptive name: Adds a packet that sets the texture clamp of a context.
    void WriteClamp(int mode, int context, unsigned long*& packet);
    // Descriptive name: Adds a packet that sets the Z buffer and its mask for a context.
    void WriteZBuffer(int mode, int context, unsigned long*& packet);
    // Descriptive name: Adds a packet that sets the alpha and depth tests of a context.
    void WriteTest(int depthTest, int alphaTest, int context, float reference, unsigned long*& packet); // sets the pixel tests

    /* 0x0000 */ int NumTexStates;
    /* 0x0004 */ tTexStateNode* TexStates; // "Texture State Pool", 0x800 nodes
    /* 0x0008 */ int NumDrawStates;
    /* 0x000C */ tDrawStateNode* DrawStates; // "Draw State Pool", 0x1000 nodes
    /* 0x0010 */ int NumViewStates; // SSX 3's name
    /* 0x0020 */ tDeferViewState ViewStates[32];
    /* 0x3020 */ int NumWindows;
    /* 0x3024 */ tWindowRect Windows[64];
    /* 0x3224 */ tTexStateNode* Buckets[512]; // hash buckets of TexStates
    /* 0x3A24 */ int NumSorted;
    /* 0x3A28 */ tDrawStateNode* Sorted[0x1000];
    /* 0x7A28 */ int SortKeys[0x1000]; // the sort key in the low half, the index in the high half
    /* 0xBA28 */ int SortTemp[0x1000];
    /* 0xFA28 */ tPS2DrawState Current; // the state last applied
    /* 0xFA44 */ int CurrentTextureA;
    /* 0xFA48 */ int CurrentTextureB;
    /* 0xFA4C */ bool CurrentTexStateValid;
    /* 0xFA50 */ tTexStateNode* CurrentTexState;
    /* 0xFA54 */ bool CurrentStateValid; // 0 once Current has changed
    /* 0xFA58 */ tDrawStateNode* CurrentDrawState;
    /* 0xFA5C */ int CurrentUnknown1C;
    /* 0xFA60 */ int CurrentUnknown20;
    /* 0xFA64 */ unsigned int Unknown_FA64;
    /* 0xFA68 */ unsigned int Unknown_FA68;
    /* 0xFA6C */ char UnknownFA6C[4];
};

#endif /* RENDER_PS2DRAWSTATEMAN_H */
