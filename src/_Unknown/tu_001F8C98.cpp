#include "common.h"

// A texture file and the flags it is loaded with.
struct tUnknown33F3B8 {
    const char* Path;
    int Flags;
};
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#ifdef SKIP_ASM
#include "_Unknown/tu_001F8C98.h"
#include "bx/appman.h"
#include "main/loadmodules.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realstream.h"
#include "render/ps2graphicsman.h"

#endif

// A picture and the name of its shape.
struct tUnknown340A20 {
    int Index;
    const char* Name;
};

#ifdef SKIP_ASM
extern tUnknown33F3B8 D_0033F3B8[];
extern tUnknown340A20 D_00340A20[30];
static tOverlayRecord D_003D2060; // the picture a negative index gives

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

    Unknown0008[0].Unknown00 = Unknown15E8[0];
    Unknown0008[1].Unknown00 = Unknown15E8[1];
    Unknown0008[2].Unknown00 = Unknown15E8[2];
    Unknown0008[3].Unknown00 = Unknown15E8[3];
    Unknown0008[4].Unknown00 = Unknown15E8[3];
    Unknown0008[5].Unknown00 = Unknown15E8[3];
    Unknown0008[6].Unknown00 = Unknown15E8[3];
    Unknown0008[7].Unknown00 = Unknown15E8[3];
    Unknown0008[8].Unknown00 = Unknown15E8[3];
    Unknown0008[9].Unknown00 = Unknown15E8[3];
    Unknown0008[10].Unknown00 = Unknown15E8[3];
    Unknown0008[11].Unknown00 = Unknown15E8[3];
    Unknown0008[12].Unknown00 = Unknown15E8[3];
    Unknown0008[13].Unknown00 = Unknown15E8[3];
    Unknown0008[14].Unknown00 = Unknown15E8[3];
    Unknown0008[15].Unknown00 = Unknown15E8[3];
    Unknown0008[16].Unknown00 = Unknown15E8[3];
    Unknown0008[17].Unknown00 = Unknown15E8[3];
    Unknown0008[18].Unknown00 = Unknown15E8[3];
    Unknown0008[19].Unknown00 = Unknown15E8[3];
    Unknown0008[20].Unknown00 = Unknown15E8[3];
    Unknown0008[21].Unknown00 = Unknown15E8[3];
    Unknown0008[22].Unknown00 = Unknown15E8[3];
    Unknown0008[23].Unknown00 = Unknown15E8[3];
    Unknown0008[24].Unknown00 = Unknown15E8[3];
    Unknown0008[25].Unknown00 = Unknown15E8[3];
    Unknown0008[26].Unknown00 = Unknown15E8[3];
    Unknown0008[27].Unknown00 = Unknown15E8[3];
    Unknown0008[28].Unknown00 = Unknown15E8[3];
    Unknown0008[29].Unknown00 = Unknown15E8[3];
    Unknown0008[30].Unknown00 = Unknown15E8[3];
    Unknown0008[31].Unknown00 = Unknown15E8[3];
    Unknown0008[32].Unknown00 = Unknown15E8[3];
    Unknown0008[33].Unknown00 = Unknown15E8[3];
    Unknown0008[34].Unknown00 = Unknown15E8[3];
    Unknown0008[35].Unknown00 = Unknown15E8[3];
    Unknown0008[36].Unknown00 = Unknown15E8[3];
    Unknown0008[37].Unknown00 = Unknown15E8[3];
    Unknown0008[38].Unknown00 = Unknown15E8[4];
    Unknown0008[39].Unknown00 = Unknown15E8[4];
    Unknown0008[40].Unknown00 = Unknown15E8[3];
    Unknown0008[41].Unknown00 = Unknown15E8[3];
    Unknown0008[42].Unknown00 = Unknown15E8[3];
    Unknown0008[43].Unknown00 = Unknown15E8[4];
    Unknown0008[44].Unknown00 = Unknown15E8[3];
    Unknown0008[45].Unknown00 = Unknown15E8[4];
    Unknown0008[46].Unknown00 = Unknown15E8[4];
    Unknown0008[47].Unknown00 = Unknown15E8[6];
    Unknown0008[48].Unknown00 = Unknown15E8[4];
    Unknown0008[49].Unknown00 = Unknown15E8[4];
    Unknown0008[50].Unknown00 = Unknown15E8[4];
    Unknown0008[51].Unknown00 = Unknown15E8[4];
    Unknown0008[52].Unknown00 = Unknown15E8[4];
    Unknown0008[53].Unknown00 = Unknown15E8[4];
    Unknown0008[54].Unknown00 = Unknown15E8[4];
    Unknown0008[55].Unknown00 = Unknown15E8[4];
    Unknown0008[56].Unknown00 = Unknown15E8[4];
    Unknown0008[57].Unknown00 = Unknown15E8[4];
    Unknown0008[58].Unknown00 = Unknown15E8[4];
    Unknown0008[59].Unknown00 = Unknown15E8[4];
    Unknown0008[60].Unknown00 = Unknown15E8[4];
    Unknown0008[61].Unknown00 = Unknown15E8[5];
    Unknown0008[62].Unknown00 = Unknown15E8[3];
    Unknown0008[63].Unknown00 = Unknown15E8[3];
    Unknown0008[64].Unknown00 = Unknown15E8[3];
    Unknown0008[65].Unknown00 = Unknown15E8[3];
    Unknown0008[66].Unknown00 = Unknown15E8[3];
    Unknown0008[67].Unknown00 = Unknown15E8[3];
    Unknown0008[68].Unknown00 = Unknown15E8[3];
    Unknown0008[69].Unknown00 = Unknown15E8[3];
    Unknown0008[70].Unknown00 = Unknown15E8[3];
    Unknown0008[71].Unknown00 = Unknown15E8[3];
    Unknown0008[72].Unknown00 = Unknown15E8[3];
    Unknown0008[73].Unknown00 = Unknown15E8[3];
    Unknown0008[74].Unknown00 = Unknown15E8[3];
    Unknown0008[75].Unknown00 = Unknown15E8[3];
    Unknown0008[76].Unknown00 = Unknown15E8[3];
    Unknown0008[77].Unknown00 = Unknown15E8[3];
    Unknown0008[78].Unknown00 = Unknown15E8[3];
    Unknown0008[79].Unknown00 = Unknown15E8[5];
    Unknown0008[80].Unknown00 = Unknown15E8[5];
    Unknown0008[81].Unknown00 = Unknown15E8[5];
    Unknown0008[82].Unknown00 = Unknown15E8[5];
    Unknown0008[83].Unknown00 = Unknown15E8[3];
    Unknown0008[84].Unknown00 = Unknown15E8[3];
    Unknown0008[85].Unknown00 = Unknown15E8[3];
    Unknown0008[86].Unknown00 = Unknown15E8[3];
    Unknown0008[87].Unknown00 = Unknown15E8[3];
    Unknown0008[88].Unknown00 = Unknown15E8[3];
    Unknown0008[89].Unknown00 = Unknown15E8[3];
    Unknown0008[90].Unknown00 = Unknown15E8[3];
    Unknown0008[91].Unknown00 = Unknown15E8[3];
    Unknown0008[92].Unknown00 = Unknown15E8[3];
    Unknown0008[93].Unknown00 = Unknown15E8[3];
    Unknown0008[94].Unknown00 = Unknown15E8[3];
    Unknown0008[95].Unknown00 = Unknown15E8[3];
    Unknown0008[96].Unknown00 = Unknown15E8[3];
    Unknown0008[97].Unknown00 = Unknown15E8[3];
    Unknown0008[98].Unknown00 = Unknown15E8[3];
    Unknown0008[99].Unknown00 = Unknown15E8[3];
    Unknown0008[100].Unknown00 = Unknown15E8[3];
    Unknown0008[101].Unknown00 = Unknown15E8[3];
    Unknown0008[102].Unknown00 = Unknown15E8[3];
    Unknown0008[103].Unknown00 = Unknown15E8[3];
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

    Unknown0008[0].Unknown00 = Unknown15E8[0];
    Unknown0008[1].Unknown00 = Unknown15E8[1];
    Unknown0008[2].Unknown00 = Unknown15E8[1];
    Unknown0008[3].Unknown00 = Unknown15E8[1];
    Unknown0008[4].Unknown00 = Unknown15E8[1];
    Unknown0008[5].Unknown00 = Unknown15E8[1];
    Unknown0008[6].Unknown00 = Unknown15E8[1];
    Unknown0008[7].Unknown00 = Unknown15E8[1];
    Unknown0008[8].Unknown00 = Unknown15E8[1];
    Unknown0008[9].Unknown00 = Unknown15E8[1];
    Unknown0008[10].Unknown00 = Unknown15E8[1];
    Unknown0008[11].Unknown00 = Unknown15E8[1];
    Unknown0008[12].Unknown00 = Unknown15E8[1];
    Unknown0008[13].Unknown00 = Unknown15E8[1];
    Unknown0008[14].Unknown00 = Unknown15E8[1];
    Unknown0008[15].Unknown00 = Unknown15E8[1];
    Unknown0008[16].Unknown00 = Unknown15E8[1];
    Unknown0008[17].Unknown00 = Unknown15E8[1];
    Unknown0008[18].Unknown00 = Unknown15E8[1];
    Unknown0008[19].Unknown00 = Unknown15E8[1];
    Unknown0008[20].Unknown00 = Unknown15E8[1];
    Unknown0008[21].Unknown00 = Unknown15E8[1];
    Unknown0008[22].Unknown00 = Unknown15E8[1];
    Unknown0008[23].Unknown00 = Unknown15E8[1];
    Unknown0008[24].Unknown00 = Unknown15E8[1];
    Unknown0008[25].Unknown00 = Unknown15E8[1];
    Unknown0008[26].Unknown00 = Unknown15E8[1];
    Unknown0008[27].Unknown00 = Unknown15E8[1];
    Unknown0008[28].Unknown00 = Unknown15E8[1];
    Unknown0008[29].Unknown00 = Unknown15E8[1];
    Unknown0008[30].Unknown00 = Unknown15E8[1];
    Unknown0008[31].Unknown00 = Unknown15E8[0];
    Unknown0008[32].Unknown00 = Unknown15E8[0];
    Unknown0008[33].Unknown00 = Unknown15E8[0];
    Unknown0008[34].Unknown00 = Unknown15E8[0];
    Unknown0008[35].Unknown00 = Unknown15E8[0];
    Unknown0008[36].Unknown00 = Unknown15E8[0];
    Unknown0008[37].Unknown00 = Unknown15E8[0];
    Unknown0008[38].Unknown00 = Unknown15E8[1];
    Unknown0008[39].Unknown00 = Unknown15E8[1];
    Unknown0008[40].Unknown00 = Unknown15E8[1];
    Unknown0008[41].Unknown00 = Unknown15E8[1];
    Unknown0008[42].Unknown00 = Unknown15E8[1];
    Unknown0008[43].Unknown00 = Unknown15E8[1];
    Unknown0008[44].Unknown00 = Unknown15E8[1];
    Unknown0008[45].Unknown00 = Unknown15E8[1];
    Unknown0008[46].Unknown00 = Unknown15E8[0];
    Unknown0008[47].Unknown00 = Unknown15E8[1];
    Unknown0008[48].Unknown00 = Unknown15E8[1];
    Unknown0008[49].Unknown00 = Unknown15E8[1];
    Unknown0008[50].Unknown00 = Unknown15E8[1];
    Unknown0008[51].Unknown00 = Unknown15E8[1];
    Unknown0008[52].Unknown00 = Unknown15E8[1];
    Unknown0008[53].Unknown00 = Unknown15E8[1];
    Unknown0008[54].Unknown00 = Unknown15E8[1];
    Unknown0008[55].Unknown00 = Unknown15E8[1];
    Unknown0008[56].Unknown00 = Unknown15E8[0];
    Unknown0008[57].Unknown00 = Unknown15E8[0];
    Unknown0008[58].Unknown00 = Unknown15E8[0];
    Unknown0008[59].Unknown00 = Unknown15E8[0];
    Unknown0008[60].Unknown00 = Unknown15E8[0];
    Unknown0008[61].Unknown00 = Unknown15E8[0];
    Unknown0008[62].Unknown00 = Unknown15E8[1];
    Unknown0008[63].Unknown00 = Unknown15E8[1];
    Unknown0008[64].Unknown00 = Unknown15E8[1];
    Unknown0008[65].Unknown00 = Unknown15E8[1];
    Unknown0008[66].Unknown00 = Unknown15E8[1];
    Unknown0008[67].Unknown00 = Unknown15E8[1];
    Unknown0008[68].Unknown00 = Unknown15E8[1];
    Unknown0008[69].Unknown00 = Unknown15E8[0];
    Unknown0008[70].Unknown00 = Unknown15E8[0];
    Unknown0008[71].Unknown00 = Unknown15E8[0];
    Unknown0008[72].Unknown00 = Unknown15E8[0];
    Unknown0008[73].Unknown00 = Unknown15E8[0];
    Unknown0008[74].Unknown00 = Unknown15E8[0];
    Unknown0008[75].Unknown00 = Unknown15E8[0];
    Unknown0008[76].Unknown00 = Unknown15E8[0];
    Unknown0008[77].Unknown00 = Unknown15E8[0];
    Unknown0008[78].Unknown00 = Unknown15E8[0];
    Unknown0008[79].Unknown00 = Unknown15E8[0];
    Unknown0008[80].Unknown00 = Unknown15E8[0];
    Unknown0008[81].Unknown00 = Unknown15E8[0];
    Unknown0008[82].Unknown00 = Unknown15E8[1];
    Unknown0008[83].Unknown00 = Unknown15E8[1];
    Unknown0008[84].Unknown00 = Unknown15E8[1];
    Unknown0008[85].Unknown00 = Unknown15E8[1];
    Unknown0008[86].Unknown00 = Unknown15E8[0];
    Unknown0008[87].Unknown00 = Unknown15E8[0];
    Unknown0008[88].Unknown00 = Unknown15E8[2];
    Unknown0008[89].Unknown00 = Unknown15E8[2];
    Unknown0008[90].Unknown00 = Unknown15E8[2];
    Unknown0008[91].Unknown00 = Unknown15E8[2];
    Unknown0008[92].Unknown00 = Unknown15E8[2];
    Unknown0008[93].Unknown00 = Unknown15E8[2];
    Unknown0008[94].Unknown00 = Unknown15E8[2];
    Unknown0008[95].Unknown00 = Unknown15E8[2];
    Unknown0008[96].Unknown00 = Unknown15E8[2];
    Unknown0008[97].Unknown00 = Unknown15E8[2];
    Unknown0008[98].Unknown00 = Unknown15E8[2];
    Unknown0008[99].Unknown00 = Unknown15E8[2];
    Unknown0008[100].Unknown00 = Unknown15E8[2];
    Unknown0008[101].Unknown00 = Unknown15E8[2];
    Unknown0008[102].Unknown00 = Unknown15E8[2];
    Unknown0008[103].Unknown00 = Unknown15E8[2];
    Unknown0008[104].Unknown00 = Unknown15E8[2];
    Unknown0008[105].Unknown00 = Unknown15E8[2];
    Unknown0008[106].Unknown00 = Unknown15E8[2];
    Unknown0008[107].Unknown00 = Unknown15E8[2];
    Unknown0008[108].Unknown00 = Unknown15E8[2];
    Unknown0008[109].Unknown00 = Unknown15E8[2];
    Unknown0008[110].Unknown00 = Unknown15E8[2];
    Unknown0008[111].Unknown00 = Unknown15E8[2];
    Unknown0008[112].Unknown00 = Unknown15E8[2];
    Unknown0008[113].Unknown00 = Unknown15E8[2];
    Unknown0008[114].Unknown00 = Unknown15E8[2];
    Unknown0008[115].Unknown00 = Unknown15E8[2];
    Unknown0008[116].Unknown00 = Unknown15E8[2];
    Unknown0008[117].Unknown00 = Unknown15E8[2];
    Unknown0008[118].Unknown00 = Unknown15E8[2];
    Unknown0008[119].Unknown00 = Unknown15E8[2];
    Unknown0008[120].Unknown00 = Unknown15E8[2];
    Unknown0008[121].Unknown00 = Unknown15E8[2];
    Unknown0008[122].Unknown00 = Unknown15E8[2];
    Unknown0008[123].Unknown00 = Unknown15E8[2];
    Unknown0008[124].Unknown00 = Unknown15E8[2];
    Unknown0008[125].Unknown00 = Unknown15E8[2];
    Unknown0008[126].Unknown00 = Unknown15E8[2];
    Unknown0008[127].Unknown00 = Unknown15E8[2];
    Unknown0008[128].Unknown00 = Unknown15E8[2];
    Unknown0008[129].Unknown00 = Unknown15E8[2];
    Unknown0008[130].Unknown00 = Unknown15E8[2];
    Unknown0008[131].Unknown00 = Unknown15E8[2];
    Unknown0008[132].Unknown00 = Unknown15E8[2];
    Unknown0008[133].Unknown00 = Unknown15E8[2];
    Unknown0008[134].Unknown00 = Unknown15E8[2];
    Unknown0008[135].Unknown00 = Unknown15E8[2];
    Unknown0008[136].Unknown00 = Unknown15E8[2];
    Unknown0008[137].Unknown00 = Unknown15E8[2];
    Unknown0008[138].Unknown00 = Unknown15E8[2];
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

    Unknown0008[0].Unknown00 = Unknown15E8[0];
    Unknown0008[1].Unknown00 = Unknown15E8[0];
    Unknown0008[2].Unknown00 = Unknown15E8[0];
    Unknown0008[3].Unknown00 = Unknown15E8[0];
    Unknown0008[4].Unknown00 = Unknown15E8[0];
    Unknown0008[5].Unknown00 = Unknown15E8[0];
    Unknown0008[6].Unknown00 = Unknown15E8[1];
    Unknown0008[7].Unknown00 = Unknown15E8[1];
    Unknown0008[8].Unknown00 = Unknown15E8[1];
    Unknown0008[9].Unknown00 = Unknown15E8[1];
    Unknown0008[10].Unknown00 = Unknown15E8[1];
    Unknown0008[11].Unknown00 = Unknown15E8[1];
    Unknown0008[12].Unknown00 = Unknown15E8[1];
    Unknown0008[13].Unknown00 = Unknown15E8[1];
    Unknown0008[14].Unknown00 = Unknown15E8[1];
    Unknown0008[15].Unknown00 = Unknown15E8[1];
    Unknown0008[16].Unknown00 = Unknown15E8[1];
    Unknown0008[17].Unknown00 = Unknown15E8[0];
    Unknown0008[18].Unknown00 = Unknown15E8[0];
    Unknown0008[19].Unknown00 = Unknown15E8[0];
    Unknown0008[20].Unknown00 = Unknown15E8[2];
    Unknown0008[21].Unknown00 = Unknown15E8[0];
    Unknown0008[22].Unknown00 = Unknown15E8[0];
    Unknown0008[23].Unknown00 = Unknown15E8[0];
    Unknown0008[24].Unknown00 = Unknown15E8[0];
    Unknown0008[25].Unknown00 = Unknown15E8[0];
    Unknown0008[26].Unknown00 = Unknown15E8[0];
    Unknown0008[27].Unknown00 = Unknown15E8[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9550__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9550(void* shapes)
{
    for (int i = 0; i < 30; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, D_00340A20[i].Name);
        if (shape) {
            D_00337C58->Unknown724->SetNewTextureData(Unknown1610[D_00340A20[i].Index].Unknown00, shape);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9608__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9608(void* shapes)
{
    SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(shapes, 0));
    if (shape) {
        D_00337C58->Unknown724->SetNewTextureData(Unknown0008[134].Unknown00, shape);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A530);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A538);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A540);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A548);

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
            D_00337C58->Unknown724->SetNewTextureData(Unknown0008[index].Unknown00, shape);
            Unknown0008[pictures[i].Index].Unknown00 = Unknown0008[index].Unknown00;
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
            D_00337C58->Unknown724->SetNewTextureData(Unknown0008[index].Unknown00, shape);
            Unknown0008[pictures[i].Index].Unknown00 = Unknown0008[index].Unknown00;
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
tOverlayRecord* cUnknown1F8C98::func_001F9E78(int index)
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

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9EE8__14cUnknown1F8C98iRC14tOverlayRecord);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F9EE8(int index, const tOverlayRecord& picture)
{
    Unknown0008[index] = picture;
}
#endif

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A570);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A578);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A580);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A588);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A590);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A598);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5A0);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5A8);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5B0);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5B8);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5C0);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5C8);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5D0);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5D8);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5E0);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5E8);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5F0);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A5F8);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A600);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A608);

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9F38__14cUnknown1F8C98);
#ifdef SKIP_ASM
// 98.2%, see doc/problematic_functions.md
void cUnknown1F8C98::func_001F9F38()
{
    char* data = new ("dummy", 0x10) char[0x4000];
    for (int i = 0; i < 10; i++) {
        Unknown1610[i].Unknown00 =
            D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    }
    Unknown0008[134].Unknown00 =
        D_00337C58->Unknown724->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", _GLOBAL_$I$func_001F8C98__14cUnknown1F8C98Pv);

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001FA0C8);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
#include "_Unknown/tu_001F8C98_data.inc"

// The unit's .data, at the end of the file (doc/data_sections.md).
extern const char D_0039A3D8[];
extern const char D_0039A3E0[];
extern const char D_0039A3E8[];
extern const char D_0039A3F0[];
extern const char D_0039A3F8[];
extern const char D_0039A400[];
extern const char D_0039A408[];
extern const char D_0039A410[];
extern const char D_0039A418[];
extern const char D_0039A420[];
extern const char D_0039A428[];
extern const char D_0039A430[];
extern const char D_0039A438[];
extern const char D_0039A440[];
extern const char D_0039A448[];
extern const char D_0039A450[];
extern const char D_0039A458[];
extern const char D_0039A460[];
extern const char D_0039A468[];
extern const char D_0039A470[];
extern const char D_0039A478[];
extern const char D_0039A480[];
extern const char D_0039A488[];
extern const char D_0039A490[];
extern const char D_0039A498[];
extern const char D_0039A4A0[];
extern const char D_0039A4A8[];
extern const char D_0039A4B0[];
extern const char D_0039A4B8[];
extern const char D_0039A4C0[];

tUnknown340A20 D_00340A20[30] = {
    { 0, D_0039A3D8 },
    { 1, D_0039A3E0 },
    { 2, D_0039A3E8 },
    { 3, D_0039A3F0 },
    { 4, D_0039A3F8 },
    { 0, D_0039A400 },
    { 1, D_0039A408 },
    { 2, D_0039A410 },
    { 3, D_0039A418 },
    { 4, D_0039A420 },
    { 0, D_0039A428 },
    { 1, D_0039A430 },
    { 2, D_0039A438 },
    { 3, D_0039A440 },
    { 4, D_0039A448 },
    { 0, D_0039A450 },
    { 1, D_0039A458 },
    { 2, D_0039A460 },
    { 3, D_0039A468 },
    { 4, D_0039A470 },
    { 0, D_0039A478 },
    { 1, D_0039A480 },
    { 2, D_0039A488 },
    { 3, D_0039A490 },
    { 4, D_0039A498 },
    { 0, D_0039A4A0 },
    { 1, D_0039A4A8 },
    { 2, D_0039A4B0 },
    { 3, D_0039A4B8 },
    { 4, D_0039A4C0 },
};
