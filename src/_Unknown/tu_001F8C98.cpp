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
        TextureIds[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "gene", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "trik");
    if (shape) {
        TextureIds[1] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "trik", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "cons");
    if (shape) {
        TextureIds[2] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "cons", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "fe_1");
    if (shape) {
        TextureIds[3] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "fe_1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "fe_2");
    if (shape) {
        TextureIds[4] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "fe_2", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "ps2c");
    if (shape) {
        TextureIds[5] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "ps2c", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "dvd1");
    if (shape) {
        TextureIds[6] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "dvd1", GM_TEXTYPE_DYNAMIC);
    }

    Pictures[0].TextureId = TextureIds[0];
    Pictures[1].TextureId = TextureIds[1];
    Pictures[2].TextureId = TextureIds[2];
    Pictures[3].TextureId = TextureIds[3];
    Pictures[4].TextureId = TextureIds[3];
    Pictures[5].TextureId = TextureIds[3];
    Pictures[6].TextureId = TextureIds[3];
    Pictures[7].TextureId = TextureIds[3];
    Pictures[8].TextureId = TextureIds[3];
    Pictures[9].TextureId = TextureIds[3];
    Pictures[10].TextureId = TextureIds[3];
    Pictures[11].TextureId = TextureIds[3];
    Pictures[12].TextureId = TextureIds[3];
    Pictures[13].TextureId = TextureIds[3];
    Pictures[14].TextureId = TextureIds[3];
    Pictures[15].TextureId = TextureIds[3];
    Pictures[16].TextureId = TextureIds[3];
    Pictures[17].TextureId = TextureIds[3];
    Pictures[18].TextureId = TextureIds[3];
    Pictures[19].TextureId = TextureIds[3];
    Pictures[20].TextureId = TextureIds[3];
    Pictures[21].TextureId = TextureIds[3];
    Pictures[22].TextureId = TextureIds[3];
    Pictures[23].TextureId = TextureIds[3];
    Pictures[24].TextureId = TextureIds[3];
    Pictures[25].TextureId = TextureIds[3];
    Pictures[26].TextureId = TextureIds[3];
    Pictures[27].TextureId = TextureIds[3];
    Pictures[28].TextureId = TextureIds[3];
    Pictures[29].TextureId = TextureIds[3];
    Pictures[30].TextureId = TextureIds[3];
    Pictures[31].TextureId = TextureIds[3];
    Pictures[32].TextureId = TextureIds[3];
    Pictures[33].TextureId = TextureIds[3];
    Pictures[34].TextureId = TextureIds[3];
    Pictures[35].TextureId = TextureIds[3];
    Pictures[36].TextureId = TextureIds[3];
    Pictures[37].TextureId = TextureIds[3];
    Pictures[38].TextureId = TextureIds[4];
    Pictures[39].TextureId = TextureIds[4];
    Pictures[40].TextureId = TextureIds[3];
    Pictures[41].TextureId = TextureIds[3];
    Pictures[42].TextureId = TextureIds[3];
    Pictures[43].TextureId = TextureIds[4];
    Pictures[44].TextureId = TextureIds[3];
    Pictures[45].TextureId = TextureIds[4];
    Pictures[46].TextureId = TextureIds[4];
    Pictures[47].TextureId = TextureIds[6];
    Pictures[48].TextureId = TextureIds[4];
    Pictures[49].TextureId = TextureIds[4];
    Pictures[50].TextureId = TextureIds[4];
    Pictures[51].TextureId = TextureIds[4];
    Pictures[52].TextureId = TextureIds[4];
    Pictures[53].TextureId = TextureIds[4];
    Pictures[54].TextureId = TextureIds[4];
    Pictures[55].TextureId = TextureIds[4];
    Pictures[56].TextureId = TextureIds[4];
    Pictures[57].TextureId = TextureIds[4];
    Pictures[58].TextureId = TextureIds[4];
    Pictures[59].TextureId = TextureIds[4];
    Pictures[60].TextureId = TextureIds[4];
    Pictures[61].TextureId = TextureIds[5];
    Pictures[62].TextureId = TextureIds[3];
    Pictures[63].TextureId = TextureIds[3];
    Pictures[64].TextureId = TextureIds[3];
    Pictures[65].TextureId = TextureIds[3];
    Pictures[66].TextureId = TextureIds[3];
    Pictures[67].TextureId = TextureIds[3];
    Pictures[68].TextureId = TextureIds[3];
    Pictures[69].TextureId = TextureIds[3];
    Pictures[70].TextureId = TextureIds[3];
    Pictures[71].TextureId = TextureIds[3];
    Pictures[72].TextureId = TextureIds[3];
    Pictures[73].TextureId = TextureIds[3];
    Pictures[74].TextureId = TextureIds[3];
    Pictures[75].TextureId = TextureIds[3];
    Pictures[76].TextureId = TextureIds[3];
    Pictures[77].TextureId = TextureIds[3];
    Pictures[78].TextureId = TextureIds[3];
    Pictures[79].TextureId = TextureIds[5];
    Pictures[80].TextureId = TextureIds[5];
    Pictures[81].TextureId = TextureIds[5];
    Pictures[82].TextureId = TextureIds[5];
    Pictures[83].TextureId = TextureIds[3];
    Pictures[84].TextureId = TextureIds[3];
    Pictures[85].TextureId = TextureIds[3];
    Pictures[86].TextureId = TextureIds[3];
    Pictures[87].TextureId = TextureIds[3];
    Pictures[88].TextureId = TextureIds[3];
    Pictures[89].TextureId = TextureIds[3];
    Pictures[90].TextureId = TextureIds[3];
    Pictures[91].TextureId = TextureIds[3];
    Pictures[92].TextureId = TextureIds[3];
    Pictures[93].TextureId = TextureIds[3];
    Pictures[94].TextureId = TextureIds[3];
    Pictures[95].TextureId = TextureIds[3];
    Pictures[96].TextureId = TextureIds[3];
    Pictures[97].TextureId = TextureIds[3];
    Pictures[98].TextureId = TextureIds[3];
    Pictures[99].TextureId = TextureIds[3];
    Pictures[100].TextureId = TextureIds[3];
    Pictures[101].TextureId = TextureIds[3];
    Pictures[102].TextureId = TextureIds[3];
    Pictures[103].TextureId = TextureIds[3];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setOverlayPictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setOverlayPictures(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "map1");
    if (shape) {
        TextureIds[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "map1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "map4");
    if (shape) {
        TextureIds[1] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "map4", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "hud1");
    if (shape) {
        TextureIds[2] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "hud1", GM_TEXTYPE_DYNAMIC);
    }

    Pictures[0].TextureId = TextureIds[0];
    Pictures[1].TextureId = TextureIds[1];
    Pictures[2].TextureId = TextureIds[1];
    Pictures[3].TextureId = TextureIds[1];
    Pictures[4].TextureId = TextureIds[1];
    Pictures[5].TextureId = TextureIds[1];
    Pictures[6].TextureId = TextureIds[1];
    Pictures[7].TextureId = TextureIds[1];
    Pictures[8].TextureId = TextureIds[1];
    Pictures[9].TextureId = TextureIds[1];
    Pictures[10].TextureId = TextureIds[1];
    Pictures[11].TextureId = TextureIds[1];
    Pictures[12].TextureId = TextureIds[1];
    Pictures[13].TextureId = TextureIds[1];
    Pictures[14].TextureId = TextureIds[1];
    Pictures[15].TextureId = TextureIds[1];
    Pictures[16].TextureId = TextureIds[1];
    Pictures[17].TextureId = TextureIds[1];
    Pictures[18].TextureId = TextureIds[1];
    Pictures[19].TextureId = TextureIds[1];
    Pictures[20].TextureId = TextureIds[1];
    Pictures[21].TextureId = TextureIds[1];
    Pictures[22].TextureId = TextureIds[1];
    Pictures[23].TextureId = TextureIds[1];
    Pictures[24].TextureId = TextureIds[1];
    Pictures[25].TextureId = TextureIds[1];
    Pictures[26].TextureId = TextureIds[1];
    Pictures[27].TextureId = TextureIds[1];
    Pictures[28].TextureId = TextureIds[1];
    Pictures[29].TextureId = TextureIds[1];
    Pictures[30].TextureId = TextureIds[1];
    Pictures[31].TextureId = TextureIds[0];
    Pictures[32].TextureId = TextureIds[0];
    Pictures[33].TextureId = TextureIds[0];
    Pictures[34].TextureId = TextureIds[0];
    Pictures[35].TextureId = TextureIds[0];
    Pictures[36].TextureId = TextureIds[0];
    Pictures[37].TextureId = TextureIds[0];
    Pictures[38].TextureId = TextureIds[1];
    Pictures[39].TextureId = TextureIds[1];
    Pictures[40].TextureId = TextureIds[1];
    Pictures[41].TextureId = TextureIds[1];
    Pictures[42].TextureId = TextureIds[1];
    Pictures[43].TextureId = TextureIds[1];
    Pictures[44].TextureId = TextureIds[1];
    Pictures[45].TextureId = TextureIds[1];
    Pictures[46].TextureId = TextureIds[0];
    Pictures[47].TextureId = TextureIds[1];
    Pictures[48].TextureId = TextureIds[1];
    Pictures[49].TextureId = TextureIds[1];
    Pictures[50].TextureId = TextureIds[1];
    Pictures[51].TextureId = TextureIds[1];
    Pictures[52].TextureId = TextureIds[1];
    Pictures[53].TextureId = TextureIds[1];
    Pictures[54].TextureId = TextureIds[1];
    Pictures[55].TextureId = TextureIds[1];
    Pictures[56].TextureId = TextureIds[0];
    Pictures[57].TextureId = TextureIds[0];
    Pictures[58].TextureId = TextureIds[0];
    Pictures[59].TextureId = TextureIds[0];
    Pictures[60].TextureId = TextureIds[0];
    Pictures[61].TextureId = TextureIds[0];
    Pictures[62].TextureId = TextureIds[1];
    Pictures[63].TextureId = TextureIds[1];
    Pictures[64].TextureId = TextureIds[1];
    Pictures[65].TextureId = TextureIds[1];
    Pictures[66].TextureId = TextureIds[1];
    Pictures[67].TextureId = TextureIds[1];
    Pictures[68].TextureId = TextureIds[1];
    Pictures[69].TextureId = TextureIds[0];
    Pictures[70].TextureId = TextureIds[0];
    Pictures[71].TextureId = TextureIds[0];
    Pictures[72].TextureId = TextureIds[0];
    Pictures[73].TextureId = TextureIds[0];
    Pictures[74].TextureId = TextureIds[0];
    Pictures[75].TextureId = TextureIds[0];
    Pictures[76].TextureId = TextureIds[0];
    Pictures[77].TextureId = TextureIds[0];
    Pictures[78].TextureId = TextureIds[0];
    Pictures[79].TextureId = TextureIds[0];
    Pictures[80].TextureId = TextureIds[0];
    Pictures[81].TextureId = TextureIds[0];
    Pictures[82].TextureId = TextureIds[1];
    Pictures[83].TextureId = TextureIds[1];
    Pictures[84].TextureId = TextureIds[1];
    Pictures[85].TextureId = TextureIds[1];
    Pictures[86].TextureId = TextureIds[0];
    Pictures[87].TextureId = TextureIds[0];
    Pictures[88].TextureId = TextureIds[2];
    Pictures[89].TextureId = TextureIds[2];
    Pictures[90].TextureId = TextureIds[2];
    Pictures[91].TextureId = TextureIds[2];
    Pictures[92].TextureId = TextureIds[2];
    Pictures[93].TextureId = TextureIds[2];
    Pictures[94].TextureId = TextureIds[2];
    Pictures[95].TextureId = TextureIds[2];
    Pictures[96].TextureId = TextureIds[2];
    Pictures[97].TextureId = TextureIds[2];
    Pictures[98].TextureId = TextureIds[2];
    Pictures[99].TextureId = TextureIds[2];
    Pictures[100].TextureId = TextureIds[2];
    Pictures[101].TextureId = TextureIds[2];
    Pictures[102].TextureId = TextureIds[2];
    Pictures[103].TextureId = TextureIds[2];
    Pictures[104].TextureId = TextureIds[2];
    Pictures[105].TextureId = TextureIds[2];
    Pictures[106].TextureId = TextureIds[2];
    Pictures[107].TextureId = TextureIds[2];
    Pictures[108].TextureId = TextureIds[2];
    Pictures[109].TextureId = TextureIds[2];
    Pictures[110].TextureId = TextureIds[2];
    Pictures[111].TextureId = TextureIds[2];
    Pictures[112].TextureId = TextureIds[2];
    Pictures[113].TextureId = TextureIds[2];
    Pictures[114].TextureId = TextureIds[2];
    Pictures[115].TextureId = TextureIds[2];
    Pictures[116].TextureId = TextureIds[2];
    Pictures[117].TextureId = TextureIds[2];
    Pictures[118].TextureId = TextureIds[2];
    Pictures[119].TextureId = TextureIds[2];
    Pictures[120].TextureId = TextureIds[2];
    Pictures[121].TextureId = TextureIds[2];
    Pictures[122].TextureId = TextureIds[2];
    Pictures[123].TextureId = TextureIds[2];
    Pictures[124].TextureId = TextureIds[2];
    Pictures[125].TextureId = TextureIds[2];
    Pictures[126].TextureId = TextureIds[2];
    Pictures[127].TextureId = TextureIds[2];
    Pictures[128].TextureId = TextureIds[2];
    Pictures[129].TextureId = TextureIds[2];
    Pictures[130].TextureId = TextureIds[2];
    Pictures[131].TextureId = TextureIds[2];
    Pictures[132].TextureId = TextureIds[2];
    Pictures[133].TextureId = TextureIds[2];
    Pictures[134].TextureId = TextureIds[2];
    Pictures[135].TextureId = TextureIds[2];
    Pictures[136].TextureId = TextureIds[2];
    Pictures[137].TextureId = TextureIds[2];
    Pictures[138].TextureId = TextureIds[2];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setLoadingPictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setLoadingPictures(void* shapes)
{
    SHAPE* shape;
    shape = SHAPE_locatez(shapes, "loa1");
    if (shape) {
        TextureIds[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "loa1", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "loa2");
    if (shape) {
        TextureIds[1] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "loa2", GM_TEXTYPE_DYNAMIC);
    }
    shape = SHAPE_locatez(shapes, "lcon");
    if (shape) {
        TextureIds[2] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "lcon", GM_TEXTYPE_DYNAMIC);
    }

    Pictures[0].TextureId = TextureIds[0];
    Pictures[1].TextureId = TextureIds[0];
    Pictures[2].TextureId = TextureIds[0];
    Pictures[3].TextureId = TextureIds[0];
    Pictures[4].TextureId = TextureIds[0];
    Pictures[5].TextureId = TextureIds[0];
    Pictures[6].TextureId = TextureIds[1];
    Pictures[7].TextureId = TextureIds[1];
    Pictures[8].TextureId = TextureIds[1];
    Pictures[9].TextureId = TextureIds[1];
    Pictures[10].TextureId = TextureIds[1];
    Pictures[11].TextureId = TextureIds[1];
    Pictures[12].TextureId = TextureIds[1];
    Pictures[13].TextureId = TextureIds[1];
    Pictures[14].TextureId = TextureIds[1];
    Pictures[15].TextureId = TextureIds[1];
    Pictures[16].TextureId = TextureIds[1];
    Pictures[17].TextureId = TextureIds[0];
    Pictures[18].TextureId = TextureIds[0];
    Pictures[19].TextureId = TextureIds[0];
    Pictures[20].TextureId = TextureIds[2];
    Pictures[21].TextureId = TextureIds[0];
    Pictures[22].TextureId = TextureIds[0];
    Pictures[23].TextureId = TextureIds[0];
    Pictures[24].TextureId = TextureIds[0];
    Pictures[25].TextureId = TextureIds[0];
    Pictures[26].TextureId = TextureIds[0];
    Pictures[27].TextureId = TextureIds[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setTrickPagePictures__14cUnknown1F8C98Pv);
#ifdef SKIP_ASM
void cUnknown1F8C98::setTrickPagePictures(void* shapes)
{
    for (int i = 0; i < 30; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, kReloadedPictures[i].Name);
        if (shape) {
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Unknown1610[kReloadedPictures[i].Index].TextureId,
                shape);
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
        cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[134].TextureId, shape);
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
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[index].TextureId, shape);
            Pictures[pictures[i].Index].TextureId = Pictures[index].TextureId;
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
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[index].TextureId, shape);
            Pictures[pictures[i].Index].TextureId = Pictures[index].TextureId;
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
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
        self->LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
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
    if (self->LoadHandle) {
        int status = ASYNCFILE_getstatus(self->LoadHandle);
        if (status != 1) {
            return 0;
        }
        void* shapes;
        ASYNCFILE_release(self->LoadHandle, &shapes, 0);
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
        self->LoadHandle = 0;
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
    return &static_cast<cUnknown1F8C98*>(base)->Pictures[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001F9E78__14cUnknown1F8C98i);
#ifdef SKIP_ASM
tOverlayRecord* cUnknown1F8C98::func_001F9E78(int index)
{
    return &Pictures[124 + index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", copyPicture__14cUnknown1F8C98ii);
#ifdef SKIP_ASM
void cUnknown1F8C98::copyPicture(int to, int from)
{
    Pictures[to] = Pictures[from];
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", setPicture__14cUnknown1F8C98iRC14tOverlayRecord);
#ifdef SKIP_ASM
void cUnknown1F8C98::setPicture(int index, const tOverlayRecord& picture)
{
    Pictures[index] = picture;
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
        Unknown1610[i].TextureId =
            cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    }
    Pictures[134].TextureId =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 0, 4, 1, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F8C98", _GLOBAL_$I$setFrontEndPictures__14cUnknown1F8C98Pv);

INCLUDE_ASM("_Unknown/tu_001F8C98", func_001FA0C8);
