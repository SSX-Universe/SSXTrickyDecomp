#include "common.h"
#ifdef SKIP_ASM
// The order is retail's: its .rodata has the type names of these headers' classes, the last declared first.
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "ai/boardercache.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate_inline.h"
#include "ai/boardermodel.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "render/bxps2tex.h"
#include "render/charmodel.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_001C7E90.h"
#include "_Unknown/tu_00203E98.h"
#include "gamesock_libc.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realstream.h"
#include "string.h"

int func_002FD478(const char* a, const char* b, int length);

static inline t3vect& operator*=(t3vect& v, float scale)
{
    v.x() *= scale;
    v.y() *= scale;
    v.z() *= scale;
    return v;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", create__18cAIUnknown79CTimeri);
#ifdef SKIP_ASM
void cAIUnknown79CTimer::create(int size)
{
    Size = size + 0x80;
    Block = new ("MdfMemBank", 0) char[Size];
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_18cAIUnknown79CTimer);
#ifdef SKIP_ASM
cAIUnknown79CTimer::~cAIUnknown79CTimer()
{
    delete[] Block;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", alloc__18cAIUnknown79CTimeri);
#ifdef SKIP_ASM
char* cAIUnknown79CTimer::alloc(int size)
{
    char* piece = Current;
    int rounded = size / 128 * 128 + 128;

    Used += rounded;
    Current += rounded;
    return piece;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", reset__18cAIUnknown79CTimer);
#ifdef SKIP_ASM
void cAIUnknown79CTimer::reset()
{
    Current = reinterpret_cast<char*>((reinterpret_cast<int>(Block) + 127) / 128 * 128);
    Used = Current - Block;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", __14cAIUnknown4838);
#ifdef SKIP_ASM
cAIUnknown4838::cAIUnknown4838()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_14cAIUnknown4838);
#ifdef SKIP_ASM
cAIUnknown4838::~cAIUnknown4838()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", reset__14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown4838::reset()
{
    NumTextures = 0;
    MEM_fill(TextureIds, 0xFFFFFFFF, sizeof(TextureIds));
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", createTextures__14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown4838::createTextures()
{
    addName("head");
    addName("helm");
    addName("boot");
    addName("suit");
    addName("bord");

    char* data = new ("dummy", 0x10) char[0x10000];
    TextureIds[0] = cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[1] = cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[2] = cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[3] = cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 256, 256, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[4] = cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", loadTextureFile__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
void cAIUnknown4838::loadTextureFile(const char* path)
{
    void* shapes = FILE_loadpack(path, 0x10);
    loadTextures(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", loadTextures__14cAIUnknown4838Pv);
#ifdef SKIP_ASM
// 97.5%, see doc/problematic_functions.md: retail hoists the address of the name first
void cAIUnknown4838::loadTextures(void* shapes)
{
    for (int i = 0; i < NumTextures; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, Names[i]);
        if (shape) {
            TextureIds[i] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "plr", GM_TEXTYPE_DYNAMIC);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", updateTextureFile__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
void cAIUnknown4838::updateTextureFile(const char* path)
{
    void* shapes = FILE_loadpack(path, 0x10);
    updateTextures(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", updateTextures__14cAIUnknown4838Pv);
#ifdef SKIP_ASM
void cAIUnknown4838::updateTextures(void* shapes)
{
    int count = NumTextures;

    for (int i = 0; i < count; i++) {
        int texture = getTextureId(i);
        SHAPE* shape = SHAPE_locatez(shapes, Names[i]);
        if (shape && texture >= 0) {
            cAppMan::TheAppMan->Unknown724->SetNewTextureData(texture, shape);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", addName__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
int cAIUnknown4838::addName(const char* name)
{
    if (name[0] == 0) {
        return -1;
    }
    for (int i = 0; i < NumTextures; i++) {
        if (func_002FD478(Names[i], name, 4) == 0) {
            return i;
        }
    }
    MEM_copy(Names[NumTextures], name, 4);
    Names[NumTextures][4] = 0;
    return NumTextures++;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", getTextureId__14cAIUnknown4838i);
#ifdef SKIP_ASM
int cAIUnknown4838::getTextureId(int index)
{
    return TextureIds[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", findTextureId__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
int cAIUnknown4838::findTextureId(const char* name)
{
    if (name[0] == 0) {
        return -1;
    }
    for (int i = 0; i < NumTextures; i++) {
        if (func_002FD478(Names[i], name, 4) == 0) {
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

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204638__FP14tUnknown204638f);
#ifdef SKIP_ASM
// 90.3%, see doc/problematic_functions.md: the mask of the last tag
tUnknown204638* func_00204638(tUnknown204638* packet, float scale)
{
    tUnknown204638* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tUnknown204638Runs* runs;
    int numRuns;
    int total;
    char* data;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        total = 0;
        runs = reinterpret_cast<tUnknown204638Runs*>(tag);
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
        if (kind == 6) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204810__FP14tUnknown204638f);
#ifdef SKIP_ASM
tUnknown204638* func_00204810(tUnknown204638* tag, float scale)
{
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tUnknown204638Runs* runs;
    int numRuns;
    int total;
    char* data;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        total = 0;
        runs = reinterpret_cast<tUnknown204638Runs*>(tag);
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
        if (kind == 6) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002049B0__FP14tUnknown204638fi);
#ifdef SKIP_ASM
tUnknown204638* func_002049B0(tUnknown204638* tag, float scale, int count)
{
    unsigned long value;
    int size;
    t3vect* vertex;
    tUnknown204638Runs* runs;
    int numRuns;
    int total;
    char* data;

    value = tag->Tag;
    size = static_cast<int>(value) & 0xFFFF;
    tag++;
    total = 0;
    runs = reinterpret_cast<tUnknown204638Runs*>(tag);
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

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204B80__FP14tUnknown204638f);
#ifdef SKIP_ASM
tUnknown204638* func_00204B80(tUnknown204638* packet, float scale)
{
    tUnknown204638* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tUnknown204638Runs* runs;
    int numRuns;
    tUnknown204638Run* run;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        runs = reinterpret_cast<tUnknown204638Runs*>(tag);
        numRuns = runs->NumRuns;
        run = runs->Runs;
        vertex = reinterpret_cast<t3vect*>(reinterpret_cast<char*>(run) + (numRuns * 16 + 0x30));
        for (int i = 0; i < numRuns; i++) {
            int count = run->Unknown4;
            for (int j = 0; j < count; j++) {
                *vertex *= scale;
                vertex++;
            }
            vertex += run->Unknown8;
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
        if (kind == 6) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204CB8__FP14tUnknown204638f);
#ifdef SKIP_ASM
tUnknown204638* func_00204CB8(tUnknown204638* packet, float scale)
{
    tUnknown204638* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tUnknown204638Runs* runs;
    int numRuns;
    int total;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        total = 0;
        runs = reinterpret_cast<tUnknown204638Runs*>(tag);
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
        if (kind == 6) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204E00__FP14tUnknown204638f);
#ifdef SKIP_ASM
tUnknown204638* func_00204E00(tUnknown204638* packet, float scale)
{
    tUnknown204638* tag = packet;
    unsigned long value;
    int size;
    int kind;
    t3vect* vertex;
    tUnknown204638Runs* runs;
    int numRuns;
    tUnknown204638Run* run;
    int done = 0;

    do {
        value = tag->Tag;
        size = static_cast<int>(value) & 0xFFFF;
        tag++;
        runs = reinterpret_cast<tUnknown204638Runs*>(tag);
        numRuns = runs->NumRuns;
        run = runs->Runs;
        vertex = reinterpret_cast<t3vect*>(reinterpret_cast<char*>(run) + (numRuns * 16 + 0x30));
        for (int i = 0; i < numRuns; i++) {
            int count = run->Unknown4;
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
        if (kind == 6) {
            tag++;
            tag += size;
            done = 1;
        }
    } while (!done);
    return tag;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", scaleTracks__12tMdfMaterialiif);
#ifdef SKIP_ASM
void tMdfMaterial::scaleTracks(int unused, int count, float scale)
{
    if (Flags & 0x100) {
        for (int i = 0; i < NumTracks; i++) {
            for (int j = 0; j < Tracks[i].NumKeys; j++) {
                func_002049B0(reinterpret_cast<tUnknown204638*>(Tracks[i].Keys[j].Packet), scale, count);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_14cUnknown205018);
#ifdef SKIP_ASM
cUnknown205018::~cUnknown205018()
{
    clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", clear__14cUnknown205018);
#ifdef SKIP_ASM
void cUnknown205018::clear()
{
    Header = 0;
    IsScaled = 0;
    Scale = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", load__14cUnknown205018PC15tMdfModelHeaderPCv);
#ifdef SKIP_ASM
void cUnknown205018::load(const tMdfModelHeader* header, const void* data)
{
    if (header->mPartId == 1) {
        Header = reinterpret_cast<tMdfModelHeader*>(Unknown44->alloc(sizeof(tMdfModelHeader)));
        *Header = *header;
        Data = Unknown44->alloc(header->DataSize);
        memcpy(Data, data, header->DataSize);
    } else {
        Header = reinterpret_cast<tMdfModelHeader*>(Unknown40->alloc(sizeof(tMdfModelHeader)));
        *Header = *header;
        Data = Unknown40->alloc(header->DataSize);
        memcpy(Data, data, header->DataSize);
    }

    char* base = Data;
    Unknown18 = reinterpret_cast<tAnimJoint*>(base + header->Unknown18);
    Names = reinterpret_cast<tUnknown205080Names*>(base);
    MatrixBlocks = reinterpret_cast<tMpfMatrixBlock*>(base + header->Unknown2C);
    for (int i = 0; i < header->Unknown3E; i++) {
        MatrixBlocks[i].Ids = reinterpret_cast<int*>(base + reinterpret_cast<int>(MatrixBlocks[i].Ids));
    }
    BlendedMatrices = reinterpret_cast<tMdfBlendedMatrix*>(base + header->Unknown30);
    for (int i = 0; i < header->Unknown3C; i++) {
        BlendedMatrices[i].m_matrixList =
            reinterpret_cast<tMdfBlendedMatrixComponent*>(base + reinterpret_cast<int>(BlendedMatrices[i].m_matrixList));
    }
    Unknown1C = reinterpret_cast<tUnknown205080Unknown1C*>(base + header->Unknown1C);
    Unknown20 = reinterpret_cast<tUnknown205080Unknown20*>(base + header->Unknown28);
    Materials = reinterpret_cast<tMdfMaterial*>(base + header->MaterialOffset);
    for (int i = 0; i < header->mNumMaterialGroups; i++) {
        Materials[i].Tracks = reinterpret_cast<tMdfTrack*>(base + reinterpret_cast<int>(Materials[i].Tracks));
        for (int j = 0; j < Materials[i].NumTracks; j++) {
            Materials[i].Tracks[j].Keys = reinterpret_cast<tMdfKey*>(
                base + reinterpret_cast<int>(Materials[i].Tracks[j].Keys));
            for (int k = 0; k < Materials[i].Tracks[j].NumKeys; k++) {
                Materials[i].Tracks[j].Keys[k].Packet = reinterpret_cast<unsigned int>(base) + Materials[i].Tracks[j].Keys[k].Packet;
                Materials[i].Tracks[j].Keys[k].MorphPacket += Materials[i].Tracks[j].Keys[k].Packet;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002054C8__14cUnknown205018iPi);
#ifdef SKIP_ASM
char* cUnknown205018::func_002054C8(int index, int* unknown0)
{
    *unknown0 = Unknown20[index].Unknown0;
    return Data + Unknown20[index].Unknown4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", setScale__14cUnknown205018f);
#ifdef SKIP_ASM
void cUnknown205018::setScale(float scale)
{
    if (!IsScaled) {
        Scale = scale;
        IsScaled = 1;
        for (int i = 0; i < Header->mNumBones; i++) {
            Unknown18[i].Unknown18 *= scale;
        }
        for (int i = 0; i < Header->Unknown46; i++) {
            Unknown1C[i].Unknown0 *= scale;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", addTextureNames__14cUnknown205018P14cAIUnknown4838);
#ifdef SKIP_ASM
void cUnknown205018::addTextureNames(cAIUnknown4838* textures)
{
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < Header->NumNames; j++) {
            textures->addName(Names[j].Names[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", resolveTextures__14cUnknown205018P14cAIUnknown4838);
#ifdef SKIP_ASM
void cUnknown205018::resolveTextures(cAIUnknown4838* textures)
{
    if (!IsScaled) {
        tMdfMaterial* materials = Materials;

        for (int i = 0; i < Header->mNumMaterialGroups; i++) {
            if (func_002FD478(Names[materials[i].TextureId].Names[0], "boot", 4) == 0) {
                materials[i].Flags |= 0x8000;
            }
            const tUnknown205080Names* names = &Names[materials[i].TextureId];
            float value;
            if (names->Names[3][0]) {
                value = names->Unknown14;
            } else if (names->Names[4][0]) {
                value = -names->Unknown14;
            } else {
                value = 0.0f;
            }
            materials[i].EnvMap = static_cast<int>(value * 127.0f);
            materials[i].TextureId = textures->findTextureId(names->Names[0]);
        }
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00203E98", D_0039E510);

INCLUDE_RODATA("_Unknown/tu_00203E98", D_0039E518);

INCLUDE_RODATA("_Unknown/tu_00203E98", D_0039E520);

INCLUDE_RODATA("_Unknown/tu_00203E98", D_0039E528);

INCLUDE_RODATA("_Unknown/tu_00203E98", D_0039E530);

#ifdef SKIP_ASM

int func_002FD398(const char* a, const char* b, int length); // like strncmp
inline void* operator new(unsigned int, void* where) { return where; }
void fSinCos(float angle, float* sine, float* cosine); // the sine and cosine of an angle

t4Vector operator*(float scale, const t4Vector& vector);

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
t4Matrix gBoneMatrices[50];
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", poseChildren__14cUnknown205018iP8t4Matrix);
#ifdef SKIP_ASM
void cUnknown205018::poseChildren(int parent, t4Matrix* matrix)
{
    for (int i = 0; i < Header->mNumBones; i++) {
        if (Unknown18[i].Unknown12 == parent) {
            poseJoint(Unknown04[i], *matrix, Unknown00->Unknown108[i], Unknown00->Unknown000[i]);
            poseChildren(i, &Unknown04[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002059F8__14cUnknown205018iP8t4Matrix);
#ifdef SKIP_ASM
t4Vector cUnknown205018::func_002059F8(int index, t4Matrix* matrices)
{
    return matrices[Unknown1C[index].UnknownC] * t4Vector(Unknown1C[index].Unknown0, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", poseWithIK__14cUnknown205018P8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void cUnknown205018::poseWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    poseJoint(Unknown04[0], *matrix, Unknown00->Unknown108[0], Unknown00->Unknown000[0]);
    for (int i = 1; i < 13; i++) {
        poseJoint(Unknown04[i], Unknown04[Unknown18[i].Unknown12], Unknown00->Unknown108[i], Unknown00->Unknown000[i]);
    }
    solveTwoBoneIK(16, 17, 18, first, Unknown04);
    solveTwoBoneIK(13, 14, 15, second, Unknown04);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", solveTwoBoneIK__14cUnknown205018iiiPC8t4VectorP8t4Matrix);
#ifdef SKIP_ASM
// SSX 3's t4Matrix::setRotation: the rotation by an angle about an axis.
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

// SSX 3's t4Matrix::preRotate: rotates about an axis before the matrix, which keeps its position.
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
void cUnknown205018::solveTwoBoneIK(int joint, int joint2, int joint3, const t4Vector* target, t4Matrix* matrices)
{
    poseJoint(matrices[joint], matrices[Unknown18[joint].Unknown12], Unknown18[joint].Unknown18,
              Unknown00->Unknown000[joint]);
    t4Vector origin = getRow(matrices[joint], 3);
    t4Vector direction = *target - origin;
    float inverse = 1.0f / ~direction;
    direction *= inverse;
    float bend = getBend(getX(Unknown18[joint2].Unknown18) * inverse, getX(Unknown18[joint3].Unknown18) * inverse);
    if (bend < 0.2f) {
        bend = 0.2f;
    }
    float sine;
    float cosine;
    fSinCos(bend, &sine, &cosine);
    // Where the end is with the second bone turned, first from this joint and then in the model. The match needs the names of
    // these vectors and of the angle (94 to 99% without one of them).
    t4Vector reach(getX(Unknown18[joint2].Unknown18) + cosine * getX(Unknown18[joint3].Unknown18),
                   sine * getX(Unknown18[joint3].Unknown18), 0.0f, 1.0f);
    t4Vector end = matrices[joint] * reach;
    t4Vector current = !(end - origin);
    t4Vector axis = direction % current;
    float length = ~axis;
    if (length > 0.001f) {
        axis /= length;
        float angle = EA::Math::fASin(length < 0.99999f ? length : 0.99999f);
        preRotate(matrices[joint], t4Vector(asT3(axis), 0.0f), angle);
    }
    poseJoint(matrices[joint2], matrices[joint], Unknown18[joint2].Unknown18, t3Vector(0.0f, 0.0f, -bend));
    matrices[joint3].Rows[3] = matrices[joint2] * t4Vector(Unknown18[joint3].Unknown18, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", copyBones__14cUnknown205018PP14cUnknown205018);
#ifdef SKIP_ASM
// Poses every joint from its parent, which may be in another part.
void cUnknown205018::copyBones(cUnknown205018** parts)
{
    for (int i = 0; i < Header->mNumBones; i++) {
        Unknown04[i] = parts[Unknown18[i].Unknown10]->Unknown04[Unknown18[i].Unknown12];
        t4Matrix local;
        setFrameMatrix(local, Unknown00->Unknown108[i], Unknown00->Unknown000[i]);
        Unknown04[i] *= local;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_10tCharModel);
#ifdef SKIP_ASM
tCharModel::~tCharModel()
{
    Parts = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", addPart__10tCharModelPC15tMdfModelHeaderPCv);
#ifdef SKIP_ASM
// Loads a part in place of the one with the same part ID, or in the first free place.
void tCharModel::addPart(const tMdfModelHeader* header, const void* data)
{
    int id = header->mPartId;
    int index = Unknown08[id];
    if (index < 0) {
        for (index = 0; index < NumParts; index++) {
            if (!Parts[index].Header) {
                break;
            }
        }
    }
    Unknown08[id] = index;
    Parts[index].load(header, data);
    mergeBlendedMatrices();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", isEqual__FPC26tMdfBlendedMatrixComponentT0);
#ifdef SKIP_ASM
// Descriptive name: Tells whether two weights of a blended matrix are equal.
int isEqual(const tMdfBlendedMatrixComponent* a, const tMdfBlendedMatrixComponent* b)
{
    return a->m_iMatrixId == b->m_iMatrixId && a->m_iPartId == b->m_iPartId && a->m_iWeight == b->m_iWeight;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", isEqual__FPC17tMdfBlendedMatrixT0);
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

INCLUDE_ASM("_Unknown/tu_00203E98", mergeBlendedMatrices__10tCharModel);
#ifdef SKIP_ASM
// Gathers the parts' blended matrices, each different one once.
void tCharModel::mergeBlendedMatrices()
{
    for (int i = 0; i < NumParts; i++) {
        cUnknown205018* part = &Parts[i];
        const tMdfModelHeader* header = part->Header;
        if (!header) {
            break;
        }
        for (int j = 0; j < header->Unknown3C; j++) {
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

INCLUDE_ASM("_Unknown/tu_00203E98", allocParts__10tCharModeli);
#ifdef SKIP_ASM
void tCharModel::allocParts(int numParts)
{
    Parts = reinterpret_cast<cUnknown205018*>(Unknown58F4->alloc(numParts * sizeof(cUnknown205018)));
    for (int i = 0; i < numParts; i++) {
        new (&Parts[i]) cUnknown205018(Unknown58F4, Unknown58F8);
    }
    NumParts = numParts;
    for (int i = 0; i < 17; i++) {
        Unknown08[i] = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", setScale__10tCharModelf);
#ifdef SKIP_ASM
void tCharModel::setScale(float scale)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].setScale(scale);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", addTextureNames__10tCharModelP14cAIUnknown4838);
#ifdef SKIP_ASM
void tCharModel::addTextureNames(cAIUnknown4838* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].addTextureNames(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", resolveTextures__10tCharModelP14cAIUnknown4838);
#ifdef SKIP_ASM
void tCharModel::resolveTextures(cAIUnknown4838* textures)
{
    for (int i = 0; i < NumParts; i++) {
        Parts[i].resolveTextures(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", __13cAIUnknown79C);
#ifdef SKIP_ASM
cAIUnknown79C::cAIUnknown79C() : Unknown20(0)
{
    Unknown3F14 = 0;
    Unknown3F18 = 0;
    Unknown3F1C = 0;
    Unknown3F20 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_13cAIUnknown79C);
#ifdef SKIP_ASM
cAIUnknown79C::~cAIUnknown79C()
{
    func_002070A8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002070A8__13cAIUnknown79C);
#ifdef SKIP_ASM
void cAIUnknown79C::func_002070A8()
{
    Unknown3F18 = 0;
    Unknown3F1C = 0;
    Unknown20 = 0;
    Unknown3F20 = 0;
    Unknown3F14 = 0;
    First.reset();
    Second.reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", resetBoards__FP13cAIUnknown79C);
#ifdef SKIP_ASM
// Drops what the parts with ID 1 loaded, and all that is in the second block.
// Descriptive name: Drops the board parts of every model and empties the second pool.
void resetBoards(cAIUnknown79C* model)
{
    for (int i = 0; i < model->Unknown3F1C; i++) {
        cUnknown205018* part = model->Unknown3F18[i].getPart(1);
        if (part) {
            part->clear();
        }
    }
    model->Unknown20 = 0;
    model->Unknown3F14 = 0;
    model->Second.reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00207198__13cAIUnknown79CP8t4Matrixf);
#ifdef SKIP_ASM
// Descriptive names: what func_00207198 sets in a skeleton and in a part. They take the array's elements by reference;
// retail's order of the addresses shows it, and it differs from that of getSkeleton and &array[i].
static inline void setChild(cAIUnknown7C0& skeleton, int id)
{
    skeleton.Unknown384 = id;
}
static inline void setTargets(cAIUnknown7C0& skeleton, int count)
{
    skeleton.Unknown38C = count;
    skeleton.Unknown388 = 0;
}
static inline void setJoints(cAIUnknown7C0& skeleton, int count, tAnimJoint* joints)
{
    skeleton.Unknown38C = count;
    skeleton.Unknown388 = joints;
}
static inline void setPose(cUnknown205018* part, cAIUnknown7C0& skeleton, t4Matrix& joints, t4Matrix& start)
{
    part->Unknown00 = &skeleton;
    part->Unknown04 = &joints;
    part->Unknown08 = &start;
}

// Gives each of the models' parts its skeleton and matrices, sets the matrices its joints start with, and turns the ones
// at Unknown4C70 round: all 50 the first time, later only the board's.
void cAIUnknown79C::func_00207198(t4Matrix* matrices, float value)
{
    Unknown3D80 = matrices;
    for (int i = 0; i < 17; i++) {
        Unknown3CF8[i] = 0;
        Unknown3D3C[i] = -1;
    }
    for (int i = 0; i < Unknown3F1C; i++) {
        tCharModel* model = &Unknown3F18[i];
        for (int j = 0; j < model->NumParts; j++) {
            cUnknown205018* part = &model->Parts[j];
            int numJoints = part->Header->mNumBones;
            int numTargets = part->Header->mNumMorphTargs;
            int id = part->Header->mPartId;
            if (numJoints || numTargets) {
                int index = 0;
                int offset = 0;
                for (; index < Unknown20; index++) {
                    offset += Unknown24[index].getNumJoints();
                    if (Unknown24[index].Unknown384 == id) {
                        break;
                    }
                }
                setPose(part, Unknown24[index], matrices[offset], model->Unknown4C70[offset]);
                if (index > Unknown20 - 1) {
                    Unknown20++;
                    setChild(Unknown24[index], id);
                    Unknown3CF8[id] = part;
                    Unknown3D3C[id] = index;
                    if (numTargets) {
                        setTargets(Unknown24[index], numTargets);
                    } else {
                        setJoints(Unknown24[index], numJoints, part->Unknown18);
                        Unknown24[index].Unknown390 = offset;
                    }
                }
            }
        }
        for (int j = 0; j < model->NumParts; j++) {
            cUnknown205018* part = &model->Parts[j];
            if (!part->IsScaled) {
                for (int k = 0; k < part->Header->mNumBones; k++) {
                    setFrameMatrix(part->Unknown08[k], part->Unknown18[k].Unknown18, part->Unknown18[k].Unknown24);
                }
            }
        }
        for (int j = 0; j < model->NumParts; j++) {
            cUnknown205018* part = &model->Parts[j];
            if (!part->IsScaled) {
                for (int k = 0; k < part->Header->mNumBones; k++) {
                    if (part->Unknown18[k].Unknown10 >= 0) {
                        cUnknown205018* other = model->getPart(part->Unknown18[k].Unknown10);
                        part->Unknown08[k] = part->Unknown08[k] * other->Unknown08[part->Unknown18[k].Unknown12];
                    }
                }
            }
        }
        if (model->Unknown4C == 0) {
            model->Unknown4C = 1;
            for (int j = 0; j < 50; j++) {
                model->Unknown4C70[j].transposeInverse();
                t4Matrix scale = t4Matrix::Identity;
                scale = scale.scale(t4Vector(value, value, value, 1.0f));
                model->Unknown4C70[j] = model->Unknown4C70[j] * scale;
            }
        } else {
            model->Unknown4C70[19].transposeInverse();
            t4Matrix scale = t4Matrix::Identity;
            scale = scale.scale(t4Vector(value, value, value, 1.0f));
            model->Unknown4C70[19] = model->Unknown4C70[19] * scale;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", allocModels__13cAIUnknown79Ci);
#ifdef SKIP_ASM
void cAIUnknown79C::allocModels(int count)
{
    Unknown3F18 = reinterpret_cast<tCharModel*>(First.alloc(count * sizeof(tCharModel)));
    for (int i = 0; i < count; i++) {
        tCharModel* model = new (&Unknown3F18[i]) tCharModel;
        model->Unknown58F4 = &First;
        model->Unknown58F8 = &Second;
    }
    Unknown3F1C = count;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", render__13cAIUnknown79Ci);
#ifdef SKIP_ASM
// Descriptive name: a part by its number, by reference; retail keeps the pointer to its header twice in the callers.
static inline cUnknown205018& getPartAt(tCharModel* model, int index)
{
    return model->Parts[index];
}

void cAIUnknown79C::render(int index)
{
    int partOffsets[32];
    int offset = 0;
    memset(partOffsets, 0, sizeof(partOffsets));
    tCharModel* model = Unknown3F18;
    for (int i = 0; i < model->NumParts; i++) {
        cUnknown205018& part = getPartAt(model, i);
        partOffsets[part.Header->mPartId] = offset;
        for (int j = 0; j < part.Header->mNumBones; j++) {
            gBoneMatrices[offset + j] = part.Unknown08[j] * getBoneMatrices()[offset + j];
        }
        offset += part.Header->mNumBones;
    }
    model = &Unknown3F18[index];
    cAppMan::TheAppMan->Unknown724->GenerateBlendedMatrices(gBoneMatrices, partOffsets, model->BlendedMatrices,
                                                    model->NumBlendedMatrices, 0);
    cAppMan::TheAppMan->Unknown724->func_001DF478(&Unknown3F18[index], Unknown3D80);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00207E50__13cAIUnknown79Ci);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00207E50(int index)
{
    for (int i = 0; i < getModels()[index].NumParts; i++) {
        cUnknown205018* part = &getModels()[index].Parts[i];
        if (part->Header->mNumMorphTargs) {
            cAppMan::TheAppMan->Unknown724->func_001EA2E8(part, part->Unknown00->Unknown210);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", renderShadow__13cAIUnknown79CP13cPlayerShadowRC5tARGBT2);
#ifdef SKIP_ASM
// Draws the model's shadow: sends the shadow texture's projection for the bones, then the shadow in the second colour.
void cAIUnknown79C::renderShadow(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2)
{
    if (Unknown3F20) {
        t4Matrix projection = shadow->mTUVProjMat;
        t4Vector scale = shadow->mTUVScale;
        t4Vector translation = shadow->mTUVTrans;
        cAppMan::TheAppMan->Unknown724->func_001DFE30(0x19, reinterpret_cast<int>(Unknown3D80),
                                              reinterpret_cast<const unsigned long*>(&projection),
                                              reinterpret_cast<const unsigned long*>(&scale),
                                              reinterpret_cast<const unsigned long*>(&translation));
        int same = 0;
        if (colour.R == colour2.R) {
            same = 1;
        }
        cAppMan::TheAppMan->Unknown724->func_001DFF88(same, 0, this, colour2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00208010__13cAIUnknown79Ci);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00208010(int index)
{
    if (index == 0) {
        int partOffsets[32];
        int offset = 0;
        memset(partOffsets, 0, sizeof(partOffsets));
        tCharModel* model = Unknown3F18;
        model->Unknown58F0 = 0;
        for (int i = 0; i < model->NumParts; i++) {
            cUnknown205018& part = getPartAt(model, i);
            partOffsets[part.Header->mPartId] = offset;
            for (int j = 0; j < part.Header->mNumBones; j++) {
                gBoneMatrices[offset + j] = part.Unknown08[j] * getBoneMatrices()[offset + j];
            }
            offset += part.Header->mNumBones;
        }
        cAppMan::TheAppMan->Unknown724->GenerateBlendedMatrices(gBoneMatrices, partOffsets, model->BlendedMatrices,
                                                        model->NumBlendedMatrices, 0);
        cAppMan::TheAppMan->Unknown724->func_001DF478(Unknown3F18, Unknown3D80);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", setScale__13cAIUnknown79Cf);
#ifdef SKIP_ASM
void cAIUnknown79C::setScale(float value)
{
    cAIUnknown7C0* skeleton = Unknown24;
    for (int i = 0; i < 17; i++, skeleton++) {
        skeleton->Unknown380 = value;
    }
    for (int i = 0; i < Unknown3F1C; i++) {
        Unknown3F18[i].setScale(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", addTextureNames__13cAIUnknown79CP14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown79C::addTextureNames(cAIUnknown4838* textures)
{
    for (int i = 0; i < Unknown3F1C; i++) {
        Unknown3F18[i].addTextureNames(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", resolveTextures__13cAIUnknown79CP14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown79C::resolveTextures(cAIUnknown4838* textures)
{
    for (int i = 0; i < Unknown3F1C; i++) {
        Unknown3F18[i].resolveTextures(textures);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", transformHotSpot__13cAIUnknown79CiiP8t4Matrix);
#ifdef SKIP_ASM
t4Vector cAIUnknown79C::transformHotSpot(int part, int index, t4Matrix* matrices)
{
    return Unknown3CF8[part]->func_002059F8(index, matrices);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", poseBoard__13cAIUnknown79CP8t4Matrix);
#ifdef SKIP_ASM
void cAIUnknown79C::poseBoard(t4Matrix* matrix)
{
    Unknown3CF8[1]->poseChildren(-1, matrix);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", poseBody__13cAIUnknown79CP8t4Matrix);
#ifdef SKIP_ASM
void cAIUnknown79C::poseBody(t4Matrix* matrix)
{
    Unknown3CF8[0]->poseChildren(-1, matrix);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", poseBodyWithIK__13cAIUnknown79CP8t4MatrixPC8t4VectorT2);
#ifdef SKIP_ASM
void cAIUnknown79C::poseBodyWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second)
{
    Unknown3CF8[0]->poseWithIK(matrix, first, second);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", copyBones__13cAIUnknown79C);
#ifdef SKIP_ASM
// Poses the parts from the third on, whose joints hang on other parts'.
void cAIUnknown79C::copyBones()
{
    for (int i = 2; i < 17; i++) {
        if (Unknown3CF8[i]) {
            Unknown3CF8[i]->copyBones(Unknown3CF8);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", linkArchive__11cMdfArchivePC11tMdfArchive);
#ifdef SKIP_ASM
void cMdfArchive::linkArchive(const tMdfArchive* archive)
{
    const char* base = reinterpret_cast<const char*>(archive);
    ArchiveHeader = archive;
    ModelHeaders = reinterpret_cast<const tMdfModelHeader*>(base + archive->mHeaderOffset);
    Data = base + archive->mBodyOffset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", addModelPart__11cMdfArchivePCcP10tCharModel);
#ifdef SKIP_ASM
void cMdfArchive::addModelPart(const char* name, tCharModel* model)
{
    for (int i = 0; i < ArchiveHeader->mNumModels; i++) {
        const tMdfModelHeader* header = &ModelHeaders[i];
        if (func_002FD398(header->Name, name, 15) == 0) {
            model->addPart(header, Data + header->Unknown10);
            return;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _GLOBAL_$I$create__18cAIUnknown79CTimeri);

INCLUDE_ASM("_Unknown/tu_00203E98", func_002085E8);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00208628);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00208658);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00208698);
