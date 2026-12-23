#include "common.h"
#include "realmem.h"
#include "ai/aiworld.h"
#include "math/eamath.h"
#include "sound/icepick/worldsound.h"
#include "sound/icepick/worldtriggermanager.h"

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
// The static initialiser of the file that ends here: the colours of ui/overlaycolours.h. Still written by hand: this
// unit holds two initialisers, so it is two original files, and the compiler writes only one per unit. Splitting the
// unit after the first one (0x0022B240) and its inline copies would let this one be the header's too.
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
