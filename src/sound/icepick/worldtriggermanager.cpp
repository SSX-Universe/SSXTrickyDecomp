#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "ai/boarder.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"
#include "main/game.h"
#endif
#include "realmem.h"
#include <string.h>
#include <stdio.h>
#include "sound/fileparser.h"
#include "sound/sndplayopts.h"
#include "object/objunknown346488.h"
#include "sound/icepick/worldtrigger.h"

#include "sound/icepick/worldtriggermanager.h"

#ifdef SKIP_ASM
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
            gpBXAudio->CROWD_Open();
            gpBXAudio->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
            gpBXAudio->OPTS_VolControl(gpBXAudio->GetCurrAppliedVolumePtr(keVolumeControl_SFX));
            if (m_bPositional) {
                gpBXAudio->OPTS_Position(&m_vPosition);
                gpBXAudio->OPTS_ExternalVol(true);
                gpBXAudio->OPTS_CloseOnEnd(false);
            }
            gpBXAudio->OPTS_Viewport(m_iViewPort);
            m_iAudioHandle = gpBXAudio->CROWD_Play(patch);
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
            if (bank == SOUND_BANK_SWAP) {
                cBoarder* rider = cAppMan::TheAppMan->Game->getViewRider(m_iViewPort);
                if (rider != gpBXAudio->GetFocusRider(-1)) {
                    Reset();
                    return;
                }
                if (gWorldTriggerManager->SwapTriggerPlaying(m_eAudioTrigger)) {
                    Reset();
                    return;
                }
                if (m_iSwapBank == -1 && !FindSwapBank(m_eAudioTrigger, m_iSwapBank)) {
                    Reset();
                    return;
                }
                status = gpBXAudio->LoadAmbienceBank(m_iSwapBank);
            }
            if (!gWorldTriggerManager->AfterCollisionTrigger(m_eAudioTrigger) ||
                gWorldTriggerManager->ObjectHit(m_iObjectRef)) {
                if (bank != SOUND_BANK_SWAP || status == 1) {
                    gpBXAudio->SFX_Begin(bank, patch);
                    gpBXAudio->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
                    gpBXAudio->OPTS_VolControl(gpBXAudio->GetCurrAppliedVolumePtr(keVolumeControl_SFX));
                    if (m_bPositional) {
                        gpBXAudio->OPTS_Position(&m_vPosition);
                        gpBXAudio->OPTS_ExternalVol(true);
                        gpBXAudio->OPTS_CloseOnEnd(false);
                    }
                    m_iAudioHandle = gpBXAudio->SFX_End();
                }
            } else {
                Reset();
            }
        }
    } else if (m_bCrowdTrigger) {
        gpBXAudio->CROWD_SetVolume(m_iAudioHandle, static_cast<int>(m_fVolume * 127.0f));
    } else {
        cBankMonitorInstance* instance = gpBXAudio->BANKMONITOR_GetHandle(m_iAudioHandle, MONITOR_BANK);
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
        gpBXAudio->CROWD_Stop(m_iAudioHandle, 0.25f);
    } else {
        gpBXAudio->BANKMONITOR_StopHandle(m_iAudioHandle, 0.25f, MONITOR_BANK);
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
    return trigger >= AUDIO_TRIGGER_CROWD_0 && trigger <= AUDIO_TRIGGER_CROWD_2;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", FindSwapBank__21cWorldTriggerInstanceiRi);
#ifdef SKIP_ASM
// Starts loading the bank a swap trigger plays and gives its handle. AUDIO_TRIGGER_CHANT picks a random chant
// bank: the first riders' character has its own, the rest share the general ones.
bool cWorldTriggerInstance::FindSwapBank(int trigger, int& swapBank)
{
    char path[64];
    switch (trigger) {
    case AUDIO_TRIGGER_DYNKICKER1: strcpy(path, "|data\\audio\\Dynkicker1.bnk"); break;
    case AUDIO_TRIGGER_DYNKICKER2: strcpy(path, "|data\\audio\\Dynkicker2.bnk"); break;
    case AUDIO_TRIGGER_GO_GO1: strcpy(path, "|data\\audio\\GoGo1.bnk"); break;
    case AUDIO_TRIGGER_GO_GO2: strcpy(path, "|data\\audio\\GoGo2.bnk"); break;
    case AUDIO_TRIGGER_GRAVELPIT: strcpy(path, "|data\\audio\\Gravelpit.bnk"); break;
    case AUDIO_TRIGGER_HELICOPTER2: strcpy(path, "|data\\audio\\Helicopter2.bnk"); break;
    case AUDIO_TRIGGER_MEGAPLEXFAN: strcpy(path, "|data\\audio\\Megaplexfan.bnk"); break;
    case AUDIO_TRIGGER_MOVINGRAMP: strcpy(path, "|data\\audio\\Movingramp.bnk"); break;
    case AUDIO_TRIGGER_OCTOCAR1: strcpy(path, "|data\\audio\\Octocar1.bnk"); break;
    case AUDIO_TRIGGER_RIVER: strcpy(path, "|data\\audio\\River.bnk"); break;
    case AUDIO_TRIGGER_RIVER_SMALL: strcpy(path, "|data\\audio\\RiverSmall.bnk"); break;
    case AUDIO_TRIGGER_SNOWMACHINE: strcpy(path, "|data\\audio\\Snowmachine.bnk"); break;
    case AUDIO_TRIGGER_SNOWMACHINEMIST: strcpy(path, "|data\\audio\\Snowmachinemist.bnk"); break;
    case AUDIO_TRIGGER_SNOWCAT: strcpy(path, "|data\\audio\\Snowcat.bnk"); break;
    case AUDIO_TRIGGER_STEAM1: strcpy(path, "|data\\audio\\Steam1.bnk"); break;
    case AUDIO_TRIGGER_STEAM2: strcpy(path, "|data\\audio\\Steam2.bnk"); break;
    case AUDIO_TRIGGER_TRAFFIC_A:
        if (gWorldTriggerManager->FirstTrafficLoopA) {
            strcpy(path, "|data\\audio\\Trafficloop.bnk");
        } else {
            strcpy(path, "|data\\audio\\Traffic_Loop2.bnk");
        }
        break;
    case AUDIO_TRIGGER_TRUCKIDLE: strcpy(path, "|data\\audio\\Truckidle.bnk"); break;
    case AUDIO_TRIGGER_CHANT: {
        cBoarder* rider = cAppMan::TheAppMan->Game->getViewRider(m_iViewPort);
        int index;
        if (rider == gpBXAudio->GetFocusRider(-1)) {
            if (rider->RaceRanking < 2) {
                index = (gpBXAudio->SndRand() & 0x7FFF) * gWorldTriggerManager->NumCharChantBanks / 0x7FFF;
                if (index < gWorldTriggerManager->NumCharChantBanks) {
                    libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[rider->Entry->Rider][index]);
                } else {
                    return false;
                }
            } else if (rider->RaceRanking < 4) {
                if (static_cast<int>((gpBXAudio->SndRand() & 0x7FFF) * 101 / 0x7FFF) < 50) {
                    index = (gpBXAudio->SndRand() & 0x7FFF) * gWorldTriggerManager->NumCharChantBanks / 0x7FFF;
                    if (index < gWorldTriggerManager->NumCharChantBanks) {
                        libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[rider->Entry->Rider][index]);
                    } else {
                        return false;
                    }
                } else {
                    index = (gpBXAudio->SndRand() & 0x7FFF) * gWorldTriggerManager->NumGenChantBanks / 0x7FFF;
                    libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[GENERAL_CHANTS][index]);
                }
            } else {
                index = (gpBXAudio->SndRand() & 0x7FFF) * gWorldTriggerManager->NumGenChantBanks / 0x7FFF;
                libc__strcpy_newlib_(path, gWorldTriggerManager->ChantBank[GENERAL_CHANTS][index]);
            }
        } else {
            return false;
        }
        break;
    }
    case AUDIO_TRIGGER_BIRDS1: strcpy(path, "|data\\audio\\Birds1.bnk"); break;
    case AUDIO_TRIGGER_COWBELL: strcpy(path, "|data\\audio\\Cowbell.bnk"); break;
    case AUDIO_TRIGGER_COWBELLS_WOO: strcpy(path, "|data\\audio\\CowbellsWoo.bnk"); break;
    case AUDIO_TRIGGER_DOG1: strcpy(path, "|data\\audio\\Dog1.bnk"); break;
    case AUDIO_TRIGGER_TUNNEL1: strcpy(path, "|data\\audio\\Tunnel1.bnk"); break;
    case AUDIO_TRIGGER_WOO1: strcpy(path, "|data\\audio\\Woo1.bnk"); break;
    case AUDIO_TRIGGER_WOO2: strcpy(path, "|data\\audio\\Woo2.bnk"); break;
    case AUDIO_TRIGGER_BIRD_CROWS: strcpy(path, "|data\\audio\\Bird_Crows.bnk"); break;
    case AUDIO_TRIGGER_BIRD_EAGLE: strcpy(path, "|data\\audio\\Bird_Eagle.bnk"); break;
    case AUDIO_TRIGGER_BIRD_FLAP: strcpy(path, "|data\\audio\\Bird_Flap.bnk"); break;
    case AUDIO_TRIGGER_BIRD_OWL: strcpy(path, "|data\\audio\\Bird_Owl.bnk"); break;
    case AUDIO_TRIGGER_BIRD_WOODPECKER: strcpy(path, "|data\\audio\\Bird_Woodpecker.bnk"); break;
    case AUDIO_TRIGGER_COYOTE: strcpy(path, "|data\\audio\\Coyote.bnk"); break;
    case AUDIO_TRIGGER_WIND1: strcpy(path, "|data\\audio\\Wind1.bnk"); break;
    case AUDIO_TRIGGER_WIND2: strcpy(path, "|data\\audio\\Wind2.bnk"); break;
    case AUDIO_TRIGGER_WOLF: strcpy(path, "|data\\audio\\Wolf.bnk"); break;
    case AUDIO_TRIGGER_PLANE_FAR: strcpy(path, "|data\\audio\\Plane_Far.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_SUMMER: strcpy(path, "|data\\audio\\Birds_Summer.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_VULTURE: strcpy(path, "|data\\audio\\Birds_Vulture.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_TROPICAL: strcpy(path, "|data\\audio\\Birds_Tropical.bnk"); break;
    case AUDIO_TRIGGER_BOAT: strcpy(path, "|data\\audio\\Boat.bnk"); break;
    case AUDIO_TRIGGER_TV1: strcpy(path, "|data\\audio\\TV1.bnk"); break;
    case AUDIO_TRIGGER_TV2: strcpy(path, "|data\\audio\\TV2.bnk"); break;
    case AUDIO_TRIGGER_TV3: strcpy(path, "|data\\audio\\TV3.bnk"); break;
    case AUDIO_TRIGGER_TV4: strcpy(path, "|data\\audio\\TV4.bnk"); break;
    case AUDIO_TRIGGER_DOG2: strcpy(path, "|data\\audio\\Dog2.bnk"); break;
    case AUDIO_TRIGGER_PARKADE: strcpy(path, "|data\\audio\\Parkade.bnk"); break;
    case AUDIO_TRIGGER_MINE_SHAFT: strcpy(path, "|data\\audio\\MineShaft.bnk"); break;
    case AUDIO_TRIGGER_RATTLE_SNAKE: strcpy(path, "|data\\audio\\RattleSnake.bnk"); break;
    case AUDIO_TRIGGER_SEAGULLS1: strcpy(path, "|data\\audio\\Seagulls1.bnk"); break;
    case AUDIO_TRIGGER_SEAGULLS2: strcpy(path, "|data\\audio\\Seagulls2.bnk"); break;
    case AUDIO_TRIGGER_TRAFFIC_B:
        if (gWorldTriggerManager->FirstTrafficLoopB) {
            strcpy(path, "|data\\audio\\Trafficloop.bnk");
        } else {
            strcpy(path, "|data\\audio\\Traffic_Loop2.bnk");
        }
        break;
    case AUDIO_TRIGGER_PENGUINS: strcpy(path, "|data\\audio\\Penguins.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_NIGHTINGALE: strcpy(path, "|data\\audio\\Birds_Nightingale.bnk"); break;
    case AUDIO_TRIGGER_DOG3: strcpy(path, "|data\\audio\\Dog3.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_HAWK: strcpy(path, "|data\\audio\\Birds_Hawk.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_LARK: strcpy(path, "|data\\audio\\Birds_Lark.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_PIGEON: strcpy(path, "|data\\audio\\Birds_Pigeon.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_FALCON: strcpy(path, "|data\\audio\\Birds_Falcon.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_WOODPECKER2: strcpy(path, "|data\\audio\\Birds_Woodpecker2.bnk"); break;
    case AUDIO_TRIGGER_BIRDS_SPARROW: strcpy(path, "|data\\audio\\Birds_Sparrow.bnk"); break;
    case AUDIO_TRIGGER_BIRD_CROWS2: strcpy(path, "|data\\audio\\Bird_Crows2.bnk"); break;
    case AUDIO_TRIGGER_BIRD_CROWS3: strcpy(path, "|data\\audio\\Bird_Crows3.bnk"); break;
    case AUDIO_TRIGGER_BIRD_EAGLE2: strcpy(path, "|data\\audio\\Bird_Eagle2.bnk"); break;
    case AUDIO_TRIGGER_BIRD_EAGLE3: strcpy(path, "|data\\audio\\Bird_Eagle3.bnk"); break;
    case AUDIO_TRIGGER_SKY_TRAIN_OUTDOORS: strcpy(path, "|data\\audio\\SkyTrain_Outdoors.bnk"); break;
    case AUDIO_TRIGGER_SKY_TRAIN_STATION: strcpy(path, "|data\\audio\\SkyTrainStation.bnk"); break;
    case AUDIO_TRIGGER_MALL: strcpy(path, "|data\\audio\\Mall.bnk"); break;
    case AUDIO_TRIGGER_SEWER: strcpy(path, "|data\\audio\\Sewer.bnk"); break;
    case AUDIO_TRIGGER_OFFICE: strcpy(path, "|data\\audio\\Office.bnk"); break;
    case AUDIO_TRIGGER_PORT: strcpy(path, "|data\\audio\\Port.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_1: strcpy(path, "|data\\audio\\Alleyway_1.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_2: strcpy(path, "|data\\audio\\Alleyway_2.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_3: strcpy(path, "|data\\audio\\Alleyway_3.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_4: strcpy(path, "|data\\audio\\Alleyway_4.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_5: strcpy(path, "|data\\audio\\Alleyway_5.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_6: strcpy(path, "|data\\audio\\Alleyway_6.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_7: strcpy(path, "|data\\audio\\Alleyway_7.bnk"); break;
    case AUDIO_TRIGGER_ALLEYWAY_8: strcpy(path, "|data\\audio\\Alleyway_8.bnk"); break;
    case AUDIO_TRIGGER_ELECTRIC_ROOF: strcpy(path, "|data\\audio\\ElectricRoof.bnk"); break;
    case AUDIO_TRIGGER_ELECTRIC_ROOF2: strcpy(path, "|data\\audio\\ElectricRoof2.bnk"); break;
    case AUDIO_TRIGGER_MAGNETIC_TURBO_DONUT: strcpy(path, "|data\\audio\\Magnetic_Turbo_Donut.bnk"); break;
    case AUDIO_TRIGGER_SUPER_CONDUCTING_COLLIDER: strcpy(path, "|data\\audio\\Super_Conducting_Collider.bnk"); break;
    case AUDIO_TRIGGER_COP_CAR: strcpy(path, "|data\\audio\\CopCar.bnk"); break;
    case AUDIO_TRIGGER_WATERFALL: strcpy(path, "|data\\audio\\Waterfall.bnk"); break;
    case AUDIO_TRIGGER_CONSTRUCTION1: strcpy(path, "|data\\audio\\Construction1.bnk"); break;
    case AUDIO_TRIGGER_CONSTRUCTION2: strcpy(path, "|data\\audio\\Construction2.bnk"); break;
    case AUDIO_TRIGGER_UFO: strcpy(path, "|data\\audio\\UFO.bnk"); break;
    default:
        swapBank = -1;
        return false;
    }
    swapBank = gpBXAudio->FindBank(path);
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
    FirstTrafficLoopA = 1;
    FirstTrafficLoopB = 1;
    m_aWorldTriggerInstances = new ("m_aWorldTriggerInstances", 0) cWorldTriggerInstance[NUM_WORLD_TRIGGERS];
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
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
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
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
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
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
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
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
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
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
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
        gpBXAudio->SFX_Begin(bank, patch);
        gpBXAudio->OPTS_Vol(Vol);
        gpBXAudio->OPTS_VolControl(gpBXAudio->GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        if (Rider) {
            gpBXAudio->OPTS_Position(&Rider->Position);
            gpBXAudio->OPTS_Viewport(gpBXAudio->GetClosestCamera(Rider));
            gpBXAudio->mPosStatic[gpBXAudio->mInst] = 1;
        }
        return gpBXAudio->SFX_End();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", TriggerToPatch__20cWorldTriggerManageriRiT2i);
#ifdef SKIP_ASM
// Gives the bank and the patch a trigger plays: swap triggers and crowd sounds have a bank of their own, the others
// play a patch of the track's bank. viewport is not used.
bool cWorldTriggerManager::TriggerToPatch(int trigger, int& bank, int& patch, int viewport)
{
    if (SwapTrigger(trigger)) {
        bank = SOUND_BANK_SWAP;
        patch = 0;
        return true;
    }
    bank = SOUND_BANK_TRACK;
    // Of the triggers that are numbers here, 19, 25, 44, 45, 46, 51 and 77 are on objects of many kinds and 68 is on a
    // single floodlight. No course uses the others.
    switch (trigger) {
    case 2: patch = 34; break;
    case 3: patch = 2; break;
    case AUDIO_TRIGGER_WOOD_POLE: patch = 48; break;
    case AUDIO_TRIGGER_DIRECTION_SIGN: patch = 1; break;
    case AUDIO_TRIGGER_ROCK: patch = 32; break;
    case AUDIO_TRIGGER_TREE_LEAVES: patch = 50; break;
    case AUDIO_TRIGGER_BUILDING: patch = 41; break;
    case 9: patch = 48; break;
    case AUDIO_TRIGGER_PINBALL_BUMPER: patch = 49; break;
    case AUDIO_TRIGGER_CAR: patch = 33; break;
    case AUDIO_TRIGGER_TREE_BRANCHES: patch = 51; break;
    case AUDIO_TRIGGER_SNOW_GHOST: patch = 53; break;
    case 14: patch = 54; break;
    case 15: patch = 51; break;
    case AUDIO_TRIGGER_CAR_AFTER_HIT: patch = 35; break;
    case 17: patch = 37; break;
    case AUDIO_TRIGGER_FENCE: patch = 19; break;
    case 19: patch = 40; break;
    case AUDIO_TRIGGER_CONVEYOR: patch = 53; break;
    case 21: patch = 53; break;
    case 22: patch = 52; break;
    case AUDIO_TRIGGER_LIGHT: patch = 22; break;
    case 24: patch = 24; break;
    case 25: patch = 18; break;
    case AUDIO_TRIGGER_BALLOON_ANIMAL: patch = 83; break;
    case 27: patch = 70; break;
    case AUDIO_TRIGGER_HYDRANT_AFTER_HIT: patch = 24; break;
    case 29: patch = 81; break;
    case AUDIO_TRIGGER_FLAG: patch = 3; break;
    case AUDIO_TRIGGER_METAL_RAIL: patch = 16; break;
    case 32: patch = 82; break;
    case AUDIO_TRIGGER_PINBALL_FLIPPER: patch = 50; break;
    case AUDIO_TRIGGER_BREAKING_WALL: patch = 25; break;
    case 35: patch = 58; break;
    case AUDIO_TRIGGER_ICICLE: patch = 79; break;
    case AUDIO_TRIGGER_ICE_ROCK: patch = 50; break;
    case AUDIO_TRIGGER_IRIS_BUTTON: patch = 97; break;
    case AUDIO_TRIGGER_CRASH_BAG: patch = 17; break;
    case AUDIO_TRIGGER_GREEN_SIGN: patch = 23; break;
    case 41: patch = 96; break;
    case 42: patch = 97; break;
    case AUDIO_TRIGGER_CONVEYOR_BOOST: patch = 51; break;
    case 44: patch = 21; break;
    case 45: patch = 20; break;
    case 46: patch = 22; break;
    case 47: patch = 45; break;
    case 48: patch = 48; break;
    case 49: patch = 49; break;
    case 50: patch = 42; break;
    case 51: patch = 56; break;
    case AUDIO_TRIGGER_PENGUIN_HIT: patch = 51; break;
    case 53: patch = 54; break;
    case 54: patch = 96; break;
    case 55: patch = 19; break;
    case AUDIO_TRIGGER_GLASS_WALL: patch = 71; break;
    case AUDIO_TRIGGER_POLICE_CAR_AFTER_HIT: patch = 36; break;
    case AUDIO_TRIGGER_PYLON: patch = 0; break;
    case 59: patch = 43; break;
    case 60: patch = 33; break;
    case 61: patch = 35; break;
    case AUDIO_TRIGGER_BLUE_ICE_ROCK: patch = 33; break;
    case AUDIO_TRIGGER_GLASS_PANE: patch = 64; break;
    case AUDIO_TRIGGER_SPEAKER: patch = 23; break;
    case AUDIO_TRIGGER_SPINNER: patch = 55; break;
    case AUDIO_TRIGGER_WATER: patch = 65; break;
    case 67: patch = 112; break;
    case 68: patch = 38; break;
    case 69: patch = 96; break;
    case 70: patch = 1; break;
    case 71: patch = 34; break;
    case AUDIO_TRIGGER_TREE_TRUNK: patch = 49; break;
    case 73: patch = 49; break;
    case AUDIO_TRIGGER_TREE_BACKDROP: patch = 52; break;
    case 75: patch = 52; break;
    case 76: patch = 57; break;
    case 77: patch = 54; break;
    case AUDIO_TRIGGER_WOOD_PLANKS: patch = 53; break;
    case AUDIO_TRIGGER_CROWD_0:
        bank = SOUND_BANK_CROWD;
        patch = 0;
        break;
    case AUDIO_TRIGGER_CROWD_1:
        bank = SOUND_BANK_CROWD;
        patch = 1;
        break;
    case AUDIO_TRIGGER_CROWD_2:
        bank = SOUND_BANK_CROWD;
        patch = 2;
        break;
    case 148: patch = 6; break;
    case AUDIO_TRIGGER_CHUTE_RING: patch = 7; break;
    case 150: patch = 8; break;
    case AUDIO_TRIGGER_EXHAUST_FAN: patch = 9; break;
    case AUDIO_TRIGGER_GARBAGE_CAN: patch = 115; break;
    case AUDIO_TRIGGER_NEWS_BOX: patch = 116; break;
    case AUDIO_TRIGGER_SHOP_SIGN: patch = 117; break;
    case AUDIO_TRIGGER_DUMPSTER: patch = 118; break;
    case 156: patch = 119; break;
    case 157: patch = 120; break;
    case AUDIO_TRIGGER_AIR_VENT: patch = 121; break;
    case AUDIO_TRIGGER_BUMPER_BUTTON: patch = 10; break;
    case AUDIO_TRIGGER_FLIPPER_BUTTON: patch = 11; break;
    case AUDIO_TRIGGER_ENTRANCE_OR_FAN_BUTTON: patch = 12; break;
    case 182: patch = 13; break;
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTriggerPlaying__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether an instance that has loaded a swap bank plays another trigger than the given one.
bool cWorldTriggerManager::SwapTriggerPlaying(int OtherThan)
{
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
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
    for (int i = 0; i < NUM_WORLD_TRIGGERS; i++) {
        if (m_aWorldTriggerInstances[i].m_bInUse == true && &m_aWorldTriggerInstances[i] != Inst
            && m_aWorldTriggerInstances[i].m_iObjectRef == ObjectRef
            && m_aWorldTriggerInstances[i].m_iVolNum == VolNum) {
            return true;
        }
    }
    return false;
}
#endif

// Descriptive name: takes the file's line if its key is the given one with the number of bank i.
#define READ_CHANT_BANK(keyFormat, singer) \
    sprintf(key, keyFormat, i + 1); \
    if (stricmp_(name, key) == 0) { \
        parser.AssignString(name, value); \
        sprintf(ChantBank[singer][i], value); \
        break; \
    }

INCLUDE_ASM("sound/icepick/worldtriggermanager", LoadChantBanks__20cWorldTriggerManagerPCc);
#ifdef SKIP_ASM
// Reads the chant bank file: the numbers of banks (COUNT) and, in GLOBAL, the names of each character's banks, which
// the file gives as MAC1, MAC2, ..., MOBY1, ...
void cWorldTriggerManager::LoadChantBanks(const char* path)
{
    FileParser parser(path, MEMF_FROMTOP);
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
            for (int i = 0; i < MAX_CHANT_BANKS; i++) {
                char key[16];
                char value[64];
                sprintf(key, "MAC%d", i + 1);
                if (stricmp_(name, key) == 0) {
                    parser.AssignString(name, value);
                    sprintf(ChantBank[RIDER_MAC][i], "%s", value);
                    break;
                }
                READ_CHANT_BANK("MOBY%d", RIDER_MOBY);
                READ_CHANT_BANK("ELISE%d", RIDER_ELISE);
                READ_CHANT_BANK("KAORI%d", RIDER_KAORI);
                READ_CHANT_BANK("JP%d", RIDER_JP);
                READ_CHANT_BANK("ZOE%d", RIDER_ZOE);
                READ_CHANT_BANK("LUTHER%d", RIDER_LUTHER);
                READ_CHANT_BANK("EDDIE%d", RIDER_EDDIE);
                READ_CHANT_BANK("BRODI%d", RIDER_BRODI);
                READ_CHANT_BANK("PSYMON%d", RIDER_PSYMON);
                READ_CHANT_BANK("MARISOL%d", RIDER_MARISOL);
                READ_CHANT_BANK("SEEIAH%d", RIDER_SEEIAH);
                READ_CHANT_BANK("GENERAL%d", GENERAL_CHANTS);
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
    GetAudioVolumeTriggers(gCourseData.WorldSound, pInst, triggers[0], triggers[1], triggers[2], triggers[3]);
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
    if (trigger == AUDIO_TRIGGER_HYDRANT_AFTER_HIT || trigger == AUDIO_TRIGGER_CAR_AFTER_HIT ||
        trigger == AUDIO_TRIGGER_POLICE_CAR_AFTER_HIT) {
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
        if (mNumHitObjects < MAX_HIT_OBJECTS) {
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
    FirstTrafficLoopA = 1;
    FirstTrafficLoopB = 1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether a trigger swaps a sound bank.
bool cWorldTriggerManager::SwapTrigger(int trigger)
{
    if ((trigger >= AUDIO_TRIGGER_DYNKICKER1 && trigger <= AUDIO_TRIGGER_TRUCKIDLE) ||
        (trigger >= AUDIO_TRIGGER_BIRDS1 && trigger <= AUDIO_TRIGGER_BIRD_EAGLE3) ||
        (trigger >= AUDIO_TRIGGER_SKY_TRAIN_OUTDOORS && trigger <= AUDIO_TRIGGER_WATERFALL) ||
        (trigger >= AUDIO_TRIGGER_CONSTRUCTION1 && trigger <= AUDIO_TRIGGER_UFO) || ChantTrigger(trigger)) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ChantTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
bool cWorldTriggerManager::ChantTrigger(int trigger)
{
    return trigger == AUDIO_TRIGGER_CHANT;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", MonitorTriggers__20cWorldTriggerManagerbb);
#ifdef SKIP_ASM
void cWorldTriggerManager::MonitorTriggers(bool monitor, bool delayed)
{
    if (!monitor || !delayed) {
        mMonitorTriggers = monitor;
    } else {
        gpBXAudio->DelayMonitorTriggers();
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", _GLOBAL_$I$WORLDTRIGGERMANAGER_Init__Fv);

INCLUDE_ASM("sound/icepick/worldtriggermanager", func_0022E4A0__FPv);

// The unit's .data, at the end of the file (doc/data_sections.md).
cWorldTriggerManager* gWorldTriggerManager = 0;
