#include "common.h"
#include "render/fogman.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_001C9B60", _$_10cFogObjMan);
#ifdef SKIP_ASM
cFogObjMan::~cFogObjMan()
{
    func_001C9CD0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001C9B60", func_001C9BA8__10cFogObjMan);
#ifdef SKIP_ASM
// 82%, see doc/problematic_functions.md
void cFogObjMan::func_001C9BA8()
{
    for (int i = 0x3F; i >= 0; i--) {
        Volumes[i] = 0;
    }
    NumVolumes = D_00346488.Head->NumFogVolumes;
    int i = 0;
    if (i < NumVolumes) {
        do {
            tFogVolumeData* data = func_00252318(&D_00346488, i);
            cPS2FogVolume* volume = new ("FogVolume", 0) cPS2FogVolume;
            Volumes[i++] = volume;
            data->Volume = volume;
            volume->unknownSlot1(data);
        } while (i < NumVolumes);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C9B60", func_001C9CD0__10cFogObjMan);
#ifdef SKIP_ASM
// 86%, see doc/problematic_functions.md
void cFogObjMan::func_001C9CD0()
{
    for (int i = 0; i < NumVolumes; i++) {
        if (Volumes[i] != 0) {
            delete Volumes[i];
        }
    }
}
#endif

void cFogObjMan::unknownSlot1()
{
}

INCLUDE_ASM("_Unknown/tu_001C9B60", unknownSlot2__10cFogObjMan);

INCLUDE_ASM("_Unknown/tu_001C9B60", __10cFogVolume);
#ifdef SKIP_ASM
cFogVolume::cFogVolume()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001C9B60", _$_10cFogVolume);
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

INCLUDE_ASM("_Unknown/tu_001C9B60", __13cPS2FogVolume);
#ifdef SKIP_ASM
cPS2FogVolume::cPS2FogVolume()
{
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C9B60", _$_13cPS2FogVolume);
#ifdef SKIP_ASM
cPS2FogVolume::~cPS2FogVolume()
{
    delete[] Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C9B60", unknownSlot1__13cPS2FogVolumeP14tFogVolumeData);

void cPS2FogVolume::unknownSlot2()
{
}

INCLUDE_ASM("_Unknown/tu_001C9B60", unknownSlot3__13cPS2FogVolume);
