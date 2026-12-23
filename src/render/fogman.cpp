// Descriptive file name (the real one isn't known).
#include "common.h"
#include "render/fogman.h"
#include "realmem.h"

INCLUDE_ASM("render/fogman", __10cFogObjMani);

INCLUDE_ASM("render/fogman", _$_10cFogObjMan);
#ifdef SKIP_ASM
cFogObjMan::~cFogObjMan()
{
    func_001C9CD0();
}
#endif

INCLUDE_ASM("render/fogman", func_001C9BA8__10cFogObjMan);
#ifdef SKIP_ASM
// 94.5%, see doc/problematic_functions.md
void cFogObjMan::func_001C9BA8()
{
    for (int i = 0x3F; i >= 0; i--) {
        Volumes[i] = 0;
    }
    NumVolumes = D_00346488.Resolver.Header->NumFogVolumes;
    int i = 0;
    if (i < NumVolumes) {
        do {
            tFogVolumeData* data = func_00252318(&D_00346488, i);
            data->Volume = Volumes[i] = new ("FogVolume", 0) cPS2FogVolume;
            data->Volume->unknownSlot1(data);
            i++;
        } while (i < NumVolumes);
    }
}
#endif

INCLUDE_ASM("render/fogman", func_001C9CD0__10cFogObjMan);
#ifdef SKIP_ASM
void cFogObjMan::func_001C9CD0()
{
    for (int i = 0; i < NumVolumes; i++) {
        if (Volumes[i] != 0) {
            delete Volumes[i];
        }
    }
}
#endif

void cFogObjMan::update()
{
}

INCLUDE_ASM("render/fogman", func_0017DF00__10cFogObjMan);

INCLUDE_ASM("render/fogman", __10cFogVolume);
#ifdef SKIP_ASM
cFogVolume::cFogVolume()
{
}
#endif

INCLUDE_ASM("render/fogman", _$_10cFogVolume);
#ifdef SKIP_ASM
cFogVolume::~cFogVolume()
{
}
#endif

void cFogVolume::unknownSlot1(tFogVolumeData* data)
{
}

void cFogVolume::unknownSlot2()
{
}

void cFogVolume::unknownSlot3()
{
}

INCLUDE_ASM("render/fogman", __13cPS2FogVolume);
#ifdef SKIP_ASM
cPS2FogVolume::cPS2FogVolume()
{
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("render/fogman", _$_13cPS2FogVolume);
#ifdef SKIP_ASM
cPS2FogVolume::~cPS2FogVolume()
{
    delete[] Unknown04;
}
#endif

INCLUDE_ASM("render/fogman", unknownSlot1__13cPS2FogVolumeP14tFogVolumeData);

void cPS2FogVolume::unknownSlot2()
{
}

INCLUDE_ASM("render/fogman", unknownSlot3__13cPS2FogVolume);

INCLUDE_ASM("render/fogman", func_001CAD28);

INCLUDE_ASM("render/fogman", func_001CAD38);

INCLUDE_ASM("render/fogman", __tf13cPS2FogVolume);

INCLUDE_ASM("render/fogman", __tf10cFogObjMan);

INCLUDE_ASM("render/fogman", __tf10cFogVolume);

INCLUDE_ASM("render/fogman", func_001CAE48);

INCLUDE_ASM("render/fogman", func_001CAE78);

INCLUDE_ASM("render/fogman", func_001CAEB8);
