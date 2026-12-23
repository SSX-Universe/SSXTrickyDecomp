#include "common.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "ai/aiworld.h"
#include "sound/icepick/worldsound.h"

INCLUDE_ASM("_Unknown/tu_0022A470", __11cWorldSoundb);
#ifdef SKIP_ASM
cWorldSound::cWorldSound(bool)
{
    File = 0;
    Unknown04 = 0;
    NumInstances = 0;
    Instances = 0;
    Width = 0;
    Height = 0;
    Cells = 0;
    Origin = t2Vector(0.0f, 0.0f);
    CellSize = 0.0f;
    Nodes = 0;
    NumNodes = 0;
    MaxNodes = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022A470", _$_11cWorldSound);
#ifdef SKIP_ASM
cWorldSound::~cWorldSound()
{
    PurgeWorldAudioFile();
}
#endif

INCLUDE_ASM("_Unknown/tu_0022A470", InitWorldAudioFile__11cWorldSoundPCc);
#ifdef SKIP_ASM
int cWorldSound::InitWorldAudioFile(const char* name)
{
    if (FILE_exists(name)) {
        Unknown04 = FILE_size(name);
        File = static_cast<char*>(FILE_loadpack(name, 0));
        ResolveAudioFile();
    }
    CreateAudioGrid();
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022A470", PurgeWorldAudioFile__11cWorldSound);
#ifdef SKIP_ASM
void cWorldSound::PurgeWorldAudioFile()
{
    if (File) {
        REAL__MEM_free(File);
        File = 0;
    }
    if (Cells) {
        delete[] Cells;
        Cells = 0;
    }
    if (Nodes) {
        delete[] Nodes;
        Nodes = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022A470", ResolveAudioFile__11cWorldSound);
#ifdef SKIP_ASM
// Turns the file's offsets and instance keys into pointers, and gives each instance its audio.
int cWorldSound::ResolveAudioFile()
{
    char* file = File;
    if (!file || !Unknown04) {
        return 0;
    }
    tWorldAudioFile* header = reinterpret_cast<tWorldAudioFile*>(file);
    if (header->Unknown00 || header->Version != 1.0f) {
        return 0;
    }
    NumInstances = header->NumInstances;
    tInstanceAudio* audio = header->Instances;
    Instances = audio;
    for (int i = 0; i < NumInstances; i++, audio++) {
        audio->Data = reinterpret_cast<tInstanceAudioData*>(file + reinterpret_cast<int>(audio->Data));
        audio->Instance = reinterpret_cast<tInstanceRecord*>(
            D_00346488.Resolver.func_002550C8(reinterpret_cast<unsigned int>(audio->Instance)));
        if (audio->Instance) {
            audio->Instance->Audio = audio;
        }
    }
    return 1;
}
#endif
