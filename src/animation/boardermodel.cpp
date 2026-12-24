#include "common.h"
#ifdef SKIP_ASM
// The order is retail's: its .rodata has the type names of these headers' classes, the last declared first.
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "ai/boardercache.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "ai/boardermodel.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "render/bxps2tex.h"
#include "render/gsregs.h"
#include "render/charmodel.h"
#include "render/ps2graphicsman.h"
#include "render/bxshadow.h"
#include "animation/boardermodel.h"
#include "gamesock_libc.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realstream.h"
#include "string.h"
#include "bx/math3d.h"

int libc__strncmp(const char* a, const char* b, int length);

static inline t3vect& operator*=(t3vect& v, float scale)
{
    v.x() *= scale;
    v.y() *= scale;
    v.z() *= scale;
    return v;
}
#endif

INCLUDE_ASM("animation/boardermodel", create__11cMdfMemBanki);
#ifdef SKIP_ASM
void cMdfMemBank::create(int size)
{
    Size = size + 0x80;
    Block = new ("MdfMemBank", 0) char[Size];
    reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_11cMdfMemBank);
#ifdef SKIP_ASM
cMdfMemBank::~cMdfMemBank()
{
    delete[] Block;
}
#endif

INCLUDE_ASM("animation/boardermodel", alloc__11cMdfMemBanki);
#ifdef SKIP_ASM
char* cMdfMemBank::alloc(int size)
{
    char* piece = Current;
    int rounded = size / 128 * 128 + 128;

    Used += rounded;
    Current += rounded;
    return piece;
}
#endif

INCLUDE_ASM("animation/boardermodel", reset__11cMdfMemBank);
#ifdef SKIP_ASM
void cMdfMemBank::reset()
{
    Current = reinterpret_cast<char*>((reinterpret_cast<int>(Block) + 127) / 128 * 128);
    Used = Current - Block;
}
#endif

INCLUDE_ASM("animation/boardermodel", __16cBoarderTextures);
#ifdef SKIP_ASM
cBoarderTextures::cBoarderTextures()
{
    reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_16cBoarderTextures);
#ifdef SKIP_ASM
cBoarderTextures::~cBoarderTextures()
{
    reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", reset__16cBoarderTextures);
#ifdef SKIP_ASM
void cBoarderTextures::reset()
{
    NumTextures = 0;
    MEM_fill(TextureIds, 0xFFFFFFFF, sizeof(TextureIds));
}
#endif

INCLUDE_ASM("animation/boardermodel", createTextures__16cBoarderTextures);
#ifdef SKIP_ASM
void cBoarderTextures::createTextures()
{
    addName("head");
    addName("helm");
    addName("boot");
    addName("suit");
    addName("bord");

    char* data = new ("dummy", MEMF_FROMTOP) char[0x10000];
    TextureIds[0] =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 3, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[1] =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 3, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[2] =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 3, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[3] =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 256, 256, 3, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[4] =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 3, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("animation/boardermodel", loadTextureFile__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
void cBoarderTextures::loadTextureFile(const char* path)
{
    void* shapes = FILE_loadpack(path, MEMF_FROMTOP);
    loadTextures(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("animation/boardermodel", loadTextures__16cBoarderTexturesPv);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
void cBoarderTextures::loadTextures(void* shapes)
{
    for (int i = 0; i < NumTextures; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, Names[i]);
        if (shape) {
            TextureIds[i] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "plr", GM_TEXTYPE_DYNAMIC);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", updateTextureFile__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
void cBoarderTextures::updateTextureFile(const char* path)
{
    void* shapes = FILE_loadpack(path, MEMF_FROMTOP);
    updateTextures(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("animation/boardermodel", updateTextures__16cBoarderTexturesPv);
#ifdef SKIP_ASM
void cBoarderTextures::updateTextures(void* shapes)
{
    int count = NumTextures;

    for (int i = 0; i < count; i++) {
        int texture = getTextureId(i);
        SHAPE* shape = SHAPE_locatez(shapes, Names[i]);
        if (shape && texture >= 0) {
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(texture, shape);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", addName__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
int cBoarderTextures::addName(const char* name)
{
    if (name[0] == 0) {
        return -1;
    }
    for (int i = 0; i < NumTextures; i++) {
        if (libc__strncmp(Names[i], name, 4) == 0) {
            return i;
        }
    }
    MEM_copy(Names[NumTextures], name, 4);
    Names[NumTextures][4] = 0;
    return NumTextures++;
}
#endif

INCLUDE_ASM("animation/boardermodel", getTextureId__16cBoarderTexturesi);
#ifdef SKIP_ASM
int cBoarderTextures::getTextureId(int index)
{
    return TextureIds[index];
}
#endif

INCLUDE_ASM("animation/boardermodel", findTextureId__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
int cBoarderTextures::findTextureId(const char* name)
{
    if (name[0] == 0) {
        return -1;
    }
    for (int i = 0; i < NumTextures; i++) {
        if (libc__strncmp(Names[i], name, 4) == 0) {
            return TextureIds[i];
        }
    }
    return -1;
}
#endif

#ifdef SKIP_ASM
// Descriptive names. Step over count elements of 4, 8 or 6 bytes, padded to whole quadwords, and the 0x30 bytes before
// the next ones.
static inline char* skipPadded4(char* data, int count)
{
    int quads = count * 4 / 16;
    return (count * 4 & 15) ? data + (quads * 16 + 0x40) : data + (quads * 16 + 0x30);
}

static inline char* skipPadded8(char* data, int count)
{
    int quads = count * 8 / 16;
    return (count * 8 & 15) ? data + (quads * 16 + 0x40) : data + (quads * 16 + 0x30);
}

static inline char* skipPadded6(char* data, int count)
{
    int quads = count * 6 / 16;
    return (count * 6 & 15) ? data + (quads * 16 + 0x40) : data + (quads * 16 + 0x30);
}
#endif

INCLUDE_ASM("animation/boardermodel", func_00204638__FP7tDmaTagf);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
tDmaTag* func_00204638(tDmaTag* packet, float scale)
{
    tDmaTag* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tVertexRuns* runs;
    int numRuns;
    int total;
    char* data;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        total = 0;
        runs = reinterpret_cast<tVertexRuns*>(tag);
        numRuns = runs->NumRuns;
        for (int i = 0; i < numRuns; i++) {
            total += (runs->Runs + i)->NumVertices;
        }
        tag += size;

        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        for (int i = 0; i < total; i++) {
            // empty in retail too
        }
        data = skipPadded4(reinterpret_cast<char*>(tag), total);
        data = skipPadded6(data, total);
        vertex = reinterpret_cast<t3vect*>(data + 0x30);
        for (int i = 0; i < total; i++) {
            *vertex *= scale;
            vertex++;
        }
        tag += size;

        value = tag->Tag;
        tag->Tag = static_cast<unsigned long>(reinterpret_cast<int>(packet) + static_cast<int>(value >> 32)) << 32
            | static_cast<unsigned int>(value);
        tag++;

        value = tag->Tag;
        kind = static_cast<int>(value >> 28) & 7;
        size = static_cast<int>(value) & 0xFFFF;
        if (kind == DMA_ID_RET) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("animation/boardermodel", func_00204810__FP7tDmaTagf);
#ifdef SKIP_ASM
tDmaTag* func_00204810(tDmaTag* tag, float scale)
{
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tVertexRuns* runs;
    int numRuns;
    int total;
    char* data;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        total = 0;
        runs = reinterpret_cast<tVertexRuns*>(tag);
        numRuns = runs->NumRuns;
        for (int i = 0; i < numRuns; i++) {
            total += (runs->Runs + i)->NumVertices;
        }
        tag += size;

        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        data = skipPadded8(reinterpret_cast<char*>(tag), total);
        data = skipPadded6(data, total);
        vertex = reinterpret_cast<t3vect*>(data + 0x30);
        for (int i = 0; i < total; i++) {
            *vertex *= scale;
            vertex++;
        }
        tag += size;

        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        tag += size;

        value = tag->Tag;
        kind = static_cast<int>(value >> 28) & 7;
        size = static_cast<int>(value) & 0xFFFF;
        if (kind == DMA_ID_RET) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("animation/boardermodel", scaleTrackVertices__FP7tDmaTagfi);
#ifdef SKIP_ASM
tDmaTag* scaleTrackVertices(tDmaTag* tag, float scale, int count)
{
    unsigned long value;
    int size;
    t3vect* vertex;
    tVertexRuns* runs;
    int numRuns;
    int total;
    char* data;

    value = tag->Tag;
    size = static_cast<int>(value) & 0xFFFF;
    tag++;
    total = 0;
    runs = reinterpret_cast<tVertexRuns*>(tag);
    numRuns = runs->NumRuns;
    for (int i = 0; i < numRuns; i++) {
        total += (runs->Runs + i)->NumVertices;
    }
    tag += size;

    value = tag->Tag;
    size = static_cast<int>(value) & 0xFFFF;
    tag++;
    data = skipPadded8(reinterpret_cast<char*>(tag), total);
    data = skipPadded6(data, total);
    vertex = reinterpret_cast<t3vect*>(data + 0x30);
    for (int i = 0; i < total; i++) {
        *vertex *= scale;
        vertex++;
    }
    tag += size;

    value = tag->Tag;
    size = static_cast<int>(value) & 0xFFFF;
    tag++;
    tag += size;
    for (int i = 0; i < count; i++) {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        for (int j = 0; j < total; j++) {
            // empty in retail too
        }
        tag += size;
    }
    return tag;
}
#endif

INCLUDE_ASM("animation/boardermodel", func_00204B80__FP7tDmaTagf);
#ifdef SKIP_ASM
tDmaTag* func_00204B80(tDmaTag* packet, float scale)
{
    tDmaTag* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tVertexRuns* runs;
    int numRuns;
    tVertexRun* run;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        runs = reinterpret_cast<tVertexRuns*>(tag);
        numRuns = runs->NumRuns;
        run = runs->Runs;
        vertex = reinterpret_cast<t3vect*>(reinterpret_cast<char*>(run) + (numRuns * 16 + 0x30));
        for (int i = 0; i < numRuns; i++) {
            int count = run->NumToScale;
            for (int j = 0; j < count; j++) {
                *vertex *= scale;
                vertex++;
            }
            vertex += run->NumToSkip;
            run++;
        }
        tag += size;

        value = tag->Tag;
        tag->Tag = static_cast<unsigned long>(reinterpret_cast<int>(packet) + static_cast<int>(value >> 32)) << 32
            | (value & 0xFFFFFFFF);
        tag++;

        value = tag->Tag;
        kind = static_cast<int>(value >> 28) & 7;
        size = static_cast<int>(value) & 0xFFFF;
        if (kind == DMA_ID_RET) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("animation/boardermodel", func_00204CB8__FP7tDmaTagf);
#ifdef SKIP_ASM
tDmaTag* func_00204CB8(tDmaTag* packet, float scale)
{
    tDmaTag* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tVertexRuns* runs;
    int numRuns;
    int total;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        total = 0;
        runs = reinterpret_cast<tVertexRuns*>(tag);
        numRuns = runs->NumRuns;
        for (int i = 0; i < numRuns; i++) {
            total += (runs->Runs + i)->NumVertices;
        }
        tag += size;

        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        vertex = reinterpret_cast<t3vect*>(reinterpret_cast<char*>(tag) + 0x30);
        for (int i = 0; i < total; i++) {
            *vertex *= scale;
            vertex++;
        }
        tag += size;

        value = tag->Tag;
        tag->Tag = static_cast<unsigned long>(reinterpret_cast<int>(packet) + static_cast<int>(value >> 32)) << 32
            | (value & 0xFFFFFFFF);
        tag++;

        value = tag->Tag;
        kind = static_cast<int>(value >> 28) & 7;
        size = static_cast<int>(value) & 0xFFFF;
        if (kind == DMA_ID_RET) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("animation/boardermodel", func_00204E00__FP7tDmaTagf);
#ifdef SKIP_ASM
tDmaTag* func_00204E00(tDmaTag* packet, float scale)
{
    tDmaTag* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tVertexRuns* runs;
    int numRuns;
    tVertexRun* run;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        runs = reinterpret_cast<tVertexRuns*>(tag);
        numRuns = runs->NumRuns;
        run = runs->Runs;
        vertex = reinterpret_cast<t3vect*>(reinterpret_cast<char*>(run) + (numRuns * 16 + 0x30));
        for (int i = 0; i < numRuns; i++) {
            int count = run->NumToScale;
            for (int j = 0; j < count; j++) {
                *vertex *= scale;
                vertex++;
            }
            run++;
        }
        tag += size;

        value = tag->Tag;
        tag->Tag = static_cast<unsigned long>(reinterpret_cast<int>(packet) + static_cast<int>(value >> 32)) << 32
            | (value & 0xFFFFFFFF);
        tag++;

        value = tag->Tag;
        kind = static_cast<int>(value >> 28) & 7;
        size = static_cast<int>(value) & 0xFFFF;
        if (kind == DMA_ID_RET) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("animation/boardermodel", scaleTracks__12tMdfMaterialiif);
#ifdef SKIP_ASM
void tMdfMaterial::scaleTracks(int unused, int count, float scale)
{
    if (Flags & MDF_MATERIAL_MORPH) {
        for (int i = 0; i < NumTracks; i++) {
            for (int j = 0; j < Tracks[i].NumKeys; j++) {
                scaleTrackVertices(reinterpret_cast<tDmaTag*>(Tracks[i].Keys[j].Packet), scale, count);
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_17cBoarderModelPart);
#ifdef SKIP_ASM
cBoarderModelPart::~cBoarderModelPart()
{
    clear();
}
#endif

INCLUDE_ASM("animation/boardermodel", clear__17cBoarderModelPart);
#ifdef SKIP_ASM
void cBoarderModelPart::clear()
{
    Header = 0;
    IsScaled = 0;
    Scale = 1.0f;
}
#endif

INCLUDE_ASM("animation/boardermodel", load__17cBoarderModelPartPC15tMdfModelHeaderPCv);
#ifdef SKIP_ASM
void cBoarderModelPart::load(const tMdfModelHeader* header, const void* data)
{
    if (header->mPartId == kModelPart_Board) {
        Header = reinterpret_cast<tMdfModelHeader*>(BoardBank->alloc(sizeof(tMdfModelHeader)));
        *Header = *header;
        Data = BoardBank->alloc(header->DataSize);
        memcpy(Data, data, header->DataSize);
    } else {
        Header = reinterpret_cast<tMdfModelHeader*>(Bank->alloc(sizeof(tMdfModelHeader)));
        *Header = *header;
        Data = Bank->alloc(header->DataSize);
        memcpy(Data, data, header->DataSize);
    }

    char* base = Data;
    Joints = reinterpret_cast<tAnimJoint*>(base + header->JointOffset);
    Names = reinterpret_cast<tMaterialTextures*>(base);
    MatrixBlocks = reinterpret_cast<tMpfMatrixBlock*>(base + header->MatrixBlockOffset);
    for (int i = 0; i < header->NumMatrixBlocks; i++) {
        MatrixBlocks[i].Ids = reinterpret_cast<int*>(base + reinterpret_cast<int>(MatrixBlocks[i].Ids));
    }
    BlendedMatrices = reinterpret_cast<tMdfBlendedMatrix*>(base + header->BlendedMatrixOffset);
    for (int i = 0; i < header->NumBlendedMatrices; i++) {
        BlendedMatrices[i].m_matrixList =
            reinterpret_cast<tMdfBlendedMatrixComponent*>(base + reinterpret_cast<int>(BlendedMatrices[i].m_matrixList));
    }
    HotSpots = reinterpret_cast<tModelHotSpot*>(base + header->HotSpotOffset);
    DataBlocks = reinterpret_cast<tModelDataBlock*>(base + header->DataBlockOffset);
    Materials = reinterpret_cast<tMdfMaterial*>(base + header->MaterialOffset);
    for (int i = 0; i < header->mNumMaterialGroups; i++) {
        Materials[i].Tracks = reinterpret_cast<tMdfTrack*>(base + reinterpret_cast<int>(Materials[i].Tracks));
        for (int j = 0; j < Materials[i].NumTracks; j++) {
            Materials[i].Tracks[j].Keys = reinterpret_cast<tMdfKey*>(
                base + reinterpret_cast<int>(Materials[i].Tracks[j].Keys));
            for (int k = 0; k < Materials[i].Tracks[j].NumKeys; k++) {
                Materials[i].Tracks[j].Keys[k].Packet = reinterpret_cast<unsigned int>(base) +
                                                        Materials[i].Tracks[j].Keys[k].Packet;
                Materials[i].Tracks[j].Keys[k].MorphPacket += Materials[i].Tracks[j].Keys[k].Packet;
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", func_002054C8__17cBoarderModelPartiPi);
#ifdef SKIP_ASM
char* cBoarderModelPart::func_002054C8(int index, int* unknown0)
{
    *unknown0 = DataBlocks[index].Unknown0;
    return Data + DataBlocks[index].Offset;
}
#endif

INCLUDE_ASM("animation/boardermodel", setScale__17cBoarderModelPartf);
#ifdef SKIP_ASM
void cBoarderModelPart::setScale(float scale)
{
    if (!IsScaled) {
        Scale = scale;
        IsScaled = 1;
        for (int i = 0; i < Header->mNumBones; i++) {
            Joints[i].StartPosition *= scale;
        }
        for (int i = 0; i < Header->NumHotSpots; i++) {
            HotSpots[i].Position *= scale;
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", addTextureNames__17cBoarderModelPartP16cBoarderTextures);
#ifdef SKIP_ASM
void cBoarderModelPart::addTextureNames(cBoarderTextures* textures)
{
    for (int i = 0; i < NUM_MATERIAL_TEXTURES; i++) {
        for (int j = 0; j < Header->NumNames; j++) {
            textures->addName(Names[j].Names[i]);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resolveTextures__17cBoarderModelPartP16cBoarderTextures);
#ifdef SKIP_ASM
void cBoarderModelPart::resolveTextures(cBoarderTextures* textures)
{
    if (!IsScaled) {
        tMdfMaterial* materials = Materials;

        for (int i = 0; i < Header->mNumMaterialGroups; i++) {
            if (libc__strncmp(Names[materials[i].TextureId].Names[0], "boot", 4) == 0) {
                materials[i].Flags |= MDF_MATERIAL_BLENDED;
            }
            const tMaterialTextures* names = &Names[materials[i].TextureId];
            float value;
            if (names->Names[3][0]) {
                value = names->EnvMapStrength;
            } else if (names->Names[4][0]) {
                value = -names->EnvMapStrength;
            } else {
                value = 0.0f;
            }
            materials[i].EnvMap = static_cast<int>(value * 127.0f);
            materials[i].TextureId = textures->findTextureId(names->Names[0]);
        }
    }
}
#endif

INCLUDE_RODATA("animation/boardermodel", D_0039E510);

INCLUDE_RODATA("animation/boardermodel", D_0039E518);

INCLUDE_RODATA("animation/boardermodel", D_0039E520);

INCLUDE_RODATA("animation/boardermodel", D_0039E528);

INCLUDE_RODATA("animation/boardermodel", D_0039E530);

#ifdef SKIP_ASM

int func_002FD398(const char* a, const char* b, int length); // like strncmp
inline void* operator new(unsigned int, void* where) { return where; }

// The matrix of a position and three angles (radians).
static inline void setFrameMatrix(t4Matrix& matrix, const t3Vector& position, const t3Vector& angles)
{
    float sinX;
    float cosX;
    float sinY;
    float cosY;
    float sinZ;
    float cosZ;
    fSinCos(angles.Vector.X, &sinX, &cosX);
    fSinCos(angles.Vector.Y, &sinY, &cosY);
    fSinCos(angles.Vector.Z, &sinZ, &cosZ);
    float sinXsinY = sinX * sinY;
    float cosXsinZ = cosX * sinZ;
    matrix.Rows[0].Vector.X = cosY * cosZ;
    matrix.Rows[0].Vector.Y = -cosY * sinZ;
    matrix.Rows[0].Vector.Z = sinY;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.X = sinXsinY * cosZ + cosXsinZ;
    matrix.Rows[1].Vector.Y = cosX * cosZ - sinXsinY * sinZ;
    matrix.Rows[1].Vector.Z = -sinX * cosY;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.X = sinX * sinZ - cosX * sinY * cosZ;
    matrix.Rows[2].Vector.Y = cosXsinZ * sinY + sinX * cosZ;
    matrix.Rows[2].Vector.Z = cosX * cosY;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.X = position.Vector.X;
    matrix.Rows[3].Vector.Y = position.Vector.Y;
    matrix.Rows[3].Vector.Z = position.Vector.Z;
    matrix.Rows[3].Vector.W = 1.0f;
}

// Descriptive name: poses a joint: its parent's matrix, then its own position and angles.
static inline void poseJoint(t4Matrix& joint, const t4Matrix& parent, const t3Vector& position, const t3Vector& angles)
{
    joint = parent;
    t4Matrix local;
    setFrameMatrix(local, position, angles);
    joint *= local;
}

static t3Vector D_003D2978 = t3Vector(1.0f, 0.0758f, 0.002f);
static t3Vector D_003D2968 = t3Vector(1.0f, 0.4746f, 0.0f);
static t3Vector D_003D2958 = t3Vector(1.0f, 0.9645f, 0.0f);
t4Matrix gBoneMatrices[kMaxBones];
#endif

INCLUDE_ASM("animation/boardermodel", poseChildren__17cBoarderModelPartiP8t4Matrix);
#ifdef SKIP_ASM
void cBoarderModelPart::poseChildren(int parent, t4Matrix* matrix)
{
    for (int i = 0; i < Header->mNumBones; i++) {
        if (Joints[i].ParentJoint == parent) {
            poseJoint(Matrices[i], *matrix, Skeleton->JointPositions[i], Skeleton->JointAngles[i]);
            poseChildren(i, &Matrices[i]);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", transformHotSpot__17cBoarderModelPartiP8t4Matrix);
#ifdef SKIP_ASM
t4Vector cBoarderModelPart::transformHotSpot(int index, t4Matrix* matrices)
{
    return matrices[HotSpots[index].Joint] * t4Vector(HotSpots[index].Position, 1.0f);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseWithIK__17cBoarderModelPartP8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void cBoarderModelPart::poseWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    poseJoint(Matrices[0], *matrix, Skeleton->JointPositions[0], Skeleton->JointAngles[0]);
    for (int i = 1; i < 13; i++) {
        poseJoint(Matrices[i], Matrices[Joints[i].ParentJoint], Skeleton->JointPositions[i], Skeleton->JointAngles[i]);
    }
    solveTwoBoneIK(16, 17, 18, first, Matrices);
    solveTwoBoneIK(13, 14, 15, second, Matrices);
}
#endif

INCLUDE_ASM("animation/boardermodel", solveTwoBoneIK__17cBoarderModelPartiiiPC8t4VectorP8t4Matrix);
#ifdef SKIP_ASM
// Sets the rotation by an angle about an axis.
static inline void setRotation(t4Matrix& m, const t4Vector& axis, float angle)
{
    float s;
    float c;
    fSinCos(angle, &s, &c);
    float t = 1.0f - c;
    float tx = t * axis.Vector.X;
    float ty = t * axis.Vector.Y;
    float tz = t * axis.Vector.Z;
    float sx = s * axis.Vector.X;
    float sy = s * axis.Vector.Y;
    float sz = s * axis.Vector.Z;
    m.Rows[0].x() = tx * axis.Vector.X + c;
    m.Rows[1].x() = tx * axis.Vector.Y + sz;
    m.Rows[2].x() = tx * axis.Vector.Z - sy;
    m.Rows[3].x() = 0.0f;
    m.Rows[0].y() = ty * axis.Vector.X - sz;
    m.Rows[1].y() = ty * axis.Vector.Y + c;
    m.Rows[2].y() = ty * axis.Vector.Z + sx;
    m.Rows[3].y() = 0.0f;
    m.Rows[0].z() = tz * axis.Vector.X + sy;
    m.Rows[1].z() = tz * axis.Vector.Y - sx;
    m.Rows[2].z() = tz * axis.Vector.Z + c;
    m.Rows[3].z() = 0.0f;
    m.Rows[0].w() = 0.0f;
    m.Rows[1].w() = 0.0f;
    m.Rows[2].w() = 0.0f;
    m.Rows[3].w() = 1.0f;
}

// Rotates about an axis before the matrix, which keeps its position.
static inline void preRotate(t4Matrix& m, const t4Vector& axis, float angle)
{
    t4Matrix old(m);
    t4Vector offset = getRow(old, 3);
    old.Rows[3] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    setRotation(m, axis, angle);
    m.Rows[3] = offset;
    m *= old;
}

// Descriptive name.
static inline float clamp(float value, float min, float max)
{
    return value < min ? min : value > max ? max : value;
}

// Descriptive name: the angle at which two bones, their lengths given as parts of the distance, meet over that distance.
static inline float getBend(float first, float second)
{
    if (first + second <= 1.0f) {
        return 0.0f;
    }
    float square = first * first;
    float square2 = second * second;
    float difference = square - square2;
    float squares = square + square2;
    float height = squares + squares - difference * difference - 1.0f;
    if (height < 0.0f) {
        return 0.0f;
    }
    height = EA::Math::fSqrt(height) * 0.5f;
    float sine = height / first;
    float sine2 = height / second;
    sine = clamp(sine, -0.99999f, 0.99999f);
    sine2 = clamp(sine2, -0.99999f, 0.99999f);
    return EA::Math::fASin(sine) + EA::Math::fASin(sine2);
}

// Descriptive name.
static inline float getX(const t3Vector& v)
{
    return v.Vector.X;
}

// Descriptive name: the vector without its w. solveTwoBoneIK needs it as a function (retail keeps the address).
static inline const t3Vector& asT3(const t4Vector& v)
{
    return reinterpret_cast<const t3Vector&>(v);
}

// Bends a limb of two bones so that its end, joint3, reaches the target: the second bone turns about z, then the first one
// so that the end lies in the target's direction.
void cBoarderModelPart::solveTwoBoneIK(int joint, int joint2, int joint3, const t4Vector* target, t4Matrix* matrices)
{
    poseJoint(matrices[joint], matrices[Joints[joint].ParentJoint], Joints[joint].StartPosition,
              Skeleton->JointAngles[joint]);
    t4Vector origin = getRow(matrices[joint], 3);
    t4Vector direction = *target - origin;
    float inverse = 1.0f / ~direction;
    direction *= inverse;
    float bend = getBend(getX(Joints[joint2].StartPosition) * inverse, getX(Joints[joint3].StartPosition) * inverse);
    if (bend < 0.2f) {
        bend = 0.2f;
    }
    float sine;
    float cosine;
    fSinCos(bend, &sine, &cosine);
    // Where the end is with the second bone turned, first from this joint and then in the model. The match needs the names of
    // these vectors and of the angle (94 to 99% without one of them).
    t4Vector reach(getX(Joints[joint2].StartPosition) + cosine * getX(Joints[joint3].StartPosition),
                   sine * getX(Joints[joint3].StartPosition), 0.0f, 1.0f);
    t4Vector end = matrices[joint] * reach;
    t4Vector current = !(end - origin);
    t4Vector axis = direction % current;
    float length = ~axis;
    if (length > 0.001f) {
        axis /= length;
        float angle = EA::Math::fASin(length < 0.99999f ? length : 0.99999f);
        preRotate(matrices[joint], t4Vector(asT3(axis), 0.0f), angle);
    }
    poseJoint(matrices[joint2], matrices[joint], Joints[joint2].StartPosition, t3Vector(0.0f, 0.0f, -bend));
    matrices[joint3].Rows[3] = matrices[joint2] * t4Vector(Joints[joint3].StartPosition, 1.0f);
}
#endif

INCLUDE_ASM("animation/boardermodel", copyBones__17cBoarderModelPartPP17cBoarderModelPart);
#ifdef SKIP_ASM
// Poses every joint from its parent, which may be in another part.
void cBoarderModelPart::copyBones(cBoarderModelPart** parts)
{
    for (int i = 0; i < Header->mNumBones; i++) {
        Matrices[i] = parts[Joints[i].ParentPartId]->Matrices[Joints[i].ParentJoint];
        t4Matrix local;
        setFrameMatrix(local, Skeleton->JointPositions[i], Skeleton->JointAngles[i]);
        Matrices[i] *= local;
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_10tCharModel);
#ifdef SKIP_ASM
tCharModel::~tCharModel()
{
    Parts = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", addPart__10tCharModelPC15tMdfModelHeaderPCv);
#ifdef SKIP_ASM
// Loads a part in place of the one with the same part ID, or in the first free place.
void tCharModel::addPart(const tMdfModelHeader* header, const void* data)
{
    int id = header->mPartId;
    int index = PartIndices[id];
    if (index < 0) {
        for (index = 0; index < NumParts; index++) {
            if (!Parts[index].Header) {
                break;
            }
        }
    }
    PartIndices[id] = index;
    Parts[index].load(header, data);
    mergeBlendedMatrices();
}
#endif

INCLUDE_ASM("animation/boardermodel", isEqual__FPC26tMdfBlendedMatrixComponentT0);
#ifdef SKIP_ASM
// Descriptive name: Tells whether two weights of a blended matrix are equal.
int isEqual(const tMdfBlendedMatrixComponent* a, const tMdfBlendedMatrixComponent* b)
{
    return a->m_iMatrixId == b->m_iMatrixId && a->m_iPartId == b->m_iPartId && a->m_iWeight == b->m_iWeight;
}
#endif

INCLUDE_ASM("animation/boardermodel", isEqual__FPC17tMdfBlendedMatrixT0);
#ifdef SKIP_ASM
// Descriptive name: Tells whether two blended matrices are equal.
int isEqual(const tMdfBlendedMatrix* a, const tMdfBlendedMatrix* b)
{
    if (a->m_iNumMatrices != b->m_iNumMatrices) {
        return 0;
    }
    for (int i = 0; i < a->m_iNumMatrices; i++) {
        if (!isEqual(&a->m_matrixList[i], &b->m_matrixList[i])) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("animation/boardermodel", mergeBlendedMatrices__10tCharModel);
#ifdef SKIP_ASM
// Gathers the parts' blended matrices, each different one once.
void tCharModel::mergeBlendedMatrices()
{
    for (int i = 0; i < NumParts; i++) {
        cBoarderModelPart* part = &Parts[i];
        const tMdfModelHeader* header = part->Header;
        if (!header) {
            break;
        }
        for (int j = 0; j < header->NumBlendedMatrices; j++) {
            tMdfBlendedMatrix* matrix = &part->BlendedMatrices[j];
            int id;
            for (id = 0; id < NumBlendedMatrices; id++) {
                if (isEqual(&BlendedMatrices[id], matrix)) {
                    break;
                }
            }
            if (id == NumBlendedMatrices) {
                BlendedMatrices[id].m_iNumMatrices = matrix->m_iNumMatrices;
                BlendedMatrices[id].m_matrixList = matrix->m_matrixList;
                BlendedMatrices[id].m_iMatrixId = id;
                NumBlendedMatrices++;
            }
            matrix->m_iMatrixId = id;
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", allocParts__10tCharModeli);
#ifdef SKIP_ASM
void tCharModel::allocParts(int numParts)
{
    Parts = reinterpret_cast<cBoarderModelPart*>(Bank->alloc(numParts * sizeof(cBoarderModelPart)));
    for (int i = 0; i < numParts; i++) {
        new (&Parts[i]) cBoarderModelPart(Bank, BoardBank);
    }
    NumParts = numParts;
    for (int i = 0; i < NUM_MODEL_PARTS; i++) {
        PartIndices[i] = -1;
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", setScale__10tCharModelf);
#ifdef SKIP_ASM
void tCharModel::setScale(float scale)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].setScale(scale);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", addTextureNames__10tCharModelP16cBoarderTextures);
#ifdef SKIP_ASM
void tCharModel::addTextureNames(cBoarderTextures* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].addTextureNames(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resolveTextures__10tCharModelP16cBoarderTextures);
#ifdef SKIP_ASM
void tCharModel::resolveTextures(cBoarderTextures* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].resolveTextures(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", __13cBoarderModel);
#ifdef SKIP_ASM
cBoarderModel::cBoarderModel() : NumSkeletons(0)
{
    Loaded = 0;
    Models = 0;
    NumModels = 0;
    ShadowModel = 0;
}
#endif

INCLUDE_ASM("animation/boardermodel", _$_13cBoarderModel);
#ifdef SKIP_ASM
cBoarderModel::~cBoarderModel()
{
    reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", reset__13cBoarderModel);
#ifdef SKIP_ASM
void cBoarderModel::reset()
{
    Models = 0;
    NumModels = 0;
    NumSkeletons = 0;
    ShadowModel = 0;
    Loaded = 0;
    First.reset();
    Second.reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", resetBoards__FP13cBoarderModel);
#ifdef SKIP_ASM
// Descriptive name: Drops the board parts of every model and empties the second pool.
void resetBoards(cBoarderModel* model)
{
    for (int i = 0; i < model->NumModels; i++) {
        cBoarderModelPart* part = model->Models[i].getPart(kModelPart_Board);
        if (part) {
            part->clear();
        }
    }
    model->NumSkeletons = 0;
    model->Loaded = 0;
    model->Second.reset();
}
#endif

INCLUDE_ASM("animation/boardermodel", setupParts__13cBoarderModelP8t4Matrixf);
#ifdef SKIP_ASM
// Descriptive names: what setupParts sets in a skeleton and in a part. They take the array's elements by reference;
// retail's order of the addresses shows it, and it differs from that of getSkeleton and &array[i].
static inline void setPartId(cBoarderSkeleton& skeleton, int id)
{
    skeleton.PartId = id;
}
static inline void setTargets(cBoarderSkeleton& skeleton, int count)
{
    skeleton.NumJoints = count;
    skeleton.Joints = 0;
}
static inline void setJoints(cBoarderSkeleton& skeleton, int count, tAnimJoint* joints)
{
    skeleton.NumJoints = count;
    skeleton.Joints = joints;
}
static inline void setPose(cBoarderModelPart* part, cBoarderSkeleton& skeleton, t4Matrix& joints, t4Matrix& start)
{
    part->Skeleton = &skeleton;
    part->Matrices = &joints;
    part->InverseStartMatrices = &start;
}

// Gives each of the models' parts its skeleton and matrices, sets the matrices its joints start with, and turns the ones
// in InverseStartMatrices round: all 50 the first time, later only the board's.
void cBoarderModel::setupParts(t4Matrix* matrices, float value)
{
    BoneMatrices = matrices;
    for (int i = 0; i < kMaxParts; i++) {
        Parts[i] = 0;
        PartSkeletons[i] = -1;
    }
    for (int i = 0; i < NumModels; i++) {
        tCharModel* model = &Models[i];
        for (int j = 0; j < model->NumParts; j++) {
            cBoarderModelPart* part = &model->Parts[j];
            int numJoints = part->Header->mNumBones;
            int numTargets = part->Header->mNumMorphTargs;
            int id = part->Header->mPartId;
            if (numJoints || numTargets) {
                int index = 0;
                int offset = 0;
                for (; index < NumSkeletons; index++) {
                    offset += Skeletons[index].getNumJoints();
                    if (Skeletons[index].PartId == id) {
                        break;
                    }
                }
                setPose(part, Skeletons[index], matrices[offset], model->InverseStartMatrices[offset]);
                if (index > NumSkeletons - 1) {
                    NumSkeletons++;
                    setPartId(Skeletons[index], id);
                    Parts[id] = part;
                    PartSkeletons[id] = index;
                    if (numTargets) {
                        setTargets(Skeletons[index], numTargets);
                    } else {
                        setJoints(Skeletons[index], numJoints, part->Joints);
                        Skeletons[index].FirstMaskBit = offset;
                    }
                }
            }
        }
        for (int j = 0; j < model->NumParts; j++) {
            cBoarderModelPart* part = &model->Parts[j];
            if (!part->IsScaled) {
                for (int k = 0; k < part->Header->mNumBones; k++) {
                    setFrameMatrix(part->InverseStartMatrices[k], part->Joints[k].StartPosition, part->Joints[k].StartAngles);
                }
            }
        }
        for (int j = 0; j < model->NumParts; j++) {
            cBoarderModelPart* part = &model->Parts[j];
            if (!part->IsScaled) {
                for (int k = 0; k < part->Header->mNumBones; k++) {
                    if (part->Joints[k].ParentPartId >= 0) {
                        cBoarderModelPart* other = model->getPart(part->Joints[k].ParentPartId);
                        part->InverseStartMatrices[k] =
                            part->InverseStartMatrices[k] * other->InverseStartMatrices[part->Joints[k].ParentJoint];
                    }
                }
            }
        }
        if (model->IsSetUp == 0) {
            model->IsSetUp = 1;
            for (int j = 0; j < kMaxBones; j++) {
                model->InverseStartMatrices[j].transposeInverse();
                t4Matrix scale = t4Matrix::Identity;
                scale = scale.scale(t4Vector(value, value, value, 1.0f));
                model->InverseStartMatrices[j] = model->InverseStartMatrices[j] * scale;
            }
        } else {
            model->InverseStartMatrices[kBoardMatrix].transposeInverse();
            t4Matrix scale = t4Matrix::Identity;
            scale = scale.scale(t4Vector(value, value, value, 1.0f));
            model->InverseStartMatrices[kBoardMatrix] = model->InverseStartMatrices[kBoardMatrix] * scale;
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", allocModels__13cBoarderModeli);
#ifdef SKIP_ASM
void cBoarderModel::allocModels(int count)
{
    Models = reinterpret_cast<tCharModel*>(First.alloc(count * sizeof(tCharModel)));
    for (int i = 0; i < count; i++) {
        tCharModel* model = new (&Models[i]) tCharModel;
        model->Bank = &First;
        model->BoardBank = &Second;
    }
    NumModels = count;
}
#endif

INCLUDE_ASM("animation/boardermodel", render__13cBoarderModeli);
#ifdef SKIP_ASM
// Descriptive name: a part by its number, by reference; retail keeps the pointer to its header twice in the callers.
static inline cBoarderModelPart& getPartAt(tCharModel* model, int index)
{
    return model->Parts[index];
}

void cBoarderModel::render(int index)
{
    int partOffsets[32];
    int offset = 0;
    memset(partOffsets, 0, sizeof(partOffsets));
    tCharModel* model = Models;
    for (int i = 0; i < model->NumParts; i++) {
        cBoarderModelPart& part = getPartAt(model, i);
        partOffsets[part.Header->mPartId] = offset;
        for (int j = 0; j < part.Header->mNumBones; j++) {
            gBoneMatrices[offset + j] = part.InverseStartMatrices[j] * getBoneMatrices()[offset + j];
        }
        offset += part.Header->mNumBones;
    }
    model = &Models[index];
    cAppMan::TheAppMan->GraphicsMan->GenerateBlendedMatrices(gBoneMatrices, partOffsets, model->BlendedMatrices,
                                                    model->NumBlendedMatrices, 0);
    cAppMan::TheAppMan->GraphicsMan->DrawCharModel(&Models[index], BoneMatrices);
}
#endif

INCLUDE_ASM("animation/boardermodel", func_00207E50__13cBoarderModeli);
#ifdef SKIP_ASM
void cBoarderModel::func_00207E50(int index)
{
    for (int i = 0; i < getModels()[index].NumParts; i++) {
        cBoarderModelPart* part = &getModels()[index].Parts[i];
        if (part->Header->mNumMorphTargs) {
            cAppMan::TheAppMan->GraphicsMan->func_001EA2E8(part, part->Skeleton->MorphWeights);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", renderShadow__13cBoarderModelP13cPlayerShadowRC5tARGBT2);
#ifdef SKIP_ASM
// Draws the model's shadow: sends the shadow texture's projection for the bones, then the shadow in the second colour.
void cBoarderModel::renderShadow(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2)
{
    if (ShadowModel) {
        t4Matrix projection = shadow->mTUVProjMat;
        t4Vector scale = shadow->mTUVScale;
        t4Vector translation = shadow->mTUVTrans;
        cAppMan::TheAppMan->GraphicsMan->SetShadowCharMatrices(0x19, reinterpret_cast<int>(BoneMatrices),
                                              reinterpret_cast<const unsigned long*>(&projection),
                                              reinterpret_cast<const unsigned long*>(&scale),
                                              reinterpret_cast<const unsigned long*>(&translation));
        int same = 0;
        if (colour.R == colour2.R) {
            same = 1;
        }
        cAppMan::TheAppMan->GraphicsMan->DrawCharShadowModel(same, 0, this, colour2);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", drawFullDetail__13cBoarderModeli);
#ifdef SKIP_ASM
void cBoarderModel::drawFullDetail(int index)
{
    if (index == 0) {
        int partOffsets[32];
        int offset = 0;
        memset(partOffsets, 0, sizeof(partOffsets));
        tCharModel* model = Models;
        model->Unknown58F0 = 0;
        for (int i = 0; i < model->NumParts; i++) {
            cBoarderModelPart& part = getPartAt(model, i);
            partOffsets[part.Header->mPartId] = offset;
            for (int j = 0; j < part.Header->mNumBones; j++) {
                gBoneMatrices[offset + j] = part.InverseStartMatrices[j] * getBoneMatrices()[offset + j];
            }
            offset += part.Header->mNumBones;
        }
        cAppMan::TheAppMan->GraphicsMan->GenerateBlendedMatrices(gBoneMatrices, partOffsets, model->BlendedMatrices,
                                                        model->NumBlendedMatrices, 0);
        cAppMan::TheAppMan->GraphicsMan->DrawCharModel(Models, BoneMatrices);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", setScale__13cBoarderModelf);
#ifdef SKIP_ASM
void cBoarderModel::setScale(float value)
{
    cBoarderSkeleton* skeleton = Skeletons;
    for (int i = 0; i < kMaxParts; i++, skeleton++) {
        skeleton->Scale = value;
    }
    for (int i = 0; i < NumModels; i++) {
        Models[i].setScale(value);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", addTextureNames__13cBoarderModelP16cBoarderTextures);
#ifdef SKIP_ASM
void cBoarderModel::addTextureNames(cBoarderTextures* textures)
{
    for (int i = 0; i < NumModels; i++) {
        Models[i].addTextureNames(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", resolveTextures__13cBoarderModelP16cBoarderTextures);
#ifdef SKIP_ASM
void cBoarderModel::resolveTextures(cBoarderTextures* textures)
{
    for (int i = 0; i < NumModels; i++) {
        Models[i].resolveTextures(textures);
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", transformHotSpot__13cBoarderModeliiP8t4Matrix);
#ifdef SKIP_ASM
t4Vector cBoarderModel::transformHotSpot(int part, int index, t4Matrix* matrices)
{
    return Parts[part]->transformHotSpot(index, matrices);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseBoard__13cBoarderModelP8t4Matrix);
#ifdef SKIP_ASM
void cBoarderModel::poseBoard(t4Matrix* matrix)
{
    Parts[kModelPart_Board]->poseChildren(-1, matrix);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseBody__13cBoarderModelP8t4Matrix);
#ifdef SKIP_ASM
void cBoarderModel::poseBody(t4Matrix* matrix)
{
    Parts[kModelPart_Body]->poseChildren(-1, matrix);
}
#endif

INCLUDE_ASM("animation/boardermodel", poseBodyWithIK__13cBoarderModelP8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void cBoarderModel::poseBodyWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    Parts[kModelPart_Body]->poseWithIK(matrix, first, second);
}
#endif

INCLUDE_ASM("animation/boardermodel", copyBones__13cBoarderModel);
#ifdef SKIP_ASM
// Poses the parts from the third on, whose joints hang on other parts'.
void cBoarderModel::copyBones()
{
    for (int i = 2; i < kMaxParts; i++) {
        if (Parts[i]) {
            Parts[i]->copyBones(Parts);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", linkArchive__11cMdfArchivePC11tMdfArchive);
#ifdef SKIP_ASM
void cMdfArchive::linkArchive(const tMdfArchive* archive)
{
    const char* base = reinterpret_cast<const char*>(archive);
    ArchiveHeader = archive;
    ModelHeaders = reinterpret_cast<const tMdfModelHeader*>(base + archive->mHeaderOffset);
    Data = base + archive->mBodyOffset;
}
#endif

INCLUDE_ASM("animation/boardermodel", addModelPart__11cMdfArchivePCcP10tCharModel);
#ifdef SKIP_ASM
void cMdfArchive::addModelPart(const char* name, tCharModel* model)
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        const tMdfModelHeader* header = &ModelHeaders[i];
        if (func_002FD398(header->Name, name, 15) == 0) {
            model->addPart(header, Data + header->DataOffset);
            return;
        }
    }
}
#endif

INCLUDE_ASM("animation/boardermodel", _GLOBAL_$I$create__11cMdfMemBanki);

INCLUDE_ASM("animation/boardermodel", func_002085E8);

INCLUDE_ASM("animation/boardermodel", func_00208628);

INCLUDE_ASM("animation/boardermodel", func_00208658);

INCLUDE_ASM("animation/boardermodel", func_00208698);
