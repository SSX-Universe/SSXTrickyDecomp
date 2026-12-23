#include "common.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "ai/aiworld.h"
#include "sound/icepick/worldsound.h"
#include "math/eamath.h"

INCLUDE_ASM("sound/icepick/worldsound", __11cWorldSoundb);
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

INCLUDE_ASM("sound/icepick/worldsound", _$_11cWorldSound);
#ifdef SKIP_ASM
cWorldSound::~cWorldSound()
{
    PurgeWorldAudioFile();
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", InitWorldAudioFile__11cWorldSoundPCc);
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

INCLUDE_ASM("sound/icepick/worldsound", PurgeWorldAudioFile__11cWorldSound);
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

INCLUDE_ASM("sound/icepick/worldsound", ResolveAudioFile__11cWorldSound);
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

INCLUDE_ASM("sound/icepick/worldsound", CreateAudioGrid__11cWorldSound);
#ifdef SKIP_ASM
// Lays the grid over the course's cells, then links every audio instance into the cells it touches: first in a
// temporary block with room for four links per instance, then in one of the size that was used.
int cWorldSound::CreateAudioGrid()
{
    Width = D_00346488.Resolver.Table ? D_00346488.Resolver.Table->Unknown2C : 0;
    Height = D_00346488.Resolver.Table ? D_00346488.Resolver.Table->Unknown30 : 0;
    Cells = new ("AudioTGroups", 0) tAudioGridCell[Width * Height];
    Origin = t2Vector(D_00346488.Resolver.Table->Unknown04, D_00346488.Resolver.Table->Unknown08);
    CellSize = D_00346488.Resolver.Table->Unknown28;
    int i;
    int j;
    // As in retail, a cell's X comes from its row and its Y from its column.
    for (i = 0; i < Width; i++) {
        for (j = 0; j < Height; j++) {
            int cell = j * Width + i;
            Cells[cell].Min = t2Vector(Origin.Vector.X + CellSize * j, Origin.Vector.Y + CellSize * i);
            Cells[cell].Max =
                t2Vector(Origin.Vector.X + CellSize * (j + 1), Origin.Vector.Y + CellSize * (i + 1));
            Cells[cell].Head = 0;
        }
    }
    if (NumInstances) {
        MaxNodes = NumInstances * 4;
        tAudioGridNode* temp = new ("TEMP GRID NODES", 0x10) tAudioGridNode[MaxNodes];
        Nodes = temp;
        NumNodes = 0;
        for (i = 0; i < NumInstances; i++) {
            AddInstanceToGrid(&Instances[i]);
        }
        Nodes = new ("GRID NODES", 0) tAudioGridNode[NumNodes];
        MEM_copy(Nodes, temp, NumNodes * sizeof(tAudioGridNode));
        for (i = 0; i < NumNodes; i++) {
            if (Nodes[i].Next) {
                Nodes[i].Next = Nodes + (Nodes[i].Next - temp);
            }
        }
        for (i = 0; i < Width; i++) {
            for (j = 0; j < Height; j++) {
                int cell = j * Width + i;
                if (Cells[cell].Head) {
                    Cells[cell].Head = Nodes + (Cells[cell].Head - temp);
                }
            }
        }
        delete temp;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcInstAudioBoundingBox__11cWorldSoundP14tInstanceAudioR8t3VectorT2);
#ifdef SKIP_ASM
// The box around all of the instance's audio volumes, in the world.
void cWorldSound::CalcInstAudioBoundingBox(tInstanceAudio* audio, t3Vector& min, t3Vector& max)
{
    min = t3Vector(10000.0f, 10000.0f, 10000.0f);
    max = t3Vector(-10000.0f, -10000.0f, -10000.0f);

    tInstanceAudioData* data = audio->Data;
    char* cursor = data->Volumes;
    for (int i = 0; i < data->NumVolumes; i++) {
        tAudioVolume* volume = reinterpret_cast<tAudioVolume*>(cursor);
        t3Vector volumeMin;
        t3Vector volumeMax;
        CalcAudioVolumeBox(volume, volumeMin, volumeMax);
        if (volumeMin.Vector.X < min.Vector.X) {
            min.Vector.X = volumeMin.Vector.X;
        }
        if (volumeMin.Vector.Y < min.Vector.Y) {
            min.Vector.Y = volumeMin.Vector.Y;
        }
        if (volumeMin.Vector.Z < min.Vector.Z) {
            min.Vector.Z = volumeMin.Vector.Z;
        }
        if (volumeMax.Vector.X > max.Vector.X) {
            max.Vector.X = volumeMax.Vector.X;
        }
        if (volumeMax.Vector.Y > max.Vector.Y) {
            max.Vector.Y = volumeMax.Vector.Y;
        }
        if (volumeMax.Vector.Z > max.Vector.Z) {
            max.Vector.Z = volumeMax.Vector.Z;
        }
        switch (volume->m_eType) {
        case kAUDIO_VOLUME_SPHERE:
            cursor += sizeof(tAudioVolumeSphere);
            break;
        case kAUDIO_VOLUME_ELLIPSE:
            cursor += sizeof(tAudioVolumeEllipse);
            break;
        case kAUDIO_VOLUME_CONE:
            cursor += sizeof(tAudioVolumeCone);
            break;
        case kAUDIO_VOLUME_AMBIENT:
            cursor += sizeof(tAudioVolumeAmbient);
            break;
        }
    }

    tInstanceRecord* instance = audio->Instance;
    min.Vector.X += instance->m_fmTransform.Rows[3].Vector.X;
    min.Vector.Y += instance->m_fmTransform.Rows[3].Vector.Y;
    min.Vector.Z += instance->m_fmTransform.Rows[3].Vector.Z;
    max.Vector.X += instance->m_fmTransform.Rows[3].Vector.X;
    max.Vector.Y += instance->m_fmTransform.Rows[3].Vector.Y;
    max.Vector.Z += instance->m_fmTransform.Rows[3].Vector.Z;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcAudioVolumeBox__11cWorldSoundP12tAudioVolumeR8t3VectorT2);
#ifdef SKIP_ASM
// The box around one audio volume, relative to the instance.
void cWorldSound::CalcAudioVolumeBox(tAudioVolume* volume, t3Vector& min, t3Vector& max)
{
    switch (volume->m_eType) {
    case kAUDIO_VOLUME_SPHERE: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(volume);
        min.Vector.X = sphere->m_f3pos[0] - sphere->m_fRadius;
        min.Vector.Y = sphere->m_f3pos[1] - sphere->m_fRadius;
        min.Vector.Z = sphere->m_f3pos[2] - sphere->m_fRadius;
        max.Vector.X = sphere->m_f3pos[0] + sphere->m_fRadius;
        max.Vector.Y = sphere->m_f3pos[1] + sphere->m_fRadius;
        max.Vector.Z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    case kAUDIO_VOLUME_ELLIPSE: {
        tAudioVolumeEllipse* ellipse = static_cast<tAudioVolumeEllipse*>(volume);
        t3Vector dir;
        t3Vector side;
        t3Vector up;
        t3Vector zAxis;
        dir = t3Vector(ellipse->m_f3dir[0], ellipse->m_f3dir[1], ellipse->m_f3dir[2]);
        zAxis = t3Vector(0.0f, 0.0f, 1.0f);
        side = zAxis % dir;
        side = side * (1.0f / ~side);
        up = dir % side;
        min = t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
        max = t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
        min -= dir * ellipse->m_f3radius[0] + side * ellipse->m_f3radius[1] + up * ellipse->m_f3radius[2];
        max += dir * ellipse->m_f3radius[0] + side * ellipse->m_f3radius[1] + up * ellipse->m_f3radius[2];
        break;
    }
    case kAUDIO_VOLUME_CONE: {
        tAudioVolumeCone* cone = static_cast<tAudioVolumeCone*>(volume);
        min.Vector.X = cone->m_f3pos[0] - cone->m_fRadius;
        min.Vector.Y = cone->m_f3pos[1] - cone->m_fRadius;
        min.Vector.Z = cone->m_f3pos[2] - cone->m_fRadius;
        max.Vector.X = cone->m_f3pos[0] + cone->m_fRadius;
        max.Vector.Y = cone->m_f3pos[1] + cone->m_fRadius;
        max.Vector.Z = cone->m_f3pos[2] + cone->m_fRadius;
        break;
    }
    case kAUDIO_VOLUME_AMBIENT: {
        tAudioVolumeAmbient* ambient = static_cast<tAudioVolumeAmbient*>(volume);
        min.Vector.X = ambient->m_f3pos[0] - ambient->m_fRadius;
        min.Vector.Y = ambient->m_f3pos[1] - ambient->m_fRadius;
        min.Vector.Z = ambient->m_f3pos[2] - ambient->m_fRadius;
        max.Vector.X = ambient->m_f3pos[0] + ambient->m_fRadius;
        max.Vector.Y = ambient->m_f3pos[1] + ambient->m_fRadius;
        max.Vector.Z = ambient->m_f3pos[2] + ambient->m_fRadius;
        break;
    }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", AddInstanceToGrid__11cWorldSoundP14tInstanceAudio);
#ifdef SKIP_ASM
// Links the instance into every cell its bounding box touches, clamped to the grid.
void cWorldSound::AddInstanceToGrid(tInstanceAudio* audio)
{
    if (audio == 0 || audio->Instance == 0 || audio->Data->NumVolumes == 0) {
        return;
    }
    t3Vector min;
    t3Vector max;
    CalcInstAudioBoundingBox(audio, min, max);
    int range[2][2];
    range[0][0] = static_cast<int>((min.Vector.X - Origin.Vector.X + CellSize) / CellSize) - 1;
    range[0][1] = static_cast<int>((min.Vector.Y - Origin.Vector.Y + CellSize) / CellSize) - 1;
    range[1][0] = static_cast<int>((max.Vector.X - Origin.Vector.X + CellSize) / CellSize) - 1;
    range[1][1] = static_cast<int>((max.Vector.Y - Origin.Vector.Y + CellSize) / CellSize) - 1;
    int i;
    for (i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (range[i][j] < 0) {
                range[i][j] = 0;
            }
        }
    }
    int lastX = D_00346488.Resolver.Table->Unknown2C - 1;
    int lastY = D_00346488.Resolver.Table->Unknown30 - 1;
    for (i = 0; i < 2; i++) {
        if (range[i][0] > lastX) {
            range[i][0] = lastX;
        }
    }
    for (i = 0; i < 2; i++) {
        if (range[i][1] > lastY) {
            range[i][1] = lastY;
        }
    }
    for (int x = range[0][0]; x <= range[1][0]; x++) {
        for (int y = range[0][1]; y <= range[1][1]; y++) {
            tAudioGridCell* cell = &Cells[Width * y + x];
            tAudioGridNode* node = &Nodes[NumNodes];
            NumNodes++;
            node->Audio = audio;
            node->Next = cell->Head;
            cell->Head = node;
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", _GLOBAL_$I$__11cWorldSoundb);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/icepick/worldsound", func_0022B2C0__FRC8t3VectorT0);
#ifdef SKIP_ASM
// A copy of t3Vector's dot product (its operator*).
float func_0022B2C0(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", func_0022B2F0__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0022B2F0(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", func_0022B330__FPv);
#ifdef SKIP_ASM
// Another copy of it (operator delete[]).
void func_0022B330(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
