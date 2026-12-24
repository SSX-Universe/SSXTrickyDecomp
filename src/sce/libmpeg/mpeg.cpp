#include "common.h"

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegInit);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegCreate);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegDelete);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegAddBs);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegGetPicture);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegGetPictureRAW8);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegGetPictureRAW8xy);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegSetDecodeMode);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegGetDecodeMode);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegIsEnd);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegIsRefBuffEmpty);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegReset);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegClearRefBuff);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegAddCallback);

INCLUDE_ASM("sce/libmpeg/mpeg", func_002EA398);

INCLUDE_ASM("sce/libmpeg/mpeg", _dispatchMpegCbNodata);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegSetDefaultPtsGap);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegResetDefaultPtsGap);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegSetImageBuff);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegDispWidth);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegDispHeight);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegDispCenterOffX);

INCLUDE_ASM("sce/libmpeg/mpeg", sceMpegDispCenterOffY);

INCLUDE_ASM("sce/libmpeg/mpeg", sceSetBrokenLink);

INCLUDE_ASM("sce/libmpeg/mpeg", sceSetPtm);
