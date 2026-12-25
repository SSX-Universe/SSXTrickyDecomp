#ifndef ANIMATION_BDRLOAD_H
#define ANIMATION_BDRLOAD_H

#include "ai/asyncbigfile.h"

class cBoarder;
class cMdfArchive;
struct tCharModel;

// Descriptive names: the versions of a rider's model: one for each distance and one for the shadow.
enum tModelLod { LOD_HIGH = 0, LOD_MEDIUM = 1, LOD_LOW = 2, LOD_SHADOW = 3, NUM_LODS = 4 };
#define ALL_LODS ((1 << NUM_LODS) - 1)

// Descriptive name: which of a rider's files to load.
struct tBoarderLoadFlags {
    // Descriptive name: everything, the models only in the most detailed version.
    void setForFrontEnd();
    // Everything in all versions, like setForRace; nothing calls these two.
    void func_00201A58();
    void func_00201A78();
    // Descriptive name: everything in all versions.
    void setForRace();
    void func_00201AB8(); // the same again; nothing calls it
    // Descriptive name: another board.
    void setForNewBoard();
    void setForNewSuit(); // descriptive name; only another suit

    // Descriptive names. The match needs them.
    unsigned int hasRiderModels() const { return RiderModels; }
    unsigned int hasBoardModel() const { return BoardModel; }
    unsigned int hasBoardTexture() const { return BoardTexture; }
    unsigned int hasSuitTextures() const { return SuitTextures; }
    unsigned int hasHeadTextures() const { return HeadTextures; }

    unsigned char Lods; // a bit for each tModelLod
    unsigned int RiderModels : 1; // the body and the head
    unsigned int BoardModel : 1;
    unsigned int BoardTexture : 1;
    unsigned int SuitTextures : 1;
    unsigned int HeadTextures : 1;
    unsigned int KeepsAnimation : 1; // the rider's animation goes on when the models change
    unsigned int Unknown14 : 18;
};

// Descriptive names: the state of a load.
enum tBdrLoadState { kBdrLoad_Free = 0, kBdrLoad_Loading = 1, kBdrLoad_Loaded = 2 };

// Descriptive names: the files of a rider's models, and those of the textures.
enum tBdrModelFile { kBdrModel_Body = 0, kBdrModel_Head = 1, kBdrModel_Board = 2, NUM_BDR_MODEL_FILES = 3 };
enum tBdrTextureFile {
    kBdrTexture_Head1 = 0,
    kBdrTexture_Head2 = 1,
    kBdrTexture_Suit1 = 2,
    kBdrTexture_Suit2 = 3,
    kBdrTexture_Board = 4,
    NUM_BDR_TEXTURE_FILES = 5,
};

// Descriptive name: what is loaded for a rider.
struct tBdrLoadSlot {
    /* 0x00 */ int State; // a tBdrLoadState
    /* 0x04 */ cBoarder* Boarder;
    /* 0x08 */ int ReplacesTextures; // the new textures go where the old ones are
    /* 0x0C */ tBoarderLoadFlags Flags;
    /* 0x10 */ int ModelFiles[NUM_BDR_MODEL_FILES]; // the requests, by tBdrModelFile; -1 for none
    /* 0x1C */ char* ModelData[NUM_BDR_MODEL_FILES];
    /* 0x28 */ int TextureFiles[NUM_BDR_TEXTURE_FILES]; // the same, by tBdrTextureFile
    /* 0x3C */ char* TextureData[NUM_BDR_TEXTURE_FILES];
};

// Loads the models and textures of a rider.
class cBdrLoad {
public:
    cBdrLoad() { WaitsForDrawing = 0; }
    virtual ~cBdrLoad() {}
    // Descriptive name: makes room for the textures of a rider.
    void createTextures(cBoarder* rider, int hasShadow);
    // Descriptive name: adds a part to the model by its name, if there are both.
    void addPart(const char* name, tCharModel* model, cMdfArchive* archive);
    // Descriptive name: gives a rider what was loaded.
    void buildBoarder(tBdrLoadSlot* slot);
    // Descriptive name: sets whether to wait for the drawing before a rider's models change.
    void setWaitForDrawing(int wait);
    // Descriptive name: loads a rider's files, gives them to the rider and only then returns.
    void loadBoarder(cBoarder* rider, int replacesTextures, tBoarderLoadFlags flags);

    /* 0x00 */ int WaitsForDrawing; // whether to wait for the end of the drawing before the models change
    /* 0x04 */ // vtable pointer
};

// The same, but the game goes on while the files load.
class cAsyncBdrLoad : public cBdrLoad {
public:
    cAsyncBdrLoad();
    virtual ~cAsyncBdrLoad();
    // Descriptive name: sets the archives that the files come from.
    void setArchives(cAsyncBigFile* models, cAsyncBigFile* boardModels, cAsyncBigFile* textures);
    // Descriptive name: gives up the files of a slot.
    void cancel(int index);
    // Descriptive name: tells whether the files of a slot are loaded.
    bool isLoaded(int index);
    // Descriptive name: starts to load a rider's files and returns the slot, -1 when none is free.
    int startLoad(cBoarder* rider, int replacesTextures, tBoarderLoadFlags flags);
    // Descriptive name: gives the rider the loaded files of a slot.
    void finishLoad(int index);

    enum { kNumSlots = 12 };

    /* 0x08 */ cAsyncBigFile* ModelArchive; // the riders' models
    /* 0x0C */ cAsyncBigFile* BoardModelArchive; // brdps2.big, 0 when the board is in ModelArchive too
    /* 0x10 */ cAsyncBigFile* TextureArchive; // texps2.big
    /* 0x14 */ tBdrLoadSlot Slots[kNumSlots];
};

#endif /* ANIMATION_BDRLOAD_H */
