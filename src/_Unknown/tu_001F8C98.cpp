#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_001F8C98.h"
#include "bx/appman.h"
#include "main/loadmodules.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realstream.h"
#include "render/ps2graphicsman.h"

// A texture file and the flags it is loaded with.
struct tUnknown33F3B8 {
    const char* Path;
    int Flags;
};
// A picture and the name of its shape.
struct tUnknown340A20 {
    int Index;
    const char* Name;
};
extern tUnknown33F3B8 D_0033F3B8[];
extern tUnknown340A20 D_00340A20[30];
extern tUnknown1F9E50 D_003D2060; // the picture a negative index gives

void func_001F9CA0(void* pictures, int file, int async);
int func_001F9D28(void* pictures);
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F8C98__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F8C98(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "gene");
    if (shape) {
        Unknown15E8[0] = D_00337C58->Unknown724->AddTexture(shape, "gene", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "trik");
    if (shape) {
        Unknown15E8[1] = D_00337C58->Unknown724->AddTexture(shape, "trik", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "cons");
    if (shape) {
        Unknown15E8[2] = D_00337C58->Unknown724->AddTexture(shape, "cons", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "fe_1");
    if (shape) {
        Unknown15E8[3] = D_00337C58->Unknown724->AddTexture(shape, "fe_1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "fe_2");
    if (shape) {
        Unknown15E8[4] = D_00337C58->Unknown724->AddTexture(shape, "fe_2", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "ps2c");
    if (shape) {
        Unknown15E8[5] = D_00337C58->Unknown724->AddTexture(shape, "ps2c", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "dvd1");
    if (shape) {
        Unknown15E8[6] = D_00337C58->Unknown724->AddTexture(shape, "dvd1", GM_TEXTYPE_DYNAMIC);
    }

    Unknown0008[0].Texture = Unknown15E8[0];
    Unknown0008[1].Texture = Unknown15E8[1];
    Unknown0008[2].Texture = Unknown15E8[2];
    Unknown0008[3].Texture = Unknown15E8[3];
    Unknown0008[4].Texture = Unknown15E8[3];
    Unknown0008[5].Texture = Unknown15E8[3];
    Unknown0008[6].Texture = Unknown15E8[3];
    Unknown0008[7].Texture = Unknown15E8[3];
    Unknown0008[8].Texture = Unknown15E8[3];
    Unknown0008[9].Texture = Unknown15E8[3];
    Unknown0008[10].Texture = Unknown15E8[3];
    Unknown0008[11].Texture = Unknown15E8[3];
    Unknown0008[12].Texture = Unknown15E8[3];
    Unknown0008[13].Texture = Unknown15E8[3];
    Unknown0008[14].Texture = Unknown15E8[3];
    Unknown0008[15].Texture = Unknown15E8[3];
    Unknown0008[16].Texture = Unknown15E8[3];
    Unknown0008[17].Texture = Unknown15E8[3];
    Unknown0008[18].Texture = Unknown15E8[3];
    Unknown0008[19].Texture = Unknown15E8[3];
    Unknown0008[20].Texture = Unknown15E8[3];
    Unknown0008[21].Texture = Unknown15E8[3];
    Unknown0008[22].Texture = Unknown15E8[3];
    Unknown0008[23].Texture = Unknown15E8[3];
    Unknown0008[24].Texture = Unknown15E8[3];
    Unknown0008[25].Texture = Unknown15E8[3];
    Unknown0008[26].Texture = Unknown15E8[3];
    Unknown0008[27].Texture = Unknown15E8[3];
    Unknown0008[28].Texture = Unknown15E8[3];
    Unknown0008[29].Texture = Unknown15E8[3];
    Unknown0008[30].Texture = Unknown15E8[3];
    Unknown0008[31].Texture = Unknown15E8[3];
    Unknown0008[32].Texture = Unknown15E8[3];
    Unknown0008[33].Texture = Unknown15E8[3];
    Unknown0008[34].Texture = Unknown15E8[3];
    Unknown0008[35].Texture = Unknown15E8[3];
    Unknown0008[36].Texture = Unknown15E8[3];
    Unknown0008[37].Texture = Unknown15E8[3];
    Unknown0008[38].Texture = Unknown15E8[4];
    Unknown0008[39].Texture = Unknown15E8[4];
    Unknown0008[40].Texture = Unknown15E8[3];
    Unknown0008[41].Texture = Unknown15E8[3];
    Unknown0008[42].Texture = Unknown15E8[3];
    Unknown0008[43].Texture = Unknown15E8[4];
    Unknown0008[44].Texture = Unknown15E8[3];
    Unknown0008[45].Texture = Unknown15E8[4];
    Unknown0008[46].Texture = Unknown15E8[4];
    Unknown0008[47].Texture = Unknown15E8[6];
    Unknown0008[48].Texture = Unknown15E8[4];
    Unknown0008[49].Texture = Unknown15E8[4];
    Unknown0008[50].Texture = Unknown15E8[4];
    Unknown0008[51].Texture = Unknown15E8[4];
    Unknown0008[52].Texture = Unknown15E8[4];
    Unknown0008[53].Texture = Unknown15E8[4];
    Unknown0008[54].Texture = Unknown15E8[4];
    Unknown0008[55].Texture = Unknown15E8[4];
    Unknown0008[56].Texture = Unknown15E8[4];
    Unknown0008[57].Texture = Unknown15E8[4];
    Unknown0008[58].Texture = Unknown15E8[4];
    Unknown0008[59].Texture = Unknown15E8[4];
    Unknown0008[60].Texture = Unknown15E8[4];
    Unknown0008[61].Texture = Unknown15E8[5];
    Unknown0008[62].Texture = Unknown15E8[3];
    Unknown0008[63].Texture = Unknown15E8[3];
    Unknown0008[64].Texture = Unknown15E8[3];
    Unknown0008[65].Texture = Unknown15E8[3];
    Unknown0008[66].Texture = Unknown15E8[3];
    Unknown0008[67].Texture = Unknown15E8[3];
    Unknown0008[68].Texture = Unknown15E8[3];
    Unknown0008[69].Texture = Unknown15E8[3];
    Unknown0008[70].Texture = Unknown15E8[3];
    Unknown0008[71].Texture = Unknown15E8[3];
    Unknown0008[72].Texture = Unknown15E8[3];
    Unknown0008[73].Texture = Unknown15E8[3];
    Unknown0008[74].Texture = Unknown15E8[3];
    Unknown0008[75].Texture = Unknown15E8[3];
    Unknown0008[76].Texture = Unknown15E8[3];
    Unknown0008[77].Texture = Unknown15E8[3];
    Unknown0008[78].Texture = Unknown15E8[3];
    Unknown0008[79].Texture = Unknown15E8[5];
    Unknown0008[80].Texture = Unknown15E8[5];
    Unknown0008[81].Texture = Unknown15E8[5];
    Unknown0008[82].Texture = Unknown15E8[5];
    Unknown0008[83].Texture = Unknown15E8[3];
    Unknown0008[84].Texture = Unknown15E8[3];
    Unknown0008[85].Texture = Unknown15E8[3];
    Unknown0008[86].Texture = Unknown15E8[3];
    Unknown0008[87].Texture = Unknown15E8[3];
    Unknown0008[88].Texture = Unknown15E8[3];
    Unknown0008[89].Texture = Unknown15E8[3];
    Unknown0008[90].Texture = Unknown15E8[3];
    Unknown0008[91].Texture = Unknown15E8[3];
    Unknown0008[92].Texture = Unknown15E8[3];
    Unknown0008[93].Texture = Unknown15E8[3];
    Unknown0008[94].Texture = Unknown15E8[3];
    Unknown0008[95].Texture = Unknown15E8[3];
    Unknown0008[96].Texture = Unknown15E8[3];
    Unknown0008[97].Texture = Unknown15E8[3];
    Unknown0008[98].Texture = Unknown15E8[3];
    Unknown0008[99].Texture = Unknown15E8[3];
    Unknown0008[100].Texture = Unknown15E8[3];
    Unknown0008[101].Texture = Unknown15E8[3];
    Unknown0008[102].Texture = Unknown15E8[3];
    Unknown0008[103].Texture = Unknown15E8[3];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9080__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9080(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "map1");
    if (shape) {
        Unknown15E8[0] = D_00337C58->Unknown724->AddTexture(shape, "map1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "map4");
    if (shape) {
        Unknown15E8[1] = D_00337C58->Unknown724->AddTexture(shape, "map4", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "hud1");
    if (shape) {
        Unknown15E8[2] = D_00337C58->Unknown724->AddTexture(shape, "hud1", GM_TEXTYPE_DYNAMIC);
    }

    Unknown0008[0].Texture = Unknown15E8[0];
    Unknown0008[1].Texture = Unknown15E8[1];
    Unknown0008[2].Texture = Unknown15E8[1];
    Unknown0008[3].Texture = Unknown15E8[1];
    Unknown0008[4].Texture = Unknown15E8[1];
    Unknown0008[5].Texture = Unknown15E8[1];
    Unknown0008[6].Texture = Unknown15E8[1];
    Unknown0008[7].Texture = Unknown15E8[1];
    Unknown0008[8].Texture = Unknown15E8[1];
    Unknown0008[9].Texture = Unknown15E8[1];
    Unknown0008[10].Texture = Unknown15E8[1];
    Unknown0008[11].Texture = Unknown15E8[1];
    Unknown0008[12].Texture = Unknown15E8[1];
    Unknown0008[13].Texture = Unknown15E8[1];
    Unknown0008[14].Texture = Unknown15E8[1];
    Unknown0008[15].Texture = Unknown15E8[1];
    Unknown0008[16].Texture = Unknown15E8[1];
    Unknown0008[17].Texture = Unknown15E8[1];
    Unknown0008[18].Texture = Unknown15E8[1];
    Unknown0008[19].Texture = Unknown15E8[1];
    Unknown0008[20].Texture = Unknown15E8[1];
    Unknown0008[21].Texture = Unknown15E8[1];
    Unknown0008[22].Texture = Unknown15E8[1];
    Unknown0008[23].Texture = Unknown15E8[1];
    Unknown0008[24].Texture = Unknown15E8[1];
    Unknown0008[25].Texture = Unknown15E8[1];
    Unknown0008[26].Texture = Unknown15E8[1];
    Unknown0008[27].Texture = Unknown15E8[1];
    Unknown0008[28].Texture = Unknown15E8[1];
    Unknown0008[29].Texture = Unknown15E8[1];
    Unknown0008[30].Texture = Unknown15E8[1];
    Unknown0008[31].Texture = Unknown15E8[0];
    Unknown0008[32].Texture = Unknown15E8[0];
    Unknown0008[33].Texture = Unknown15E8[0];
    Unknown0008[34].Texture = Unknown15E8[0];
    Unknown0008[35].Texture = Unknown15E8[0];
    Unknown0008[36].Texture = Unknown15E8[0];
    Unknown0008[37].Texture = Unknown15E8[0];
    Unknown0008[38].Texture = Unknown15E8[1];
    Unknown0008[39].Texture = Unknown15E8[1];
    Unknown0008[40].Texture = Unknown15E8[1];
    Unknown0008[41].Texture = Unknown15E8[1];
    Unknown0008[42].Texture = Unknown15E8[1];
    Unknown0008[43].Texture = Unknown15E8[1];
    Unknown0008[44].Texture = Unknown15E8[1];
    Unknown0008[45].Texture = Unknown15E8[1];
    Unknown0008[46].Texture = Unknown15E8[0];
    Unknown0008[47].Texture = Unknown15E8[1];
    Unknown0008[48].Texture = Unknown15E8[1];
    Unknown0008[49].Texture = Unknown15E8[1];
    Unknown0008[50].Texture = Unknown15E8[1];
    Unknown0008[51].Texture = Unknown15E8[1];
    Unknown0008[52].Texture = Unknown15E8[1];
    Unknown0008[53].Texture = Unknown15E8[1];
    Unknown0008[54].Texture = Unknown15E8[1];
    Unknown0008[55].Texture = Unknown15E8[1];
    Unknown0008[56].Texture = Unknown15E8[0];
    Unknown0008[57].Texture = Unknown15E8[0];
    Unknown0008[58].Texture = Unknown15E8[0];
    Unknown0008[59].Texture = Unknown15E8[0];
    Unknown0008[60].Texture = Unknown15E8[0];
    Unknown0008[61].Texture = Unknown15E8[0];
    Unknown0008[62].Texture = Unknown15E8[1];
    Unknown0008[63].Texture = Unknown15E8[1];
    Unknown0008[64].Texture = Unknown15E8[1];
    Unknown0008[65].Texture = Unknown15E8[1];
    Unknown0008[66].Texture = Unknown15E8[1];
    Unknown0008[67].Texture = Unknown15E8[1];
    Unknown0008[68].Texture = Unknown15E8[1];
    Unknown0008[69].Texture = Unknown15E8[0];
    Unknown0008[70].Texture = Unknown15E8[0];
    Unknown0008[71].Texture = Unknown15E8[0];
    Unknown0008[72].Texture = Unknown15E8[0];
    Unknown0008[73].Texture = Unknown15E8[0];
    Unknown0008[74].Texture = Unknown15E8[0];
    Unknown0008[75].Texture = Unknown15E8[0];
    Unknown0008[76].Texture = Unknown15E8[0];
    Unknown0008[77].Texture = Unknown15E8[0];
    Unknown0008[78].Texture = Unknown15E8[0];
    Unknown0008[79].Texture = Unknown15E8[0];
    Unknown0008[80].Texture = Unknown15E8[0];
    Unknown0008[81].Texture = Unknown15E8[0];
    Unknown0008[82].Texture = Unknown15E8[1];
    Unknown0008[83].Texture = Unknown15E8[1];
    Unknown0008[84].Texture = Unknown15E8[1];
    Unknown0008[85].Texture = Unknown15E8[1];
    Unknown0008[86].Texture = Unknown15E8[0];
    Unknown0008[87].Texture = Unknown15E8[0];
    Unknown0008[88].Texture = Unknown15E8[2];
    Unknown0008[89].Texture = Unknown15E8[2];
    Unknown0008[90].Texture = Unknown15E8[2];
    Unknown0008[91].Texture = Unknown15E8[2];
    Unknown0008[92].Texture = Unknown15E8[2];
    Unknown0008[93].Texture = Unknown15E8[2];
    Unknown0008[94].Texture = Unknown15E8[2];
    Unknown0008[95].Texture = Unknown15E8[2];
    Unknown0008[96].Texture = Unknown15E8[2];
    Unknown0008[97].Texture = Unknown15E8[2];
    Unknown0008[98].Texture = Unknown15E8[2];
    Unknown0008[99].Texture = Unknown15E8[2];
    Unknown0008[100].Texture = Unknown15E8[2];
    Unknown0008[101].Texture = Unknown15E8[2];
    Unknown0008[102].Texture = Unknown15E8[2];
    Unknown0008[103].Texture = Unknown15E8[2];
    Unknown0008[104].Texture = Unknown15E8[2];
    Unknown0008[105].Texture = Unknown15E8[2];
    Unknown0008[106].Texture = Unknown15E8[2];
    Unknown0008[107].Texture = Unknown15E8[2];
    Unknown0008[108].Texture = Unknown15E8[2];
    Unknown0008[109].Texture = Unknown15E8[2];
    Unknown0008[110].Texture = Unknown15E8[2];
    Unknown0008[111].Texture = Unknown15E8[2];
    Unknown0008[112].Texture = Unknown15E8[2];
    Unknown0008[113].Texture = Unknown15E8[2];
    Unknown0008[114].Texture = Unknown15E8[2];
    Unknown0008[115].Texture = Unknown15E8[2];
    Unknown0008[116].Texture = Unknown15E8[2];
    Unknown0008[117].Texture = Unknown15E8[2];
    Unknown0008[118].Texture = Unknown15E8[2];
    Unknown0008[119].Texture = Unknown15E8[2];
    Unknown0008[120].Texture = Unknown15E8[2];
    Unknown0008[121].Texture = Unknown15E8[2];
    Unknown0008[122].Texture = Unknown15E8[2];
    Unknown0008[123].Texture = Unknown15E8[2];
    Unknown0008[124].Texture = Unknown15E8[2];
    Unknown0008[125].Texture = Unknown15E8[2];
    Unknown0008[126].Texture = Unknown15E8[2];
    Unknown0008[127].Texture = Unknown15E8[2];
    Unknown0008[128].Texture = Unknown15E8[2];
    Unknown0008[129].Texture = Unknown15E8[2];
    Unknown0008[130].Texture = Unknown15E8[2];
    Unknown0008[131].Texture = Unknown15E8[2];
    Unknown0008[132].Texture = Unknown15E8[2];
    Unknown0008[133].Texture = Unknown15E8[2];
    Unknown0008[134].Texture = Unknown15E8[2];
    Unknown0008[135].Texture = Unknown15E8[2];
    Unknown0008[136].Texture = Unknown15E8[2];
    Unknown0008[137].Texture = Unknown15E8[2];
    Unknown0008[138].Texture = Unknown15E8[2];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F93C8__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F93C8(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "loa1");
    if (shape) {
        Unknown15E8[0] = D_00337C58->Unknown724->AddTexture(shape, "loa1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "loa2");
    if (shape) {
        Unknown15E8[1] = D_00337C58->Unknown724->AddTexture(shape, "loa2", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "lcon");
    if (shape) {
        Unknown15E8[2] = D_00337C58->Unknown724->AddTexture(shape, "lcon", GM_TEXTYPE_DYNAMIC);
    }

    Unknown0008[0].Texture = Unknown15E8[0];
    Unknown0008[1].Texture = Unknown15E8[0];
    Unknown0008[2].Texture = Unknown15E8[0];
    Unknown0008[3].Texture = Unknown15E8[0];
    Unknown0008[4].Texture = Unknown15E8[0];
    Unknown0008[5].Texture = Unknown15E8[0];
    Unknown0008[6].Texture = Unknown15E8[1];
    Unknown0008[7].Texture = Unknown15E8[1];
    Unknown0008[8].Texture = Unknown15E8[1];
    Unknown0008[9].Texture = Unknown15E8[1];
    Unknown0008[10].Texture = Unknown15E8[1];
    Unknown0008[11].Texture = Unknown15E8[1];
    Unknown0008[12].Texture = Unknown15E8[1];
    Unknown0008[13].Texture = Unknown15E8[1];
    Unknown0008[14].Texture = Unknown15E8[1];
    Unknown0008[15].Texture = Unknown15E8[1];
    Unknown0008[16].Texture = Unknown15E8[1];
    Unknown0008[17].Texture = Unknown15E8[0];
    Unknown0008[18].Texture = Unknown15E8[0];
    Unknown0008[19].Texture = Unknown15E8[0];
    Unknown0008[20].Texture = Unknown15E8[2];
    Unknown0008[21].Texture = Unknown15E8[0];
    Unknown0008[22].Texture = Unknown15E8[0];
    Unknown0008[23].Texture = Unknown15E8[0];
    Unknown0008[24].Texture = Unknown15E8[0];
    Unknown0008[25].Texture = Unknown15E8[0];
    Unknown0008[26].Texture = Unknown15E8[0];
    Unknown0008[27].Texture = Unknown15E8[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9550__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9550(void* shapes)
{
    for (int i = 0; i < 30; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, D_00340A20[i].Name);
        if (shape) {
            D_00337C58->Unknown724->SetNewTextureData(Unknown1610[D_00340A20[i].Index].Texture, shape);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9608__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9608(void* shapes)
{
    SHAPE* shape = reinterpret_cast<SHAPE*>(SHAPE_pointer(shapes, 0));
    if (shape) {
        D_00337C58->Unknown724->SetNewTextureData(Unknown0008[134].Texture, shape);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9660__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9660(void* shapes)
{
    tUnknown340A20 pictures[] = {
        { 124, "rpb1" },
        { 125, "rpb2" },
        { 126, "rpb3" },
        { 127, "rpb4" },
    };
    int used = 0;
    for (int i = 0; i < 4; i++) {
        int index = 124 + used;
        SHAPE* shape = SHAPE_locatez(shapes, pictures[i].Name);
        if (shape) {
            used++;
            D_00337C58->Unknown724->SetNewTextureData(Unknown0008[index].Texture, shape);
            Unknown0008[pictures[i].Index].Texture = Unknown0008[index].Texture;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9798__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9798(void* shapes)
{
    tUnknown340A20 pictures[] = {
        { 113, "dved" },
        { 114, "dvlu" },
        { 115, "dvmc" },
        { 116, "dvmo" },
        { 117, "dvzo" },
        { 118, "dvel" },
        { 119, "dvps" },
        { 120, "dvse" },
        { 121, "dvbr" },
        { 122, "dvma" },
        { 104, "dssx" },
        { 105, "dtra" },
        { 106, "dtrk" },
        { 107, "dcha" },
        { 108, "dvoi" },
        { 109, "dmus" },
        { 110, "daud" },
        { 111, "djuk" },
        { 112, "ddem" },
    };
    int used = 0;
    for (int i = 0; i < 19; i++) {
        int index = 124 + used;
        SHAPE* shape = SHAPE_locatez(shapes, pictures[i].Name);
        if (shape) {
            used++;
            D_00337C58->Unknown724->SetNewTextureData(Unknown0008[index].Texture, shape);
            Unknown0008[pictures[i].Index].Texture = Unknown0008[index].Texture;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9970__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9970(int file, int async)
{
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, 0x10);
        func_001F8C98(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F99F8__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F99F8(int file, int async)
{
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        func_001F9080(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9A80__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9A80(int file, int async)
{
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        func_001F93C8(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 2;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9B08__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9B08(int file, int async)
{
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        func_001F9550(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 3;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9B90__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9B90(int file, int async)
{
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        func_001F9608(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 4;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9C18__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9C18(int file, int async)
{
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        func_001F9660(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 5;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9CA0__FPvii);
#ifdef SKIP_ASM
void func_001F9CA0(void* pictures, int file, int async)
{
    cUnknown1F8C98* self = static_cast<cUnknown1F8C98*>(pictures);
    const tUnknown33F3B8* entry = &D_0033F3B8[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        self->func_001F9798(shapes);
        REAL__MEM_free(shapes);
    } else {
        self->Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        self->Unknown0000 = 6;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9D28__FPv);
#ifdef SKIP_ASM
// 97.5%, see doc/problematic_functions.md
// Finishes a load started with `async`; returns 1 when nothing is left to load.
int func_001F9D28(void* pictures)
{
    cUnknown1F8C98* self = static_cast<cUnknown1F8C98*>(pictures);
    if (self->Unknown0004) {
        int status = ASYNCFILE_getstatus(self->Unknown0004);
        if (status != 1) {
            return 0;
        }
        void* shapes;
        ASYNCFILE_release(self->Unknown0004, &shapes, 0);
        if (self->Unknown0000 == 0) {
            self->func_001F8C98(shapes);
        } else if (self->Unknown0000 == 1) {
            self->func_001F9080(shapes);
        } else if (self->Unknown0000 == 2) {
            self->func_001F93C8(shapes);
        } else if (self->Unknown0000 == 3) {
            self->func_001F9550(shapes);
        } else if (self->Unknown0000 == 4) {
            self->func_001F9608(shapes);
        } else if (self->Unknown0000 == 5) {
            self->func_001F9660(shapes);
        } else if (self->Unknown0000 == 6) {
            self->func_001F9798(shapes);
        }
        REAL__MEM_free(shapes);
        self->Unknown0004 = 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9E50__FPvi);
#ifdef SKIP_ASM
void* func_001F9E50(void* base, int index)
{
    if (index < 0) {
        return &D_003D2060;
    }
    return &static_cast<cUnknown1F8C98*>(base)->Unknown0008[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9E78__14cUnknown1F8C98i);
#ifdef SKIP_ASM
tUnknown1F9E50* cUnknown1F8C98::func_001F9E78(int index)
{
    return &Unknown0008[124 + index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9E90__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9E90(int to, int from)
{
    Unknown0008[to] = Unknown0008[from];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9EE8__14cUnknown1F8C98iRC14tUnknown1F9E50);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9EE8(int index, const tUnknown1F9E50& picture)
{
    Unknown0008[index] = picture;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9F38__14cUnknown1F8C98);
#ifdef SKIP_ASM
// 98.2%, see doc/problematic_functions.md
void cUnknown1F8C98::func_001F9F38()
{
    char* data = new ("dummy", 0x10) char[0x4000];
    for (int i = 0; i < 10; i++) {
        Unknown1610[i].Texture =
            D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    }
    Unknown0008[134].Texture =
        D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif
