#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00203E98.h"
#include "bx/appman.h"
#include "gamesock_libc.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realstream.h"
#include "render/ps2graphicsman.h"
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

