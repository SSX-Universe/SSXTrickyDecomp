#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00203E98.h"
#include "bx/appman.h"
#include "realmem.h"
#include "realstream.h"
#include "render/ps2graphicsman.h"
#include "string.h"

int func_002FD478(const char* a, const char* b, int length);
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00203E98__18cAIUnknown79CTimeri);
#ifdef SKIP_ASM
void cAIUnknown79CTimer::func_00203E98(int size)
{
    Size = size + 0x80;
    Block = new ("MdfMemBank", 0) char[Size];
    func_00203FA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_18cAIUnknown79CTimer);
#ifdef SKIP_ASM
cAIUnknown79CTimer::~cAIUnknown79CTimer()
{
    delete[] Block;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00203F60__18cAIUnknown79CTimeri);
#ifdef SKIP_ASM
char* cAIUnknown79CTimer::func_00203F60(int size)
{
    char* piece = Current;
    int rounded = size / 128 * 128 + 128;

    Used += rounded;
    Current += rounded;
    return piece;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00203FA0__18cAIUnknown79CTimer);
#ifdef SKIP_ASM
void cAIUnknown79CTimer::func_00203FA0()
{
    Current = reinterpret_cast<char*>((reinterpret_cast<int>(Block) + 127) / 128 * 128);
    Used = Current - Block;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", __14cAIUnknown4838);
#ifdef SKIP_ASM
cAIUnknown4838::cAIUnknown4838()
{
    func_00204048();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", _$_14cAIUnknown4838);
#ifdef SKIP_ASM
cAIUnknown4838::~cAIUnknown4838()
{
    func_00204048();
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204048__14cAIUnknown4838);
#ifdef SKIP_ASM
// 48.6%: string.h declares the fill value as an int
void cAIUnknown4838::func_00204048()
{
    NumTextures = 0;
    MEM_fill(TextureIds, 0xFFFFFFFF, sizeof(TextureIds));
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204068__14cAIUnknown4838);
#ifdef SKIP_ASM
void cAIUnknown4838::func_00204068()
{
    func_002044C0("head");
    func_002044C0("helm");
    func_002044C0("boot");
    func_002044C0("suit");
    func_002044C0("bord");

    char* data = new ("dummy", 0x10) char[0x10000];
    TextureIds[0] = D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[1] = D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[2] = D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[3] = D_00337C58->Unknown724->AddTexture(data, "plr", 256, 256, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    TextureIds[4] = D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 3, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002042A0__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
void cAIUnknown4838::func_002042A0(const char* path)
{
    void* shapes = func_002C8A70(path, 0x10);
    func_002042E8(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002042E8__14cAIUnknown4838Pv);
#ifdef SKIP_ASM
// 97.5%: retail hoists the address of the name first
void cAIUnknown4838::func_002042E8(void* shapes)
{
    for (int i = 0; i < NumTextures; i++) {
        SHAPE* shape = func_002C2528(shapes, Names[i]);
        if (shape) {
            TextureIds[i] = D_00337C58->Unknown724->AddTexture(shape, "plr", GM_TEXTYPE_DYNAMIC);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002043B0__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
void cAIUnknown4838::func_002043B0(const char* path)
{
    void* shapes = func_002C8A70(path, 0x10);
    func_002043F8(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002043F8__14cAIUnknown4838Pv);
#ifdef SKIP_ASM
void cAIUnknown4838::func_002043F8(void* shapes)
{
    int count = NumTextures;

    for (int i = 0; i < count; i++) {
        int texture = func_00204588(i);
        SHAPE* shape = func_002C2528(shapes, Names[i]);
        if (shape && texture >= 0) {
            D_00337C58->Unknown724->SetNewTextureData(texture, shape);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_002044C0__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
int cAIUnknown4838::func_002044C0(const char* name)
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

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204588__14cAIUnknown4838i);
#ifdef SKIP_ASM
int cAIUnknown4838::func_00204588(int index)
{
    return TextureIds[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204598__14cAIUnknown4838PCc);
#ifdef SKIP_ASM
int cAIUnknown4838::func_00204598(const char* name)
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

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204638);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204810);

INCLUDE_ASM("_Unknown/tu_00203E98", func_002049B0);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204B80);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204CB8);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204E00);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00204F28);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00205018);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00205068);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00205080);

INCLUDE_ASM("_Unknown/tu_00203E98", func_002054C8);

INCLUDE_ASM("_Unknown/tu_00203E98", func_002054F0);

INCLUDE_ASM("_Unknown/tu_00203E98", func_002055C0);

INCLUDE_ASM("_Unknown/tu_00203E98", func_00205670);
