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
// Descriptive name: The picture a negative index gives.
static tOverlayRecord gNoPicture; // the picture a negative index gives

void loadDVDPictures(void* pictures, int file, int async);
#endif

#include "_Unknown/tu_001F8C98_data.inc"

INCLUDE_ASM("_Unknown/tu_001F8C98", setFrontEndPictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setFrontEndPictures(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "gene");
    if (shape) {
        Unknown15E8[0] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "gene", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "trik");
    if (shape) {
        Unknown15E8[1] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "trik", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "cons");
    if (shape) {
        Unknown15E8[2] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "cons", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "fe_1");
    if (shape) {
        Unknown15E8[3] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "fe_1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "fe_2");
    if (shape) {
        Unknown15E8[4] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "fe_2", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "ps2c");
    if (shape) {
        Unknown15E8[5] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "ps2c", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "dvd1");
    if (shape) {
        Unknown15E8[6] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "dvd1", GM_TEXTYPE_DYNAMIC);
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

INCLUDE_ASM("_Unknown/tu_001F8C98", setOverlayPictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setOverlayPictures(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "map1");
    if (shape) {
        Unknown15E8[0] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "map1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "map4");
    if (shape) {
        Unknown15E8[1] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "map4", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "hud1");
    if (shape) {
        Unknown15E8[2] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "hud1", GM_TEXTYPE_DYNAMIC);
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

INCLUDE_ASM("_Unknown/tu_001F8C98", setLoadingPictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setLoadingPictures(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "loa1");
    if (shape) {
        Unknown15E8[0] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "loa1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "loa2");
    if (shape) {
        Unknown15E8[1] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "loa2", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "lcon");
    if (shape) {
        Unknown15E8[2] = cAppMan::TheAppMan->Unknown724->AddTexture(shape, "lcon", GM_TEXTYPE_DYNAMIC);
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

INCLUDE_ASM("_Unknown/tu_001F8C98", setTrickPagePictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setTrickPagePictures(void* shapes)
{
    for (int i = 0; i < 30; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, kReloadedPictures[i].Name);
        if (shape) {
            cAppMan::TheAppMan->Unknown724->SetNewTextureData(Unknown1610[kReloadedPictures[i].Index].Unknown00, shape);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setTrickBookPicture__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setTrickBookPicture(void* shapes)
{
    SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(shapes, 0));
    if (shape) {
        cAppMan::TheAppMan->Unknown724->SetNewTextureData(Unknown0008[134].Unknown00, shape);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A530);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A538);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A540);

INCLUDE_RODATA("_Unknown/tu_001F8C98", D_0039A548);

INCLUDE_ASM("_Unknown/tu_001F8C98", setProfilePictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setProfilePictures(void* shapes)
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
            cAppMan::TheAppMan->Unknown724->SetNewTextureData(Unknown0008[index].Unknown00, shape);
            Unknown0008[pictures[i].Index].Unknown00 = Unknown0008[index].Unknown00;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setDVDPictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setDVDPictures(void* shapes)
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
            cAppMan::TheAppMan->Unknown724->SetNewTextureData(Unknown0008[index].Unknown00, shape);
            Unknown0008[pictures[i].Index].Unknown00 = Unknown0008[index].Unknown00;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadFrontEndPictures__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::loadFrontEndPictures(int file, int async)
{
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, 0x10);
        setFrontEndPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadOverlayPictures__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::loadOverlayPictures(int file, int async)
{
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setOverlayPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadLoadingPictures__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::loadLoadingPictures(int file, int async)
{
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setLoadingPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 2;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadTrickPagePictures__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::loadTrickPagePictures(int file, int async)
{
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setTrickPagePictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 3;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadTrickBookPicture__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::loadTrickBookPicture(int file, int async)
{
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setTrickBookPicture(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 4;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadProfilePictures__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::loadProfilePictures(int file, int async)
{
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setProfilePictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        Unknown0000 = 5;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", loadDVDPictures__FPvii);
#ifdef SKIP_ASM
void loadDVDPictures(void* pictures, int file, int async)
{
    cUnknown1F8C98* self = static_cast<cUnknown1F8C98*>(pictures);
    const tUnknown33F3B8* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        self->setDVDPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        self->Unknown0004 = ASYNCFILE_load(entry->Path, entry->Flags);
        self->Unknown0000 = 6;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", finishPictureLoad__FPv);
#ifdef SKIP_ASM
// 97.5%, see doc/problematic_functions.md
// Finishes a load started with `async`; returns 1 when nothing is left to load.
int finishPictureLoad(void* pictures)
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
            self->setFrontEndPictures(shapes);
        } else if (self->Unknown0000 == 1) {
            self->setOverlayPictures(shapes);
        } else if (self->Unknown0000 == 2) {
            self->setLoadingPictures(shapes);
        } else if (self->Unknown0000 == 3) {
            self->setTrickPagePictures(shapes);
        } else if (self->Unknown0000 == 4) {
            self->setTrickBookPicture(shapes);
        } else if (self->Unknown0000 == 5) {
            self->setProfilePictures(shapes);
        } else if (self->Unknown0000 == 6) {
            self->setDVDPictures(shapes);
        }
        REAL__MEM_free(shapes);
        self->Unknown0004 = 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", getPicture__FPvi);
#ifdef SKIP_ASM
void* getPicture(void* base, int index)
{
    if (index < 0) {
        return &gNoPicture;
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

INCLUDE_ASM("_Unknown/tu_001F8C98", copyPicture__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::copyPicture(int to, int from)
{
    Unknown0008[to] = Unknown0008[from];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setPicture__14cUnknown1F8C98iRC14tOverlayRecord);
#ifdef SKIP_ASM
void cUnknown1F8C98::setPicture(int index, const tOverlayRecord& picture)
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

INCLUDE_ASM("_Unknown/tu_001F8C98", createSpareTextures__14cUnknown1F8C98);
#ifdef SKIP_ASM
// 98.2%, see doc/problematic_functions.md
void cUnknown1F8C98::createSpareTextures()
{
    char* data = new ("dummy", 0x10) char[0x4000];
    for (int i = 0; i < 10; i++) {
        Unknown1610[i].Unknown00 =
            cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    }
    Unknown0008[134].Unknown00 =
        cAppMan::TheAppMan->Unknown724->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", _GLOBAL_$I$setFrontEndPictures__14cUnknown1F8C98Pv);

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001FA0C8);
