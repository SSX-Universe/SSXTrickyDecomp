#include "common.h"
#include "math/eamath.h"
#include "sound/bankmonitor.h"
#include "sound/streamsys.h"
#include "realmem.h"
#include "snd2.h"
#include "string.h"

void bxLogPrint(char* format, ...);

INCLUDE_ASM("sound/bankmonitor", __20cBankMonitorInstance);
#ifdef SKIP_ASM
cBankMonitorInstance::cBankMonitorInstance()
{
    mMonitorType = MONITOR_NONE;
    mFading = 0;
    mCloseStateLocked = false;
    mVolMultiplier = -1.0f;
    mLastPitch = 0x8000;
    mLastVolume = -1;
    mLastAzimuth = -30000;
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_20cBankMonitorInstance);
#ifdef SKIP_ASM
cBankMonitorInstance::~cBankMonitorInstance()
{
}
#endif

INCLUDE_ASM("sound/bankmonitor", DonePlaying__20cBankMonitorInstance);
#ifdef SKIP_ASM
// Whether the sound has finished, asked of the library that plays this kind of sound.
bool cBankMonitorInstance::DonePlaying()
{
    switch (mMonitorType) {
    case MONITOR_BANK: {
        SNDSYS_entercritical();
        bool over = SNDover(mHandle) != 0;
        SNDSYS_leavecritical();
        return over;
    }
    case MONITOR_MIDI: {
        SNDSYS_entercritical();
        int status = SNDseqstatus(mHandle);
        SNDSYS_leavecritical();
        return status == 2 || status < 0;
    }
    case MONITOR_STREAM: {
        SNDREQUESTSTATUS status;
        SNDSYS_entercritical();
        if (SNDSTRM_requeststatus(mHandle, &status) >= 0) {
            SNDSYS_leavecritical();
            return status.state == 3;
        }
        SNDSYS_leavecritical();
        return true;
    }
    }
    return true;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Reset__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Reset()
{
    StopSound();
    mLastPitch = 0x8000;
    mLastVolume = -1;
    mMonitorType = MONITOR_NONE;
    mFading = 0;
    mCloseStateLocked = false;
    mLastAzimuth = 0xFFFF;
}
#endif

INCLUDE_ASM("sound/bankmonitor", IsFree__20cBankMonitorInstance);
#ifdef SKIP_ASM
// A slot is free when it holds no sound, or when its sound closes itself on end and has finished.
bool cBankMonitorInstance::IsFree()
{
    if (mMonitorType == MONITOR_NONE) {
        return true;
    }
    if (mCloseOnEnd && DonePlaying()) {
        Reset();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/bankmonitor", DistSq__20cBankMonitorInstanceRC6t4vectT1);
#ifdef SKIP_ASM
float cBankMonitorInstance::DistSq(const t4vect& a, const t4vect& b)
{
    float x = a.x() - b.x();
    float y = a.y() - b.y();
    float z = a.z() - b.z();
    return x * x + y * y + z * z;
}
#endif

INCLUDE_ASM("sound/bankmonitor", ExpScale__Fiff);
#ifdef SKIP_ASM
// Volume at a distance: a squared fall-off that reaches 0 at vanish.
int ExpScale(int Vol, float Dist, float Vanish)
{
    Dist -= 0.5f;
    if (Dist < 0.0f) {
        Dist = 0.0f;
    }
    int result = 0;
    if (Dist < Vanish && 0.0f < Vanish) {
        float scale = (Vanish - Dist) / Vanish;
        result = (int)(scale * scale * Vol);
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Dist2Vol__20cBankMonitorInstanceiff);
#ifdef SKIP_ASM
int cBankMonitorInstance::Dist2Vol(int Vol, float Dist, float Vanish)
{
    return ExpScale(Vol, Dist, Vanish);
}
#endif

INCLUDE_ASM("sound/bankmonitor", Doppler__20cBankMonitorInstanceff);
#ifdef SKIP_ASM
// Pitch multiplier for a sound moving at delta / time, clamped to +-20 mph (894.08 cm/s).
float cBankMonitorInstance::Doppler(float delta, float time)
{
    float speed = delta / time;
    const float kMaxSpeed = 20.0f * 44.704f; // 20 mph in cm/s
    if (speed < -kMaxSpeed) {
        speed = -kMaxSpeed;
    } else if (kMaxSpeed < speed) {
        speed = kMaxSpeed;
    }
    return (speed + 8000.0f) / 8000.0f;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetBank__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetBank(int Bank, int Patch)
{
    mRestartBank = Bank;
    mRestartPatch = Patch;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetStream__20cBankMonitorInstanceP15cStreamInstancePCci);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetStream(cStreamInstance* stream, const char* name, int offset)
{
    mStream = stream;
    libc__strcpy_newlib_(mRestartName, name);
    mRestartOffset = offset;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetMIDI__20cBankMonitorInstancePci);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetMIDI(char* data, int bank)
{
    mRestartData = data;
    mRestartPatch = bank;
}
#endif

INCLUDE_ASM("sound/bankmonitor", SetLastDistance__20cBankMonitorInstanceP12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitorInstance::SetLastDistance(cBankMonitor* monitor)
{
    SNDPLAYOPTS opts;
    mLastDist = EA::Math::fSqrt(monitor->Calc3DPos(this, &opts));
}
#endif

INCLUDE_ASM("sound/bankmonitor", PosUpdate__20cBankMonitorInstanceii);
#ifdef SKIP_ASM
// Repositions the sound, skipping azimuth changes smaller than 512.
void cBankMonitorInstance::PosUpdate(int azimuth, int elevation)
{
    int delta = azimuth - mLastAzimuth;
    if (delta > -512 && delta < 512) {
        return;
    }
    mLastAzimuth = azimuth;
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDSYS_entercritical();
        SND3dpos(mHandle, azimuth, elevation);
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI:
        SNDSYS_entercritical();
        SNDMIDI_azimuth(mHandle, azimuth);
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM:
        mStream->Set3DPosition(azimuth, elevation);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", PitchUpdate__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Sets the pitch, skipping changes smaller than 256.
void cBankMonitorInstance::PitchUpdate(int Pitch)
{
    Pitch = (Pitch <? 0x3FFF) >? 0;
    int delta = Pitch - mLastPitch;
    if (delta > -256 && delta < 256) {
        return;
    }
    mLastPitch = Pitch;
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDSYS_entercritical();
        SNDpitchmult(mHandle, Pitch);
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI:
        SNDSYS_entercritical();
        SNDMIDI_pitchmult(mHandle, Pitch);
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM:
        mStream->SetPitch(Pitch);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", VolUpdate__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Applies the monitor's volume multiplier and sends the new volume when it moved by more than 4. A volume
// of -1 stops the sound instead.
void cBankMonitorInstance::VolUpdate(int Vol)
{
    int requested = Vol;
    switch (mMonitorType) {
    case MONITOR_BANK: // bank
        if (mVolMultiplier >= 0.0f) {
            Vol = static_cast<int>(mVolMultiplier * Vol);
        }
        Vol = Vol < 128 ? Vol : 127;
        Vol = Vol > -1 ? Vol : 0;
        if (mLastVolume >= 0 && static_cast<unsigned int>(Vol - mLastVolume + 4) <= 8) {
            return;
        }
        mLastVolume = Vol;
        SNDSYS_entercritical();
        if (requested == -1) {
            SNDstop(mHandle);
        } else {
            SNDvol(mHandle, Vol);
        }
        SNDSYS_leavecritical();
        return;
    case MONITOR_MIDI: // MIDI sequence
        if (mVolMultiplier >= 0.0f) {
            Vol = static_cast<int>(mVolMultiplier * Vol);
        }
        Vol = Vol < 128 ? Vol : 127;
        Vol = Vol > -1 ? Vol : 0;
        if (mLastVolume >= 0 && static_cast<unsigned int>(Vol - mLastVolume + 4) <= 8) {
            return;
        }
        mLastVolume = Vol;
        SNDSYS_entercritical();
        if (requested == -1) {
            SNDseqstop(mHandle);
        } else {
            SNDseqvol(mHandle, Vol);
        }
        SNDSYS_leavecritical();
        return;
    case MONITOR_STREAM: // stream
        if (mVolMultiplier >= 0.0f) {
            Vol = static_cast<int>(mVolMultiplier * Vol);
        }
        Vol = Vol < 128 ? Vol : 127;
        Vol = Vol > -1 ? Vol : 0;
        if (mLastVolume >= 0 && static_cast<unsigned int>(Vol - mLastVolume + 4) <= 8) {
            return;
        }
        mLastVolume = Vol;
        if (requested == -1) {
            mStream->Purge();
        } else {
            mStream->SetBaseVolume(Vol);
        }
        return;
    default:
        return;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", StopSound__20cBankMonitorInstance);
#ifdef SKIP_ASM
// Starts fading the sound out; a volume target of -1 stops it.
void cBankMonitorInstance::StopSound()
{
    if (mFading) {
        return;
    }
    mActive = false;
    mFading = 1;
    switch (mMonitorType) {
    case MONITOR_BANK: // bank
        SNDSYS_entercritical();
        SNDautovol(mHandle, 25, -1);
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI: // MIDI sequence
        SNDSYS_entercritical();
        SNDseqautovol(mHandle, 25, -1);
        SNDSYS_leavecritical();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", RestartSound__20cBankMonitorInstanceP12cBankMonitor);
#ifdef SKIP_ASM
// Starts the instance's bank sound or MIDI sequence again, silent, with its own volume control.
void cBankMonitorInstance::RestartSound(cBankMonitor* monitor)
{
    mActive = true;
    switch (mMonitorType) {
    case MONITOR_BANK:
        monitor->OPTS_Open();
        monitor->OPTS_VolControl(mVolControl);
        monitor->OPTS_Vol(0);
        SNDSYS_entercritical();
        mHandle = SNDBANK_play(mRestartBank, mRestartPatch, monitor->OPTS_Current());
        SNDSYS_leavecritical();
        monitor->OPTS_Close();
        break;
    case MONITOR_MIDI:
        monitor->OPTS_Open();
        monitor->OPTS_VolControl(mVolControl);
        monitor->OPTS_Vol(0);
        SNDSYS_entercritical();
        mHandle = SNDMIDI_play(monitor->OPTS_Current(), mRestartData, mRestartPatch, -1);
        SNDSYS_leavecritical();
        monitor->OPTS_Close();
        break;
    case MONITOR_STREAM: // streams are not restarted
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", CheckActive__20cBankMonitorInstanceP12cBankMonitorf);
#ifdef SKIP_ASM
// Stops the sound when the listener is beyond its radius and restarts it when back inside; a zero radius
// means no limit. Returns whether the sound is active.
bool cBankMonitorInstance::CheckActive(cBankMonitor* monitor, float dist)
{
    if (mRadius == 0.0f) {
        return true;
    }
    if (mActive) {
        if (dist > mRadius) {
            StopSound();
            return false;
        }
        return true;
    }
    if (dist < mRadius) {
        RestartSound(monitor);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/bankmonitor", Update3D__20cBankMonitorInstanceP12cBankMonitorf);
#ifdef SKIP_ASM
// Repositions a playing sound and updates its pitch and volume; frees the slot once a faded sound is done.
void cBankMonitorInstance::Update3D(cBankMonitor* monitor, float delta)
{
    if (mMonitorType == MONITOR_NONE) {
        return;
    }
    int vol = 0;
    if (mMonitorType == MONITOR_STREAM) {
        SNDREQUESTSTATUS status;
        SNDSYS_entercritical();
        int result = SNDSTRM_requeststatus(mHandle, &status);
        SNDSYS_leavecritical();
        if (result <= 0 && status.state != 2) {
            return;
        }
    }
    if (monitor->mPositionalEnable && mPosition) {
        SNDPLAYOPTS opts;
        float dist = EA::Math::fSqrt(monitor->Calc3DPos(this, &opts));
        if (mExternalVol || CheckActive(monitor, dist)) {
            float pitch;
            if (mLastDist != -1.0f && monitor->mDopplerEnable) {
                pitch = Doppler(mLastDist - dist, delta);
            } else {
                pitch = 1.0f;
            }
            PosUpdate(opts.azimuth, opts.elevation);
            PitchUpdate(static_cast<int>(pitch * 4096.0f));
            if (mExternalVol) {
                vol = mBaseVol;
            } else {
                if (mVanish == 0.0f) {
                    vol = Dist2Vol(mBaseVol, dist, 30.0f);
                } else {
                    vol = Dist2Vol(mBaseVol, dist, mVanish);
                }
            }
        }
        vol = (vol <? 127) >? 0;
        mLastDist = dist;
    } else {
        vol = mBaseVol;
    }
    if (!mFading) {
        if (mVolControl) {
            vol = static_cast<int>(vol * *mVolControl);
        }
        VolUpdate(vol);
    } else if (DonePlaying()) {
        mHandle = -1;
        mFading = 0;
        mActive = false;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Pause__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Pause()
{
    if (IsFree() || mFading) {
        return;
    }
    PitchUpdate(0);
    VolUpdate(0);
    if (mMonitorType == MONITOR_MIDI) {
        SNDseqpause(mHandle);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Resume__20cBankMonitorInstance);
#ifdef SKIP_ASM
void cBankMonitorInstance::Resume()
{
    if (IsFree()) {
        return;
    }
    PitchUpdate(0x1000);
    if (mMonitorType == MONITOR_MIDI) {
        SNDseqresume(mHandle);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", Fade__20cBankMonitorInstancefib);
#ifdef SKIP_ASM
// Fades to a volume (0 to 127) over time (100 library ticks per second); volume -1 fades the sound out.
// Nothing happens once it is fading out.
void cBankMonitorInstance::Fade(float time, int volume, bool stopAtEnd)
{
    if (stopAtEnd) {
        mCloseStateLocked = true;
        mCloseOnEnd = true;
    }
    if (mFading) {
        return;
    }
    if (volume == -1) {
        mFading = 1;
    } else {
        volume = (volume <? 127) >? 0;
    }
    switch (mMonitorType) {
    case MONITOR_BANK:
        SNDSYS_entercritical();
        if (time != 0.0f) {
            SNDautovol(mHandle, static_cast<int>(time * 100.0f), volume);
        } else {
            SNDvol(mHandle, volume);
        }
        SNDSYS_leavecritical();
        break;
    case MONITOR_MIDI:
        SNDSYS_entercritical();
        if (time != 0.0f) {
            SNDseqautovol(mHandle, static_cast<int>(time * 100.0f), volume);
        } else {
            SNDseqvol(mHandle, volume);
        }
        SNDSYS_leavecritical();
        break;
    case MONITOR_STREAM:
        if (mFading) {
            mStream->Purge();
        } else {
            mStream->SetBaseVolume(volume);
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", __12cBankMonitor14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankMonitor::cBankMonitor(eSOUNDDEF_MODE audioMode)
    : cMonitor(audioMode)
{
    mReEntry = 0;
    mDopplerEnable = 1;
    mPositionalEnable = 1;
    mBankMonitorInstance = new ("mBankMonitorInstance", 0) cBankMonitorInstance[64];
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_12cBankMonitor);
#ifdef SKIP_ASM
cBankMonitor::~cBankMonitor()
{
    delete[] mBankMonitorInstance;
}
#endif

INCLUDE_ASM("sound/bankmonitor", FindFreeInstance__12cBankMonitori);
#ifdef SKIP_ASM
// The index of the which-th free instance (counting from 1), or -1.
int cBankMonitor::FindFreeInstance(int SkipCount)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].IsFree() && --SkipCount == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Create__12cBankMonitorii12eMonitorType);
#ifdef SKIP_ASM
cBankMonitorInstance* cBankMonitor::BANKMONITOR_Create(int Handle, int Vol, eMonitorType Type)
{
    cBankMonitorInstance* instance = 0;
    mReEntry++;
    int index = FindFreeInstance(mReEntry);
    if (index >= 0) {
        instance = &mBankMonitorInstance[index];
        instance->Reset();
        instance->SetType(Type);
        instance->SetHandle(Handle);
        instance->SetVolControl(OPTS_GetVolControl());
        instance->SetBaseVol(Vol);
        instance->SetPosition(static_cast<const t4vect*>(OPTS_GetPos()));
        instance->SetCallback(OPTS_GetCallback());
        instance->SetPtr(OPTS_GetPtr());
        instance->SetViewport(OPTS_GetViewport());
        if (OPTS_GetStaticPos()) {
            instance->SetStatic();
        }
        instance->SetVanish(OPTS_GetVanish());
        instance->SetRadius(OPTS_GetRadius());
        instance->SetExternalVol(OPTS_GetExternalVol());
        instance->SetCloseOnEnd(OPTS_GetCloseOnEnd());
        instance->SetVolMultiplier(-1.0f);
        if (OPTS_GetPos()) {
            instance->SetLastDistance(this);
        }
        instance->SetActive(Handle >= 0);
    } else {
        bxLogPrint("************* WARNING: Out of BankMonitor instances\n");
        switch (Type) {
            case MONITOR_BANK:
                SNDstop(Handle);
                break;
            case MONITOR_MIDI:
                SNDseqstop(Handle);
                break;
        }
    }
    mReEntry--;
    return instance;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Pause__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Pause()
{
    mPaused = 1;
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Pause();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Resume__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Resume()
{
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Resume();
    }
    mPaused = 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_FadeOut__12cBankMonitorif12eMonitorType);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_FadeOut(int handle, float fadeTime, eMonitorType type)
{
    cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, type);
    if (instance) {
        instance->Fade(fadeTime, -1, false);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Destroy__12cBankMonitori);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Destroy(int Index)
{
    mBankMonitorInstance[Index].Reset();
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll()
{
    for (int i = 0; i < 64; i++) {
        BANKMONITOR_Destroy(i);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitorPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll(tSndPlayCallback Callback)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].Calls(Callback)) {
            mBankMonitorInstance[i].Reset();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_GetHandle__12cBankMonitori12eMonitorType);
#ifdef SKIP_ASM
// The instance playing this handle, or 0.
cBankMonitorInstance* cBankMonitor::BANKMONITOR_GetHandle(int handle, eMonitorType type)
{
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree() && mBankMonitorInstance[i].mMonitorType == type &&
            mBankMonitorInstance[i].mHandle == handle) {
            return &mBankMonitorInstance[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_StopHandle__12cBankMonitorif12eMonitorType);
#ifdef SKIP_ASM
// A zero fade time stops the sound at once.
void cBankMonitor::BANKMONITOR_StopHandle(int handle, float fadeTime, eMonitorType type)
{
    cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, type);
    if (instance) {
        if (fadeTime != 0.0f) {
            instance->Fade(fadeTime, -1, true);
        } else {
            instance->Reset();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Active__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Active()
{
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree() && mBankMonitorInstance[i].mActive) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Used__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Used()
{
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if (!mBankMonitorInstance[i].IsFree()) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_CameraChange__12cBankMonitor);
#ifdef SKIP_ASM
// Forgets every instance's last distance, so the Doppler shift doesn't jump on the new camera.
void cBankMonitor::BANKMONITOR_CameraChange()
{
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].InvalidateDoppler();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_PositionalEnabled__12cBankMonitor);
#ifdef SKIP_ASM
bool cBankMonitor::BANKMONITOR_PositionalEnabled()
{
    return mPositionalEnable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DopplerEnabled__12cBankMonitor);
#ifdef SKIP_ASM
bool cBankMonitor::BANKMONITOR_DopplerEnabled()
{
    return mDopplerEnable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_SetPositional__12cBankMonitorb);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_SetPositional(bool Enable)
{
    mPositionalEnable = Enable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_SetDoppler__12cBankMonitorb);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_SetDoppler(bool Enable)
{
    mDopplerEnable = Enable;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Paused__12cBankMonitor);
#ifdef SKIP_ASM
int cBankMonitor::BANKMONITOR_Paused()
{
    return mPaused;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_GetInstance__12cBankMonitori);
#ifdef SKIP_ASM
cBankMonitorInstance* cBankMonitor::BANKMONITOR_GetInstance(int Index)
{
    return &mBankMonitorInstance[Index];
}
#endif

INCLUDE_RODATA("sound/bankmonitor", _vt$12cBankMonitor);

INCLUDE_ASM("sound/bankmonitor", __tf12cBankMonitor);

INCLUDE_ASM("sound/bankmonitor", func_0020C4B8__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0020C4B8(void* block)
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

INCLUDE_ASM("sound/bankmonitor", func_0020C4F8__FPv);
#ifdef SKIP_ASM
// The same again.
void func_0020C4F8(void* block)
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
