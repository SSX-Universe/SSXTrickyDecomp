#include "common.h"
#include "realmem.h"
#include "ai/aiworld.h"
#include "math/eamath.h"
#include "sound/icepick/worldsound.h"
#include "sound/icepick/worldtriggermanager.h"

INCLUDE_ASM("sound/icepick/worldtrigger", CalcInstAudioBoundingBox__11cWorldSoundP14tInstanceAudioR8t3VectorT2);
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

INCLUDE_ASM("sound/icepick/worldtrigger", CalcAudioVolumeBox__11cWorldSoundP12tAudioVolumeR8t3VectorT2);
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

INCLUDE_ASM("sound/icepick/worldtrigger", AddInstanceToGrid__11cWorldSoundP14tInstanceAudio);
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

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022B240__Fv);
#ifdef SKIP_ASM
// The static initialiser of three t3Vector globals (the same three as banksys's func_0020CDB0), listed in the
// constructor table.
extern t3Vector D_003D2B48;
extern t3Vector D_003D2B58;
extern t3Vector D_003D2B68;

void func_0022B240()
{
    D_003D2B68.Vector.X = 1.0f;
    D_003D2B68.Vector.Y = 0.0758f;
    D_003D2B68.Vector.Z = 0.002f;
    D_003D2B58.Vector.X = 1.0f;
    D_003D2B58.Vector.Y = 0.4746f;
    D_003D2B58.Vector.Z = 0.0f;
    D_003D2B48.Vector.X = 1.0f;
    D_003D2B48.Vector.Y = 0.9645f;
    D_003D2B48.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022B2C0__FRC8t3VectorT0);
#ifdef SKIP_ASM
// A copy of t3Vector's dot product (its operator*).
float func_0022B2C0(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022B2F0__FPv);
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

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022B330__FPv);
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

INCLUDE_ASM("sound/icepick/worldtrigger", TriggerWorldAudio__11cWorldSoundRC8t4Vectori);
#ifdef SKIP_ASM
// Triggers every audio volume near the view's position: those of the instances in its grid cell.
void cWorldSound::TriggerWorldAudio(const t4Vector& position, int view)
{
    int x = static_cast<int>((position.Vector.X - Origin.Vector.X + CellSize) / CellSize) - 1;
    int y = static_cast<int>((position.Vector.Y - Origin.Vector.Y + CellSize) / CellSize) - 1;
    int index = Width * y + x;
    if (index < 0 || index >= Width * Height) {
        return;
    }
    for (tAudioGridNode* node = Cells[index].Head; node != 0; node = node->Next) {
        tInstanceAudio* audio = node->Audio;
        t3Vector instancePos;
        tAudioVolume* volumes[4];
        t3Vector pos;
        t3Vector delta;
        instancePos = t3Vector(audio->Instance->m_fmTransform.Rows[3].Vector.X,
                               audio->Instance->m_fmTransform.Rows[3].Vector.Y,
                               audio->Instance->m_fmTransform.Rows[3].Vector.Z);

        tInstanceAudioData* data = audio->Data;
        int numVolumes = data->NumVolumes;
        char* cursor = data->Volumes;
        for (int j = 0; j < numVolumes; j++) {
            tAudioVolume* volume = reinterpret_cast<tAudioVolume*>(cursor);
            volumes[j] = volume;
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

        for (int i = 0; i < numVolumes; i++) {
            float distance;
            switch (volumes[i]->m_eType) {
            case kAUDIO_VOLUME_SPHERE: {
                tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(volumes[i]);
                pos = instancePos + t3Vector(sphere->m_f3pos[0], sphere->m_f3pos[1], sphere->m_f3pos[2]);
                delta = t3Vector(position.Vector.X - pos.Vector.X, position.Vector.Y - pos.Vector.Y,
                                 position.Vector.Z - pos.Vector.Z);
                distance = EA::Math::fAbs(~delta);
                if (distance < sphere->m_fRadius) {
                    gWorldTriggerManager->HandleTrigger(
                        reinterpret_cast<int>(audio->Instance), i, view, sphere->m_eTrigger,
                        CalculateVolume(sphere->m_fDecayRate, distance / sphere->m_fRadius), true, pos);
                }
                break;
            }
            case kAUDIO_VOLUME_ELLIPSE: {
                tAudioVolumeEllipse* ellipse = static_cast<tAudioVolumeEllipse*>(volumes[i]);
                pos = instancePos + t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
                delta = t3Vector(position.Vector.X - pos.Vector.X, position.Vector.Y - pos.Vector.Y,
                                 position.Vector.Z - pos.Vector.Z);
                t3Vector dir;
                t3Vector side;
                t3Vector up;
                t3Vector zAxis;
                dir = t3Vector(ellipse->m_f3dir[0], ellipse->m_f3dir[1], ellipse->m_f3dir[2]);
                zAxis = t3Vector(0.0f, 0.0f, 1.0f);
                side = zAxis % dir;
                side = side * (1.0f / ~side);
                up = dir % side;
                float along =
                    dir.Vector.X * delta.Vector.X + dir.Vector.Y * delta.Vector.Y +
                    dir.Vector.Z * delta.Vector.Z;
                float across =
                    side.Vector.X * delta.Vector.X + side.Vector.Y * delta.Vector.Y +
                    side.Vector.Z * delta.Vector.Z;
                float above =
                    up.Vector.X * delta.Vector.X + up.Vector.Y * delta.Vector.Y +
                    up.Vector.Z * delta.Vector.Z;
                float alongTerm =
                    ellipse->m_f3radius[0] != 0.0f
                        ? (along * along) / (ellipse->m_f3radius[0] * ellipse->m_f3radius[0])
                        : 0.0f;
                float acrossTerm =
                    ellipse->m_f3radius[1] != 0.0f
                        ? (across * across) / (ellipse->m_f3radius[1] * ellipse->m_f3radius[1])
                        : 0.0f;
                float aboveTerm =
                    ellipse->m_f3radius[2] != 0.0f
                        ? (above * above) / (ellipse->m_f3radius[2] * ellipse->m_f3radius[2])
                        : 0.0f;
                distance = alongTerm + acrossTerm + aboveTerm;
                if (distance < 1.0f) {
                    gWorldTriggerManager->HandleTrigger(
                        reinterpret_cast<int>(audio->Instance), i, view, ellipse->m_eTrigger,
                        CalculateVolume(ellipse->m_fDecayRate, distance), true, pos);
                }
                break;
            }
            case kAUDIO_VOLUME_CONE: {
                tAudioVolumeCone* cone = static_cast<tAudioVolumeCone*>(volumes[i]);
                pos = instancePos + t3Vector(cone->m_f3pos[0], cone->m_f3pos[1], cone->m_f3pos[2]);
                t3Vector dir = t3Vector(position.Vector.X - pos.Vector.X, position.Vector.Y - pos.Vector.Y,
                                               position.Vector.Z - pos.Vector.Z);
                distance = __builtin_fabsf(~dir);
                if (distance < cone->m_fRadius) {
                    dir *= 1.0f / distance;
                    t3Vector axis(cone->m_f3dir[0], cone->m_f3dir[1], cone->m_f3dir[2]);
                    float cosAngle =
                        dir.Vector.X * axis.Vector.X + dir.Vector.Y * axis.Vector.Y +
                        dir.Vector.Z * axis.Vector.Z;
                    if (cosAngle > cone->m_fcoscone) {
                        float volume = CalculateVolume(cone->m_fDecayRate, distance / cone->m_fRadius);
                        float coneAngle = EA::Math::fACos(cone->m_fcoscone);
                        float angle = EA::Math::fACos(cosAngle);
                        volume *= CalculateVolume(cone->m_fDropOff, angle / coneAngle);
                        gWorldTriggerManager->HandleTrigger(reinterpret_cast<int>(audio->Instance), i, view,
                                                        cone->m_eTrigger, volume, true, pos);
                    }
                }
                break;
            }
            case kAUDIO_VOLUME_AMBIENT: {
                tAudioVolumeAmbient* ambient = static_cast<tAudioVolumeAmbient*>(volumes[i]);
                pos = instancePos + t3Vector(ambient->m_f3pos[0], ambient->m_f3pos[1], ambient->m_f3pos[2]);
                t3Vector toView = t3Vector(position.Vector.X - pos.Vector.X, position.Vector.Y - pos.Vector.Y,
                                               position.Vector.Z - pos.Vector.Z);
                distance = __builtin_fabsf(~toView);
                if (distance < ambient->m_fRadius) {
                    gWorldTriggerManager->HandleTrigger(reinterpret_cast<int>(audio->Instance), i, view,
                                                        ambient->m_eTrigger, 1.0f, false, pos);
                }
                break;
            }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022BAF8__FPviRiT2T2T2);
#ifdef SKIP_ASM
// Gives the triggers of an instance's (up to four) audio volumes, 0 for those it doesn't have (SSX 3's
// cWorldSound::GetAudioVolumeTriggers; worldtriggermanager.cpp passes the instance as an int).
void func_0022BAF8(void* worldSound, int instance, int& trigger0, int& trigger1, int& trigger2, int& trigger3)
{
    tInstanceAudioData* data = reinterpret_cast<tInstanceRecord*>(instance)->Audio->Data;
    int numVolumes = data->NumVolumes;
    char* cursor = data->Volumes;
    tAudioVolume* volumes[4];

    for (int i = 0; i < numVolumes; i++) {
        volumes[i] = reinterpret_cast<tAudioVolume*>(cursor);
        switch (volumes[i]->m_eType) {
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

    trigger0 = 0;
    trigger1 = 0;
    trigger2 = 0;
    trigger3 = 0;

    for (int j = 0; j < numVolumes; j++) {
        int trigger;
        // Retail tests the first volume's type here; every case reads the same word.
        switch (volumes[0]->m_eType) {
        case kAUDIO_VOLUME_SPHERE:
            trigger = volumes[j]->m_eTrigger;
            break;
        case kAUDIO_VOLUME_ELLIPSE:
            trigger = volumes[j]->m_eTrigger;
            break;
        case kAUDIO_VOLUME_CONE:
            trigger = volumes[j]->m_eTrigger;
            break;
        case kAUDIO_VOLUME_AMBIENT:
            trigger = volumes[j]->m_eTrigger;
            break;
        }
        switch (j) {
        case 0:
            trigger0 = trigger;
            break;
        case 1:
            trigger1 = trigger;
            break;
        case 2:
            trigger2 = trigger;
            break;
        case 3:
            trigger3 = trigger;
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtrigger", CalculateVolume__11cWorldSoundff);
#ifdef SKIP_ASM
// The volume at a distance (0 at the centre to 1 at the edge) for a falloff curve.
float cWorldSound::CalculateVolume(float type, float distance)
{
    float volume;
    switch (static_cast<int>(type)) {
    case 0:
        volume = distance * distance;
        volume = 1.0f - volume;
        break;
    case 1:
        volume = distance / (1.5f - distance * 0.5f);
        volume = 1.0f - volume;
        break;
    case 2:
        volume = 1.0f - distance;
        break;
    case 3:
        volume = 1.0f - distance;
        volume = volume / (1.5f - volume * 0.5f);
        break;
    case 4:
        volume = 1.0f - distance;
        volume = volume * volume;
        break;
    case 5:
        if (distance <= 0.7f) {
            volume = 1.0f;
        } else {
            volume = 1.0f - distance;
            volume = volume / 0.3f;
        }
        break;
    }
    return volume;
}
#endif

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022BD68__Fv);
#ifdef SKIP_ASM
// The static initialiser of three t3Vector globals, with the values of crowdsys's func_00221428.
extern t3Vector D_003D2B78;
extern t3Vector D_003D2B88;
extern t3Vector D_003D2B98;

void func_0022BD68()
{
    D_003D2B98.Vector.X = 1.0f;
    D_003D2B98.Vector.Y = 0.0758f;
    D_003D2B98.Vector.Z = 0.002f;
    D_003D2B88.Vector.X = 1.0f;
    D_003D2B88.Vector.Y = 0.4746f;
    D_003D2B88.Vector.Z = 0.0f;
    D_003D2B78.Vector.X = 1.0f;
    D_003D2B78.Vector.Y = 0.9645f;
    D_003D2B78.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("sound/icepick/worldtrigger", func_0022BDE8__FRC8t3VectorT0);
#ifdef SKIP_ASM
// The dot product.
float func_0022BDE8(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif
