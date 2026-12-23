#include "common.h"
#include "realmem.h"
#include <string.h>
#include <stdio.h>
#include "sound/fileparser.h"
#include "sound/bxaudio.h"
#include "sound/sndplayopts.h"
#include "ai/ai.h"

// The world sound object's lookup of an instance's four volume triggers (SSX 3's cWorldSound::GetAudioVolumeTriggers;
// the class isn't known here) and the object (D_00346F58), both unnamed.
void GetAudioVolumeTriggers(void* worldSound, int pInst, int& trigger0, int& trigger1, int& trigger2, int& trigger3);
extern void* D_00346F58;
#include "sound/icepick/worldtriggermanager.h"

#ifdef SKIP_ASM
// This file's static initialiser (0x0022E420) builds the three colours.
#include "ui/overlaycolours.h"
#endif

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0A00);

INCLUDE_ASM("sound/icepick/worldtriggermanager", WORLDTRIGGERMANAGER_Init__Fv);
#ifdef SKIP_ASM
void WORLDTRIGGERMANAGER_Init()
{
    if (gWorldTriggerManager == 0) {
        gWorldTriggerManager = new ("WorldTriggerManager", 0) cWorldTriggerManager;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", WORLDTRIGGERMANAGER_DeInit__Fv);
#ifdef SKIP_ASM
void WORLDTRIGGERMANAGER_DeInit()
{
    delete gWorldTriggerManager;
    gWorldTriggerManager = 0;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", __21cWorldTriggerInstance);
#ifdef SKIP_ASM
cWorldTriggerInstance::cWorldTriggerInstance()
{
    m_bInUse = false;
    m_iObjectRef = 0;
    m_iVolNum = 0;
    m_eAudioTrigger = 0;
    m_fVolume = 0.0f;
    m_bPositional = false;
    m_vPosition.Vector.X = 0.0f;
    m_vPosition.Vector.Y = 0.0f;
    m_vPosition.Vector.Z = 0.0f;
    m_vPosition.Vector.W = 1.0f;
    m_iAudioHandle = -1;
    m_bTouch = false;
    m_bCrowdTrigger = false;
    m_iSwapBank = -1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", _$_21cWorldTriggerInstance);
#ifdef SKIP_ASM
cWorldTriggerInstance::~cWorldTriggerInstance()
{
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SameTriggerInstance__21cWorldTriggerInstanceiii);
#ifdef SKIP_ASM
bool cWorldTriggerInstance::SameTriggerInstance(int ObjectRef, int VolNum, int ViewPort)
{
    if (ObjectRef == m_iObjectRef && VolNum == m_iVolNum && ViewPort == m_iViewPort) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Update__21cWorldTriggerInstance);
#ifdef SKIP_ASM
// Starts the trigger's sound if it isn't playing yet, else sets its volume. Crowd sounds go through the crowd's own
// bank; a swap trigger only plays in the followed rider's view, once its bank has loaded.
void cWorldTriggerInstance::Update()
{
    if (m_iAudioHandle == -1) {
        if (CrowdTrigger(m_eAudioTrigger)) {
            int bank;
            int patch;
            if (!TriggerToPatch(m_eAudioTrigger, bank, patch, m_iViewPort)) {
                Reset();
                return;
            }
            m_bCrowdTrigger = true;
            D_00343050->CROWD_Open();
            D_00343050->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
            D_00343050->OPTS_VolControl(D_00343050->GetCurrAppliedVolumePtr(4));
            if (m_bPositional) {
                D_00343050->OPTS_Position(&m_vPosition);
                D_00343050->OPTS_ExternalVol(true);
                D_00343050->OPTS_CloseOnEnd(false);
            }
            D_00343050->OPTS_Viewport(m_iViewPort);
            m_iAudioHandle = D_00343050->CROWD_Play(patch);
        } else {
            int bank;
            int patch;
            if (gWorldTriggerManager->PlayingTriggerInstance(m_iObjectRef, m_iVolNum, this)) {
                Reset();
                return;
            }
            if (!TriggerToPatch(m_eAudioTrigger, bank, patch, m_iViewPort)) {
                Reset();
                return;
            }
            int status = -1;
            m_bCrowdTrigger = false;
            if (bank == 6) {
                cBoarder* rider = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(m_iViewPort)->Unknown14);
                if (rider != D_00343050->GetFocusRider(-1)) {
                    Reset();
                    return;
                }
                if (gWorldTriggerManager->SwapTriggerPlaying(m_eAudioTrigger)) {
                    Reset();
                    return;
                }
                if (m_iSwapBank == -1 && !func_0022C648(m_eAudioTrigger, m_iSwapBank)) {
                    Reset();
                    return;
                }
                status = D_00343050->func_0021A548(m_iSwapBank);
            }
            if (!gWorldTriggerManager->AfterCollisionTrigger(m_eAudioTrigger) ||
                gWorldTriggerManager->ObjectHit(m_iObjectRef)) {
                if (bank != 6 || status == 1) {
                    D_00343050->SFX_Begin(bank, patch);
                    D_00343050->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
                    D_00343050->OPTS_VolControl(D_00343050->GetCurrAppliedVolumePtr(4));
                    if (m_bPositional) {
                        D_00343050->OPTS_Position(&m_vPosition);
                        D_00343050->OPTS_ExternalVol(true);
                        D_00343050->OPTS_CloseOnEnd(false);
                    }
                    m_iAudioHandle = D_00343050->SFX_End();
                }
            } else {
                Reset();
            }
        }
    } else if (m_bCrowdTrigger) {
        D_00343050->CROWD_SetVolume(m_iAudioHandle, static_cast<int>(m_fVolume * 127.0f));
    } else {
        cBankMonitorInstance* instance = D_00343050->BANKMONITOR_GetHandle(m_iAudioHandle, MONITOR_BANK);
        if (instance) {
            instance->mBaseVol = static_cast<int>(m_fVolume * 127.0f);
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Stop__21cWorldTriggerInstance);
#ifdef SKIP_ASM
// Fades the trigger's sound out (crowd sounds have their own stop) and forgets it.
void cWorldTriggerInstance::Stop()
{
    if (m_bCrowdTrigger) {
        D_00343050->CROWD_Stop(m_iAudioHandle, 0.25f);
    } else {
        D_00343050->BANKMONITOR_StopHandle(m_iAudioHandle, 0.25f, MONITOR_BANK);
    }
    m_iAudioHandle = -1;
    m_iSwapBank = -1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", TriggerToPatch__21cWorldTriggerInstanceiRiT2i);
#ifdef SKIP_ASM
int cWorldTriggerInstance::TriggerToPatch(int trigger, int& bank, int& patch, int viewport)
{
    return gWorldTriggerManager->TriggerToPatch(trigger, bank, patch, viewport);
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", CrowdTrigger__21cWorldTriggerInstancei);
#ifdef SKIP_ASM
bool cWorldTriggerInstance::CrowdTrigger(int trigger)
{
    return trigger >= 0x61 && trigger <= 0x63;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_0022C648__21cWorldTriggerInstanceiRi);
#ifdef SKIP_ASM
// Starts loading the bank a swap trigger plays and gives its handle. The general chant (0x66) picks a random chant
// bank: the first riders' character has its own, the rest share the general ones.
bool cWorldTriggerInstance::func_0022C648(int trigger, int& swapBank)
{
    char path[0x40];
    switch (trigger) {
    case 0x4F:
        __builtin_strcpy(path, "|data\\audio\\Dynkicker1.bnk");
        break;
    case 0x50:
        __builtin_strcpy(path, "|data\\audio\\Dynkicker2.bnk");
        break;
    case 0x51:
        __builtin_strcpy(path, "|data\\audio\\GoGo1.bnk");
        break;
    case 0x52:
        __builtin_strcpy(path, "|data\\audio\\GoGo2.bnk");
        break;
    case 0x53:
        __builtin_strcpy(path, "|data\\audio\\Gravelpit.bnk");
        break;
    case 0x54:
        __builtin_strcpy(path, "|data\\audio\\Helicopter2.bnk");
        break;
    case 0x55:
        __builtin_strcpy(path, "|data\\audio\\Megaplexfan.bnk");
        break;
    case 0x56:
        __builtin_strcpy(path, "|data\\audio\\Movingramp.bnk");
        break;
    case 0x57:
        __builtin_strcpy(path, "|data\\audio\\Octocar1.bnk");
        break;
    case 0x58:
        __builtin_strcpy(path, "|data\\audio\\River.bnk");
        break;
    case 0x59:
        __builtin_strcpy(path, "|data\\audio\\RiverSmall.bnk");
        break;
    case 0x5A:
        __builtin_strcpy(path, "|data\\audio\\Snowmachine.bnk");
        break;
    case 0x5B:
        __builtin_strcpy(path, "|data\\audio\\Snowmachinemist.bnk");
        break;
    case 0x5C:
        __builtin_strcpy(path, "|data\\audio\\Snowcat.bnk");
        break;
    case 0x5D:
        __builtin_strcpy(path, "|data\\audio\\Steam1.bnk");
        break;
    case 0x5E:
        __builtin_strcpy(path, "|data\\audio\\Steam2.bnk");
        break;
    case 0x5F:
        if (gWorldTriggerManager->Unknown4440) {
            __builtin_strcpy(path, "|data\\audio\\Trafficloop.bnk");
        } else {
            __builtin_strcpy(path, "|data\\audio\\Traffic_Loop2.bnk");
        }
        break;
    case 0x60:
        __builtin_strcpy(path, "|data\\audio\\Truckidle.bnk");
        break;
    case 0x66: {
        cBoarder* rider = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(m_iViewPort)->Unknown14);
        int index;
        if (rider == D_00343050->GetFocusRider(-1)) {
            if (rider->Unknown110 < 2) {
                index = (D_00343050->SndRand() & 0x7FFF) * gWorldTriggerManager->NumCharChantBanks / 0x7FFF;
                if (index < gWorldTriggerManager->NumCharChantBanks) {
                    libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[rider->Unknown464->Unknown38][index]);
                } else {
                    return false;
                }
            } else if (rider->Unknown110 < 4) {
                if (static_cast<int>((D_00343050->SndRand() & 0x7FFF) * 101 / 0x7FFF) < 50) {
                    index = (D_00343050->SndRand() & 0x7FFF) * gWorldTriggerManager->NumCharChantBanks / 0x7FFF;
                    if (index < gWorldTriggerManager->NumCharChantBanks) {
                        libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[rider->Unknown464->Unknown38][index]);
                    } else {
                        return false;
                    }
                } else {
                    index = (D_00343050->SndRand() & 0x7FFF) * gWorldTriggerManager->NumGenChantBanks / 0x7FFF;
                    libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[12][index]);
                }
            } else {
                index = (D_00343050->SndRand() & 0x7FFF) * gWorldTriggerManager->NumGenChantBanks / 0x7FFF;
                libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[12][index]);
            }
        } else {
            return false;
        }
        break;
    }
    case 0x67:
        __builtin_strcpy(path, "|data\\audio\\Birds1.bnk");
        break;
    case 0x68:
        __builtin_strcpy(path, "|data\\audio\\Cowbell.bnk");
        break;
    case 0x69:
        __builtin_strcpy(path, "|data\\audio\\CowbellsWoo.bnk");
        break;
    case 0x6A:
        __builtin_strcpy(path, "|data\\audio\\Dog1.bnk");
        break;
    case 0x6B:
        __builtin_strcpy(path, "|data\\audio\\Tunnel1.bnk");
        break;
    case 0x6C:
        __builtin_strcpy(path, "|data\\audio\\Woo1.bnk");
        break;
    case 0x6D:
        __builtin_strcpy(path, "|data\\audio\\Woo2.bnk");
        break;
    case 0x6E:
        __builtin_strcpy(path, "|data\\audio\\Bird_Crows.bnk");
        break;
    case 0x6F:
        __builtin_strcpy(path, "|data\\audio\\Bird_Eagle.bnk");
        break;
    case 0x70:
        __builtin_strcpy(path, "|data\\audio\\Bird_Flap.bnk");
        break;
    case 0x71:
        __builtin_strcpy(path, "|data\\audio\\Bird_Owl.bnk");
        break;
    case 0x72:
        __builtin_strcpy(path, "|data\\audio\\Bird_Woodpecker.bnk");
        break;
    case 0x73:
        __builtin_strcpy(path, "|data\\audio\\Coyote.bnk");
        break;
    case 0x74:
        __builtin_strcpy(path, "|data\\audio\\Wind1.bnk");
        break;
    case 0x75:
        __builtin_strcpy(path, "|data\\audio\\Wind2.bnk");
        break;
    case 0x76:
        __builtin_strcpy(path, "|data\\audio\\Wolf.bnk");
        break;
    case 0x77:
        __builtin_strcpy(path, "|data\\audio\\Plane_Far.bnk");
        break;
    case 0x78:
        __builtin_strcpy(path, "|data\\audio\\Birds_Summer.bnk");
        break;
    case 0x79:
        __builtin_strcpy(path, "|data\\audio\\Birds_Vulture.bnk");
        break;
    case 0x7A:
        __builtin_strcpy(path, "|data\\audio\\Birds_Tropical.bnk");
        break;
    case 0x7B:
        __builtin_strcpy(path, "|data\\audio\\Boat.bnk");
        break;
    case 0x7C:
        __builtin_strcpy(path, "|data\\audio\\TV1.bnk");
        break;
    case 0x7D:
        __builtin_strcpy(path, "|data\\audio\\TV2.bnk");
        break;
    case 0x7E:
        __builtin_strcpy(path, "|data\\audio\\TV3.bnk");
        break;
    case 0x7F:
        __builtin_strcpy(path, "|data\\audio\\TV4.bnk");
        break;
    case 0x80:
        __builtin_strcpy(path, "|data\\audio\\Dog2.bnk");
        break;
    case 0x81:
        __builtin_strcpy(path, "|data\\audio\\Parkade.bnk");
        break;
    case 0x82:
        __builtin_strcpy(path, "|data\\audio\\MineShaft.bnk");
        break;
    case 0x83:
        __builtin_strcpy(path, "|data\\audio\\RattleSnake.bnk");
        break;
    case 0x84:
        __builtin_strcpy(path, "|data\\audio\\Seagulls1.bnk");
        break;
    case 0x85:
        __builtin_strcpy(path, "|data\\audio\\Seagulls2.bnk");
        break;
    case 0x86:
        if (gWorldTriggerManager->Unknown4444) {
            __builtin_strcpy(path, "|data\\audio\\Trafficloop.bnk");
        } else {
            __builtin_strcpy(path, "|data\\audio\\Traffic_Loop2.bnk");
        }
        break;
    case 0x87:
        __builtin_strcpy(path, "|data\\audio\\Penguins.bnk");
        break;
    case 0x88:
        __builtin_strcpy(path, "|data\\audio\\Birds_Nightingale.bnk");
        break;
    case 0x89:
        __builtin_strcpy(path, "|data\\audio\\Dog3.bnk");
        break;
    case 0x8A:
        __builtin_strcpy(path, "|data\\audio\\Birds_Hawk.bnk");
        break;
    case 0x8B:
        __builtin_strcpy(path, "|data\\audio\\Birds_Lark.bnk");
        break;
    case 0x8C:
        __builtin_strcpy(path, "|data\\audio\\Birds_Pigeon.bnk");
        break;
    case 0x8D:
        __builtin_strcpy(path, "|data\\audio\\Birds_Falcon.bnk");
        break;
    case 0x8E:
        __builtin_strcpy(path, "|data\\audio\\Birds_Woodpecker2.bnk");
        break;
    case 0x8F:
        __builtin_strcpy(path, "|data\\audio\\Birds_Sparrow.bnk");
        break;
    case 0x90:
        __builtin_strcpy(path, "|data\\audio\\Bird_Crows2.bnk");
        break;
    case 0x91:
        __builtin_strcpy(path, "|data\\audio\\Bird_Crows3.bnk");
        break;
    case 0x92:
        __builtin_strcpy(path, "|data\\audio\\Bird_Eagle2.bnk");
        break;
    case 0x93:
        __builtin_strcpy(path, "|data\\audio\\Bird_Eagle3.bnk");
        break;
    case 0x9F:
        __builtin_strcpy(path, "|data\\audio\\SkyTrain_Outdoors.bnk");
        break;
    case 0xA0:
        __builtin_strcpy(path, "|data\\audio\\SkyTrainStation.bnk");
        break;
    case 0xA1:
        __builtin_strcpy(path, "|data\\audio\\Mall.bnk");
        break;
    case 0xA2:
        __builtin_strcpy(path, "|data\\audio\\Sewer.bnk");
        break;
    case 0xA3:
        __builtin_strcpy(path, "|data\\audio\\Office.bnk");
        break;
    case 0xA4:
        __builtin_strcpy(path, "|data\\audio\\Port.bnk");
        break;
    case 0xA5:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_1.bnk");
        break;
    case 0xA6:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_2.bnk");
        break;
    case 0xA7:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_3.bnk");
        break;
    case 0xA8:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_4.bnk");
        break;
    case 0xA9:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_5.bnk");
        break;
    case 0xAA:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_6.bnk");
        break;
    case 0xAB:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_7.bnk");
        break;
    case 0xAC:
        __builtin_strcpy(path, "|data\\audio\\Alleyway_8.bnk");
        break;
    case 0xAD:
        __builtin_strcpy(path, "|data\\audio\\ElectricRoof.bnk");
        break;
    case 0xAE:
        __builtin_strcpy(path, "|data\\audio\\ElectricRoof2.bnk");
        break;
    case 0xAF:
        __builtin_strcpy(path, "|data\\audio\\Magnetic_Turbo_Donut.bnk");
        break;
    case 0xB0:
        __builtin_strcpy(path, "|data\\audio\\Super_Conducting_Collider.bnk");
        break;
    case 0xB1:
        __builtin_strcpy(path, "|data\\audio\\CopCar.bnk");
        break;
    case 0xB2:
        __builtin_strcpy(path, "|data\\audio\\Waterfall.bnk");
        break;
    case 0xB7:
        __builtin_strcpy(path, "|data\\audio\\Construction1.bnk");
        break;
    case 0xB8:
        __builtin_strcpy(path, "|data\\audio\\Construction2.bnk");
        break;
    case 0xB9:
        __builtin_strcpy(path, "|data\\audio\\UFO.bnk");
        break;
    default:
        swapBank = -1;
        return false;
    }
    swapBank = D_00343050->FindBank(path);
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Reset__21cWorldTriggerInstance);
#ifdef SKIP_ASM
void cWorldTriggerInstance::Reset()
{
    m_bInUse = false;
    m_bTouch = false;
    m_iAudioHandle = -1;
    m_iSwapBank = -1;
}
#endif

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0B90);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0BB0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0BC8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0BE0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0BF8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0C18);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0C38);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0C58);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0C70);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0C88);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0CA8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0CC0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0CD8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0CF0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0D08);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0D28);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0D48);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0D68);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0D88);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0DA8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0DC0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0DD8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0DF0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0E08);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0E28);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0E48);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0E68);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0E88);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0EA0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0EB8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0ED0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0EE8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0F00);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0F18);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0F30);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0F50);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0F70);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0F90);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0FB0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0FD0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A0FF8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1010);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1030);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1050);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1070);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1090);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A10B8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A10D8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A10F8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1118);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1138);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1158);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1180);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A11A0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A11B8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A11D0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A11E8);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1200);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1220);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1240);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1260);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1280);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A12A0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A12C0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A12E0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1300);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1320);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1340);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1368);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1398);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A13B0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A13D0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A13F0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_003A1410);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", jtbl_003A1430);

INCLUDE_ASM("sound/icepick/worldtriggermanager", __20cWorldTriggerManager);
#ifdef SKIP_ASM
cWorldTriggerManager::cWorldTriggerManager()
{
    mNumHitObjects = 0;
    mLastHitObject = -1;
    mLastHitObjectChecked = -1;
    mLastHitObjectResult = false;
    mMonitorTriggers = true;
    Unknown4440 = 1;
    Unknown4444 = 1;
    m_aWorldTriggerInstances = new ("m_aWorldTriggerInstances", 0) cWorldTriggerInstance[40];
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", _$_20cWorldTriggerManager);
#ifdef SKIP_ASM
cWorldTriggerManager::~cWorldTriggerManager()
{
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", GetFreeInstance__20cWorldTriggerManager);
#ifdef SKIP_ASM
cWorldTriggerInstance* cWorldTriggerManager::GetFreeInstance()
{
    for (int i = 0; i < 40; i++) {
        if (!m_aWorldTriggerInstances[i].m_bInUse) {
            return &m_aWorldTriggerInstances[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", GetTriggerInstance__20cWorldTriggerManageriii);
#ifdef SKIP_ASM
cWorldTriggerInstance* cWorldTriggerManager::GetTriggerInstance(int ObjectRef, int VolNum, int ViewPort)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].m_bInUse
            && m_aWorldTriggerInstances[i].SameTriggerInstance(ObjectRef, VolNum, ViewPort)) {
            return &m_aWorldTriggerInstances[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", HandleTrigger__20cWorldTriggerManageriiiifbG8t3Vector);
#ifdef SKIP_ASM
// Keeps the trigger's sound instance up to date, starting one for a new trigger.
void cWorldTriggerManager::HandleTrigger(int ObjectRef, int VolNum, int ViewPort, int AudioTrigger, float Volume,
                                         bool Positional, t3Vector Position)
{
    if (mMonitorTriggers) {
        cWorldTriggerInstance* instance = GetTriggerInstance(ObjectRef, VolNum, ViewPort);
        if (instance == 0) {
            t4Vector start;
            start = t4Vector(Position.Vector.X, Position.Vector.Y, Position.Vector.Z, 1.0f);
            instance = GetFreeInstance();
            instance->m_bInUse = true;
            instance->m_iObjectRef = ObjectRef;
            instance->m_iVolNum = VolNum;
            instance->m_iViewPort = ViewPort;
            instance->m_eAudioTrigger = AudioTrigger;
            instance->m_fVolume = Volume;
            instance->m_bPositional = Positional;
            instance->m_vPosition = start;
        } else {
            instance->m_fVolume = Volume;
        }
        instance->Touch(true);
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Update__20cWorldTriggerManager);
#ifdef SKIP_ASM
// Updates the triggers touched this frame; the others are released.
void cWorldTriggerManager::Update()
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true) {
            if (!m_aWorldTriggerInstances[i].Touched()) {
                m_aWorldTriggerInstances[i].SetInUse(false);
                m_aWorldTriggerInstances[i].Stop();
            } else {
                m_aWorldTriggerInstances[i].Update();
            }
            m_aWorldTriggerInstances[i].Touch(false);
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", StopAllTriggers__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::StopAllTriggers()
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true) {
            m_aWorldTriggerInstances[i].SetInUse(false);
            m_aWorldTriggerInstances[i].Stop();
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", StopTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Stops every instance playing an audio trigger.
void cWorldTriggerManager::StopTrigger(int audioTrigger)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].m_bInUse == true
            && m_aWorldTriggerInstances[i].m_eAudioTrigger == audioTrigger) {
            m_aWorldTriggerInstances[i].m_bInUse = false;
            m_aWorldTriggerInstances[i].Stop();
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", HandleCollision__20cWorldTriggerManageriiPC8cBoarderi);
#ifdef SKIP_ASM
int cWorldTriggerManager::HandleCollision(int Inst, int AudioTrigger, const cBoarder* Rider, int Vol)
{
    if (Inst) {
        if (Inst != mLastHitObject) {
            if (HasAfterCollisionTrigger(Inst)) {
                AddHitObject(Inst);
            }
        }
        mLastHitObject = Inst;
    }
    int bank;
    int patch;
    if (TriggerToPatch(AudioTrigger, bank, patch, 1)) {
        D_00343050->SFX_Begin(bank, patch);
        D_00343050->OPTS_Vol(Vol);
        D_00343050->OPTS_VolControl(D_00343050->GetCurrAppliedVolumePtr(4));
        if (Rider) {
            D_00343050->OPTS_Position(&Rider->Unknown140);
            D_00343050->OPTS_Viewport(D_00343050->GetClosestCamera(Rider));
            D_00343050->mPosStatic[D_00343050->mInst] = 1;
        }
        return D_00343050->SFX_End();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", TriggerToPatch__20cWorldTriggerManageriRiT2i);
#ifdef SKIP_ASM
// Gives the bank and patch a trigger plays: bank 6 for a swap trigger, 3 for a crowd one (the patch is the crowd
// sound), else bank 2 and the patch from the table; viewport is not used. SSX 3's takes a check argument instead
// and reads the settings file.
bool cWorldTriggerManager::TriggerToPatch(int trigger, int& bank, int& patch, int viewport)
{
    if (SwapTrigger(trigger)) {
        bank = 6;
        patch = 0;
        return true;
    }
    bank = 2;
    switch (trigger) {
    case 0x2:
        patch = 0x22;
        break;
    case 0x3:
        patch = 0x2;
        break;
    case 0x4:
        patch = 0x30;
        break;
    case 0x5:
        patch = 0x1;
        break;
    case 0x6:
        patch = 0x20;
        break;
    case 0x7:
        patch = 0x32;
        break;
    case 0x8:
        patch = 0x29;
        break;
    case 0x9:
        patch = 0x30;
        break;
    case 0xA:
        patch = 0x31;
        break;
    case 0xB:
        patch = 0x21;
        break;
    case 0xC:
        patch = 0x33;
        break;
    case 0xD:
        patch = 0x35;
        break;
    case 0xE:
        patch = 0x36;
        break;
    case 0xF:
        patch = 0x33;
        break;
    case 0x10:
        patch = 0x23;
        break;
    case 0x11:
        patch = 0x25;
        break;
    case 0x12:
        patch = 0x13;
        break;
    case 0x13:
        patch = 0x28;
        break;
    case 0x14:
        patch = 0x35;
        break;
    case 0x15:
        patch = 0x35;
        break;
    case 0x16:
        patch = 0x34;
        break;
    case 0x17:
        patch = 0x16;
        break;
    case 0x18:
        patch = 0x18;
        break;
    case 0x19:
        patch = 0x12;
        break;
    case 0x1A:
        patch = 0x53;
        break;
    case 0x1B:
        patch = 0x46;
        break;
    case 0x1C:
        patch = 0x18;
        break;
    case 0x1D:
        patch = 0x51;
        break;
    case 0x1E:
        patch = 0x3;
        break;
    case 0x1F:
        patch = 0x10;
        break;
    case 0x20:
        patch = 0x52;
        break;
    case 0x21:
        patch = 0x32;
        break;
    case 0x22:
        patch = 0x19;
        break;
    case 0x23:
        patch = 0x3A;
        break;
    case 0x24:
        patch = 0x4F;
        break;
    case 0x25:
        patch = 0x32;
        break;
    case 0x26:
        patch = 0x61;
        break;
    case 0x27:
        patch = 0x11;
        break;
    case 0x28:
        patch = 0x17;
        break;
    case 0x29:
        patch = 0x60;
        break;
    case 0x2A:
        patch = 0x61;
        break;
    case 0x2B:
        patch = 0x33;
        break;
    case 0x2C:
        patch = 0x15;
        break;
    case 0x2D:
        patch = 0x14;
        break;
    case 0x2E:
        patch = 0x16;
        break;
    case 0x2F:
        patch = 0x2D;
        break;
    case 0x30:
        patch = 0x30;
        break;
    case 0x31:
        patch = 0x31;
        break;
    case 0x32:
        patch = 0x2A;
        break;
    case 0x33:
        patch = 0x38;
        break;
    case 0x34:
        patch = 0x33;
        break;
    case 0x35:
        patch = 0x36;
        break;
    case 0x36:
        patch = 0x60;
        break;
    case 0x37:
        patch = 0x13;
        break;
    case 0x38:
        patch = 0x47;
        break;
    case 0x39:
        patch = 0x24;
        break;
    case 0x3A:
        patch = 0;
        break;
    case 0x3B:
        patch = 0x2B;
        break;
    case 0x3C:
        patch = 0x21;
        break;
    case 0x3D:
        patch = 0x23;
        break;
    case 0x3E:
        patch = 0x21;
        break;
    case 0x3F:
        patch = 0x40;
        break;
    case 0x40:
        patch = 0x17;
        break;
    case 0x41:
        patch = 0x37;
        break;
    case 0x42:
        patch = 0x41;
        break;
    case 0x43:
        patch = 0x70;
        break;
    case 0x44:
        patch = 0x26;
        break;
    case 0x45:
        patch = 0x60;
        break;
    case 0x46:
        patch = 0x1;
        break;
    case 0x47:
        patch = 0x22;
        break;
    case 0x48:
        patch = 0x31;
        break;
    case 0x49:
        patch = 0x31;
        break;
    case 0x4A:
        patch = 0x34;
        break;
    case 0x4B:
        patch = 0x34;
        break;
    case 0x4C:
        patch = 0x39;
        break;
    case 0x4D:
        patch = 0x36;
        break;
    case 0x4E:
        patch = 0x35;
        break;
    case 0x61:
        bank = 3;
        patch = 0;
        break;
    case 0x62:
        bank = 3;
        patch = 1;
        break;
    case 0x63:
        bank = 3;
        patch = 2;
        break;
    case 0x94:
        patch = 0x6;
        break;
    case 0x95:
        patch = 0x7;
        break;
    case 0x96:
        patch = 0x8;
        break;
    case 0x97:
        patch = 0x9;
        break;
    case 0x98:
        patch = 0x73;
        break;
    case 0x99:
        patch = 0x74;
        break;
    case 0x9A:
        patch = 0x75;
        break;
    case 0x9B:
        patch = 0x76;
        break;
    case 0x9C:
        patch = 0x77;
        break;
    case 0x9D:
        patch = 0x78;
        break;
    case 0x9E:
        patch = 0x79;
        break;
    case 0xB3:
        patch = 0xA;
        break;
    case 0xB4:
        patch = 0xB;
        break;
    case 0xB5:
        patch = 0xC;
        break;
    case 0xB6:
        patch = 0xD;
        break;
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTriggerPlaying__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether an instance that has loaded a swap bank plays another trigger than the given one.
bool cWorldTriggerManager::SwapTriggerPlaying(int OtherThan)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true && m_aWorldTriggerInstances[i].m_iSwapBank != -1
            && m_aWorldTriggerInstances[i].GetAudioTrigger() != OtherThan) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", PlayingTriggerInstance__20cWorldTriggerManageriiP21cWorldTriggerInstance);
#ifdef SKIP_ASM
// Whether another instance than the skipped one is in use for the same object and volume.
bool cWorldTriggerManager::PlayingTriggerInstance(int ObjectRef, int VolNum, cWorldTriggerInstance* Inst)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].m_bInUse == true && &m_aWorldTriggerInstances[i] != Inst
            && m_aWorldTriggerInstances[i].m_iObjectRef == ObjectRef
            && m_aWorldTriggerInstances[i].m_iVolNum == VolNum) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", LoadChantBanks__20cWorldTriggerManagerPCc);
#ifdef SKIP_ASM
// Reads the chant bank file: the numbers of banks (COUNT) and, in GLOBAL, the names of each character's banks, which
// the file gives as MAC1, MAC2, ..., MOBY1, ... (descriptive name).
void cWorldTriggerManager::LoadChantBanks(const char* path)
{
    FileParser parser(path, 0x10);
    NumCharChantBanks = -1;
    NumGenChantBanks = -1;
    if (parser.FindSection("COUNT")) {
        while (!parser.IsEOF()) {
            parser.GetName();
            parser.AssignInt("CHARCHANTBANKS", &NumCharChantBanks);
            parser.AssignInt("GENCHANTBANKS", &NumGenChantBanks);
        }
    }
    if (parser.FindSection("GLOBAL")) {
        while (!parser.IsEOF()) {
            char* name = parser.GetName();
            for (int i = 0; i < 20; i++) {
                char key[16];
                char value[0x40];
                sprintf(key, "MAC%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[3][i], "%s", value);
                    break;
                }
                sprintf(key, "MOBY%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[4][i], value);
                    break;
                }
                sprintf(key, "ELISE%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[7][i], value);
                    break;
                }
                sprintf(key, "KAORI%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[1][i], value);
                    break;
                }
                sprintf(key, "JP%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[6][i], value);
                    break;
                }
                sprintf(key, "ZOE%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[5][i], value);
                    break;
                }
                sprintf(key, "LUTHER%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[2][i], value);
                    break;
                }
                sprintf(key, "EDDIE%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[0][i], value);
                    break;
                }
                sprintf(key, "BRODI%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[10][i], value);
                    break;
                }
                sprintf(key, "PSYMON%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[8][i], value);
                    break;
                }
                sprintf(key, "MARISOL%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[11][i], value);
                    break;
                }
                sprintf(key, "SEEIAH%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[9][i], value);
                    break;
                }
                sprintf(key, "GENERAL%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[12][i], value);
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", HasAfterCollisionTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether any of the object's four volume triggers waits for the object to be hit.
bool cWorldTriggerManager::HasAfterCollisionTrigger(int pInst)
{
    int triggers[4];
    GetAudioVolumeTriggers(D_00346F58, pInst, triggers[0], triggers[1], triggers[2], triggers[3]);
    if (AfterCollisionTrigger(triggers[0])) {
        return true;
    }
    if (AfterCollisionTrigger(triggers[1])) {
        return true;
    }
    if (AfterCollisionTrigger(triggers[2])) {
        return true;
    }
    return AfterCollisionTrigger(triggers[3]);
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", AfterCollisionTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether a trigger waits for its object to be hit: three triggers do.
int cWorldTriggerManager::AfterCollisionTrigger(int trigger)
{
    if (trigger == 0x1C || trigger == 0x10 || trigger == 0x39) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ObjectHit__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether an object has been hit. The last answer is cached.
bool cWorldTriggerManager::ObjectHit(int Inst)
{
    if (Inst == mLastHitObjectChecked) {
        return mLastHitObjectResult;
    }
    mLastHitObjectChecked = Inst;
    for (int i = mNumHitObjects - 1; i >= 0; i--) {
        if (mHitObjects[i] == Inst) {
            mLastHitObjectResult = true;
            return true;
        }
    }
    mLastHitObjectResult = false;
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", AddHitObject__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Remembers an object that has been hit (once; the list holds 200).
void cWorldTriggerManager::AddHitObject(int Inst)
{
    if (!ObjectHit(Inst)) {
        if (mNumHitObjects < 200) {
            mHitObjects[mNumHitObjects] = Inst;
            mNumHitObjects++;
        }
        mLastHitObjectChecked = -1;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Reset__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::Reset()
{
    StopAllTriggers();
    ResetStates();
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ResetStates__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::ResetStates()
{
    mNumHitObjects = 0;
    mLastHitObject = -1;
    mLastHitObjectChecked = -1;
    mLastHitObjectResult = false;
    Unknown4440 = 1;
    Unknown4444 = 1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether a trigger swaps a sound bank.
bool cWorldTriggerManager::SwapTrigger(int trigger)
{
    if ((trigger >= 0x4F && trigger <= 0x60) || (trigger >= 0x67 && trigger <= 0x93) ||
        (trigger >= 0x9F && trigger <= 0xB2) || (trigger >= 0xB7 && trigger <= 0xB9) || func_0022E3F0(trigger)) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_0022E3F0__20cWorldTriggerManageri);
#ifdef SKIP_ASM
bool cWorldTriggerManager::func_0022E3F0(int trigger)
{
    return trigger == 0x66;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", MonitorTriggers__20cWorldTriggerManagerbb);
#ifdef SKIP_ASM
void cWorldTriggerManager::MonitorTriggers(bool monitor, bool delayed)
{
    if (!monitor || !delayed) {
        mMonitorTriggers = monitor;
    } else {
        D_00343050->DelayMonitorTriggers();
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", _GLOBAL_$I$WORLDTRIGGERMANAGER_Init__Fv);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_0022E4A0__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0022E4A0(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
