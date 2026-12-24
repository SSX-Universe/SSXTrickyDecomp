// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/textids.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ui/resultsoverlay.h"
#include "ui/replayoverlay.h"
#include "ai/aimanager.h"
#include "ai/boarderhandler.h"
#include "camera/camera.h"
#include "sound/bankmanager.h"
#include "main/game.h"
#include "render/ps2graphicsman.h"
#include "main/memcard.h"
#include "sound/soundsys.h"
#endif

#ifdef SKIP_ASM
#include "camera/camcontrol.h"
#include "input/input.h"
#include "input/padcache.h"
#include "math/eamath.h"
#include "main/gamedata.h"
#include "sound/bxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "stdio.h"
#include "ui/overlayman_callees.h"
#include "ai/player.h"
#include "camera/bxcamera.h"
#include "replay/replay.h"
#include "ui/textblock.h"
#include "render/font.h"
#include "render/2drender.h"
// The interface defaults this file's static initialiser sets up (0x001F04B8); the colours come first in retail.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Descriptive name: The pictures of the replay's help and where they go.
extern tButtonListPicture kReplayHelpPictures[13];
// Descriptive name: The texts of the replay's help and where they go.
extern tButtonListText kReplayHelpTexts[18];
#endif

INCLUDE_ASM("ui/replayoverlay", __21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::cReplayControlOverlay()
{
    copyText(Unknown3F0, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVReplayTitle));
    MessageFont = cAppMan::TheAppMan->MenuFont;
    Unknown34C = cAppMan::TheAppMan->TitleFont;
    tRect extent;
    MessageFont->textExtent(Unknown3F0, &extent, 1.0f);
    Unknown370 = extent.W;
    Unknown374 = MessageFont->MaxCharHeight;
    ViewStart = 0;
    Player = -1;
    Unknown488 = 1;
    Unknown48C = 1;
    RepeatFrames = 0;
    RepeatButton = 0;
    MarkStartTick = 0;
    Unknown470 = 0;
    PanelMoving = false;
    MessageAlpha = 0.0f;
    Unknown47C = 0;
    MessageText = 0;
    Unknown4A8 = false;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::~cReplayControlOverlay()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateOverlay__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::updateOverlay()
{
    if (!gOverlayInputPad) {
        return;
    }
    slidePanel();
    if (MessageAlpha > 0.0f) {
        if (Unknown47C > 0) {
            Unknown47C--;
        } else {
            MessageAlpha -= 0.016f;
            if (MessageAlpha < 0.0f) {
                MessageAlpha = 0.0f;
            }
        }
    }
    if (Unknown474) {
        if (Unknown474 < 0) {
            Unknown474 += 5;
            if (Unknown474 > 0) {
                Unknown474 = 0;
            }
        } else {
            Unknown474 -= 5;
            if (Unknown474 < 0) {
                Unknown474 = 0;
            }
        }
    }
    if (Unknown49C) {
        return;
    }
    Unknown470++;
    if (Unknown470 > 60) {
        Unknown470 = 0;
    }
    if (cAppMan::TheAppMan->Game->Replay->isPlaybackStart()) {
        return;
    }
    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
        Marking = false;
    }
    if (cAppMan::TheAppMan->Game->Replay->isInstantPlayback()) {
        return;
    }
    int command = kReplayCmd_None;
    int pressed = gOverlayInputPad->Buttons & ~gOverlayInputPad->LastButtons;
    int held = gOverlayInputPad->Buttons;
    int repeat = RepeatFrames;
    RepeatFrames = 0;
    if (RepeatButton) {
        pressed &= RepeatButton | 0x1E00200;
        held &= RepeatButton | 0x1E00200;
    }
    if (!(held & RepeatButton)) {
        repeat = 0;
    }
    RepeatButton = 0;
    if (pressed & 1) {
        if (Unknown488 < Unknown48C) {
            gpBXAudio->PlayReplayPanelMove();
            PanelMoving = true;
            Unknown488++;
        }
    } else if (pressed & 2) {
        if (Unknown488 > 0) {
            gpBXAudio->PlayReplayPanelMove();
            PanelMoving = true;
            Unknown488--;
        }
    }
    if (held & 0x200000) {
        if (getReplayCameraMode() == 8) {
            if (held & 0x200) {
                moveReplayCamera(6, 1.0f);
            } else {
                moveReplayCamera(2, 1.0f);
            }
        }
    } else if (held & 0x400000) {
        if (getReplayCameraMode() == 8) {
            if (held & 0x200) {
                moveReplayCamera(7, 1.0f);
            } else {
                moveReplayCamera(3, 1.0f);
            }
        }
    } else if (held & 0x1000000) {
        if (getReplayCameraMode() == 8) {
            if (held & 0x200) {
                moveReplayCamera(8, 1.0f);
            } else {
                moveReplayCamera(0, 1.0f);
            }
        }
    } else if (held & 0x800000) {
        if (getReplayCameraMode() == 8) {
            if (held & 0x200) {
                moveReplayCamera(9, 1.0f);
            } else {
                moveReplayCamera(1, 1.0f);
            }
        }
    } else {
        int frameStep = held & 0x200;
        if (frameStep && (pressed & 0x1000)) {
            gpBXAudio->ClearAndPurge(0);
            cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
            if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                if (cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                    playMoveSound();
                    command = kReplayCmd_FirstFrame;
                }
            } else {
                playMoveSound();
                command = kReplayCmd_Pause;
            }
        } else if (frameStep && (pressed & 0x2000)) {
            gpBXAudio->ClearAndPurge(0);
            cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
            if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                if (!cAppMan::TheAppMan->Game->Replay->isEndOfPlayback() &&
                    cAppMan::TheAppMan->Game->Replay->PlaybackTick != cAppMan::TheAppMan->Game->Replay->RecordTick) {
                    playMoveSound();
                    command = kReplayCmd_LastFrame;
                }
            } else {
                playMoveSound();
                command = kReplayCmd_Pause;
            }
        } else if (!frameStep || (held & 0x2000)) {
            if ((pressed & 0x1000) || (held & 0x1000)) {
                RepeatButton = 0x1000;
                if (repeat && repeat < 15) {
                    RepeatFrames = ++repeat;
                } else {
                    repeat = 0;
                }
                if (!repeat) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                            gpBXAudio->ClearAndPurge(0);
                            if (pressed & 0x1000) {
                                playMoveSound();
                            }
                            command = kReplayCmd_PrevFrame;
                            RepeatFrames = 1;
                        }
                    } else {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                        RepeatButton = 0;
                    }
                }
            } else if ((pressed & 0x2000) || (held & 0x2000)) {
                RepeatButton = 0x2000;
                if (repeat && repeat < 15) {
                    RepeatFrames = ++repeat;
                } else {
                    repeat = 0;
                }
                if (!repeat) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (cAppMan::TheAppMan->Game->Replay->PlaybackTick !=
                            cAppMan::TheAppMan->Game->Replay->RecordTick) {
                            gpBXAudio->ClearAndPurge(0);
                            if (pressed & 0x2000) {
                                playMoveSound();
                            }
                            command = kReplayCmd_NextFrame;
                            RepeatFrames = 1;
                        }
                    } else {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                        RepeatButton = 0;
                    }
                }
            } else if ((pressed & 0x400) || (held & 0x400)) {
                if (Unknown4A8 && !cAppMan::TheAppMan->Game->Replay->isEndOfPlayback()) {
                    if (!repeat || repeat >= 15) {
                        if (pressed & 0x400) {
                            playMoveSound();
                        }
                        command = kReplayCmd_Step;
                    }
                    RepeatButton = 0x400;
                    RepeatFrames = ++repeat;
                }
            } else if (pressed & 0x20) {
                if (Unknown4A8) {
                    cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (!cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                            playMoveSound();
                            showMessage(kOVDeleteFirstCamera);
                        } else if (
                            cAppMan::TheAppMan->Game->Replay->removeCameraCut(
                            cAppMan::TheAppMan->Game->Replay->PlaybackTick)) {
                            playMoveSound();
                            showMessage(kOVCameraDeleted);
                        }
                    } else {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                    }
                }
            } else if (pressed & 0x40) {
                if (Unknown4A8) {
                    cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (!cAppMan::TheAppMan->Game->Replay->isEndOfPlayback()) {
                            int result = cAppMan::TheAppMan->Game->Replay->canAddHighlight();
                            if (result == 1) {
                                playMoveSound();
                                command = kReplayCmd_RecordHighlight;
                                Marking = result;
                                MarkStartTick = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
                            } else if (!cAppMan::TheAppMan->Game->Replay->canAddHighlight()) {
                                playMoveSound();
                                showMessage(kOVHighlightsFull);
                            }
                        }
                    } else {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                    }
                }
            } else if (pressed & 0x10) {
                if (Unknown4A8) {
                    cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (cAppMan::TheAppMan->Game->Replay->removeHighlight()) {
                            playMoveSound();
                            showMessage(kOVHighLightDeleted);
                        }
                    } else {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                    }
                }
            } else if (pressed & 0x800) {
                if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                    if (!cAppMan::TheAppMan->Game->Replay->isEndOfPlayback()) {
                        command = kReplayCmd_PlayPause;
                        playMoveSound();
                        cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    }
                } else {
                    command = kReplayCmd_Pause;
                    playMoveSound();
                    cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                }
            } else if (pressed & 0x80) {
                // nothing
            } else if (pressed & 0x100) {
                playMoveSound();
                gpBXAudio->PlayReplayCameraChange();
                nextReplayCamera(1);
                if (!Unknown4A8 && getReplayCameraMode() == 8) {
                    nextReplayCamera(1);
                }
                cAppMan::TheAppMan->Game->Replay->updateCameraCut(
                    cAppMan::TheAppMan->Game->Replay->PlaybackTick);
            } else if (pressed & 0xC) {
                if (cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated >= 2) {
                    playMoveSound();
                    cAppMan::TheAppMan->Game->Replay->applyCamera();
                    if (pressed & 4) {
                        moveReplayCamera(4, 1.0f);
                    } else {
                        moveReplayCamera(5, 1.0f);
                    }
                    gWorldTriggerManager->Update();
                    gpBXAudio->UpdateCrowdAnticipation(cAppMan::TheAppMan->Game->CurrentView);
                    cAppMan::TheAppMan->Game->Replay->updateCameraCut(
                        cAppMan::TheAppMan->Game->Replay->PlaybackTick);
                }
            } else if (pressed & 0x100000) {
                if (Unknown4A8) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        Unknown430.clear();
                        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
                            Unknown430.add(SaveInfo.Highlights[i]);
                        }
                        if (Unknown430.count() > 0) {
                            if (Unknown430.seekPrev(cAppMan::TheAppMan->Game->Replay->PlaybackTick)) {
                                playMoveSound();
                                command = kReplayCmd_PrevHighlight;
                                Unknown430.seekPrev(cAppMan::TheAppMan->Game->Replay->PlaybackTick);
                                cAppMan::TheAppMan->Game->Replay->setPlaylist(&Unknown430);
                            }
                        } else {
                            cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                        }
                    } else {
                        command = kReplayCmd_Pause;
                        playMoveSound();
                        cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    }
                }
            } else if (pressed & 0x80000) {
                if (Unknown4A8) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        Unknown430.clear();
                        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
                            Unknown430.add(SaveInfo.Highlights[i]);
                        }
                        if (Unknown430.count() > 0) {
                            if (Unknown430.seekNext(cAppMan::TheAppMan->Game->Replay->PlaybackTick)) {
                                playMoveSound();
                                command = kReplayCmd_NextHighlight;
                                cAppMan::TheAppMan->Game->Replay->setPlaylist(&Unknown430);
                            }
                        } else {
                            cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                        }
                    } else {
                        command = kReplayCmd_Pause;
                        playMoveSound();
                        cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    }
                }
            } else if (pressed & 0x20000) {
                if (Unknown4A8) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        Unknown430.clear();
                        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
                            cHighlight* slot = SaveInfo.Highlights[i];
                            int end = slot->Frame->FrameStartTick + slot->Length;
                            int tick = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
                            if (end >= tick) {
                                Unknown430.add(slot);
                            }
                        }
                        if (Unknown430.count() > 0) {
                            playMoveSound();
                            command = kReplayCmd_PlayPause;
                            Unknown430.setCurrent(0);
                            cAppMan::TheAppMan->Game->Replay->setPlaylist(&Unknown430);
                        }
                    } else {
                        command = kReplayCmd_Pause;
                        playMoveSound();
                        cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    }
                }
            } else if (pressed & 0x40000) {
                if (Unknown4A8 && Unknown430.count() > 0) {
                    cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    if (!cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                    }
                }
            } else if (pressed & 0x8000) {
                if (Unknown4A8) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (cAppMan::TheAppMan->Game->Replay->hasCameraRoom()) {
                            if (cAppMan::TheAppMan->Game->Replay->addCameraCut(
                                cAppMan::TheAppMan->Game->Replay->PlaybackTick)) {
                                playMoveSound();
                                showMessage(kOVCameraAdded);
                            }
                        } else {
                            playMoveSound();
                            showMessage(kOVCamerasFull);
                        }
                    } else {
                        command = kReplayCmd_Pause;
                    }
                }
            }
        }
    }
    if ((held & 0x1E00000) && Unknown4A8 && getReplayCameraMode() == 8) {
        cAppMan::TheAppMan->Game->Replay->updateCameraCut(
            cAppMan::TheAppMan->Game->Replay->PlaybackTick);
    }
    if (command == 0) {
        if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
            gpBXAudio->PauseAudio();
        }
    } else if (command == 6) {
        gpBXAudio->ResumeAudio();
    } else {
        gpBXAudio->PauseAudio();
    }
    if (command) {
        cAppMan::TheAppMan->Game->Replay->Cmd = command;
    }
    cAppMan::TheAppMan->Game->Replay->fillSaveInfo(&SaveInfo);
    if (SaveInfo.Length > 0 && SaveInfo.Length < 1800) {
        ViewTicks = SaveInfo.Length;
        Unknown468 = 1;
    } else {
        ViewTicks = 1800;
        Unknown468 = ViewTicks / 10;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive names: numPlayers is the number of players, and findPadPlayer sets the overlay's player to the one whose
// pad the menus read, or leaves it alone when there is none. Written in place, the two onShow are at 94.5% and
// 93.1%; with these they match.
inline int numPlayers()
{
    return cAppMan::TheAppMan->getGame()->AI->NumberOfPlayersAllocated;
}

inline void findPadPlayer(cReplayControlOverlay* overlay)
{
    for (int i = 0; i < numPlayers(); i++) {
        if (cAppMan::TheAppMan->Game->AI->Players[i]->Input->Pad ==
            gOverlayInputPad) {
            overlay->Player = i;
            return;
        }
    }
}

inline void findPadPlayer(cReplayOverlay* overlay)
{
    for (int i = 0; i < numPlayers(); i++) {
        if (cAppMan::TheAppMan->Game->AI->Players[i]->Input->Pad ==
            gOverlayInputPad) {
            overlay->Player = i;
            return;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onShow__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::onShow(int arg)
{
    Player = 0;
    Unknown4A8 = gGameData.Options.Settings.FullReplayControls == 1;
    findPadPlayer(this);
    int player = Player;
    if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
        cAppMan::TheAppMan->Game->Replay->Player = player;
    }
    cAppMan::TheAppMan->Game->Replay->applyCamera();
    Player = cAppMan::TheAppMan->Game->Replay->Player;
    cAppMan::TheAppMan->Game->Replay->fillSaveInfo(&SaveInfo);
    cAppMan::TheAppMan->Game->Replay->Cmd = kReplayCmd_FirstFrame;
    if (Unknown4A8) {
        Unknown354 = 360.0f;
        Unknown358 = 105.0f;
        Unknown48C = 2;
        Unknown488 = 1;
    } else {
        Unknown358 = Unknown354 = 360.0f;
        Unknown48C = 1;
        Unknown488 = 0;
    }
    Unknown360 = 640.0f;
    PanelLeft = 0.0f;
    Unknown364 = 640.0f;
    Unknown36C = 320.0f;
    Unknown49C = false;
    Unknown498 = false;
    MarkStartTick = 0;
    Unknown474 = 0;
    snapPanel();
}
#endif

INCLUDE_ASM("ui/replayoverlay", snapPanel__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::snapPanel()
{
    if (Unknown488 == 2) {
        PanelTop = Unknown358;
    } else if (Unknown488 == 1) {
        PanelTop = Unknown354;
    } else {
        PanelTop = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", slidePanel__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::slidePanel()
{
    float target = PanelTop;
    PanelMoving = false;
    float rest;
    if (Unknown488 == 2) {
        rest = Unknown358;
    } else if (Unknown488 == 1) {
        rest = Unknown354;
    } else {
        rest = 480.0f;
    }
    if (target != rest) {
        target = rest;
    }
    if (PanelTop != target) {
        if (PanelTop < target) {
            PanelTop += 6.0f;
            if (PanelTop > target) {
                PanelTop = target;
            }
        } else {
            PanelTop -= 6.0f;
            if (PanelTop < target) {
                PanelTop = target;
            }
        }
        PanelMoving = true;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onHide__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::onHide(int arg)
{
    if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
        startReplayCamera(0, 0);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderBack__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::renderBack()
{
    if (!cAppMan::TheAppMan->Game->LessonMan && !Unknown498) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetBlendMode(3);
        graphics->SetTextureClamp(1, 0);
        graphics->SetDepthMask(0);
        tARGB shadow(0.43f, 1.0f, 1.0f, 1.0f);
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
        tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
        if (Unknown49C) {
            shadow = tARGB(0.25f, 0.4f, 0.4f, 0.4f);
            white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
            red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
            yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
        }
        if (PanelMoving || Unknown488) {
            float width = getOverlayPicture(0x37)->Width;
            float height = getOverlayPicture(0x37)->Height;
            float scale = 340.0f / width;
            float top = PanelTop - 26.0f;
            float bottomEdge = height * 0.21f;
            float topEdge = height * 0.26f;
            float half = scale * width;
            float sideEdge = half * 0.455f;
            graphics->SetDrawLayer(0xA);
            if (Unknown49C) {
                gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
                drawPicture(-5, 0.0f, 0.0f, 0, 640.0f, 480.0f);
                gShapeRenderer.setColour(0.5f, 0.5f, 0.5f, 0.5f);
            } else {
                gShapeRenderer.setColour(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
                drawPicture(-5, PanelLeft, PanelTop, 0, Unknown364, 480.0f - PanelTop);
                drawPicture(-5, sideEdge + -20.0f, top + topEdge, 0, (half - sideEdge) * 2.0f, height - bottomEdge - topEdge);
                gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            graphics->SetDrawLayer(0xC);
            drawPicture(0x37, -20.0f, top, 2, scale, 1.0f);
            drawPicture(0x37, 320.0f, top, 3, scale, 1.0f);
        }
        graphics->SetDrawLayer(0xD);
        if (!PanelMoving) {
            float width;
            if (Unknown488 == Unknown48C) {
                width = MessageFont->textExtent(appText(kOVHelpOff), 0, 1.0f);
            } else {
                width = MessageFont->textExtent(appText(kOVHelpOn), 0, 1.0f);
            }
            graphics->SetDrawLayer(0xE);
            gShapeRenderer.setColour(shadow);
            drawPicture(0x61, Unknown360 - width - 42.0f, PanelTop - 43.0f, 0x60, 1.0f, 1.0f);
            graphics->SetDrawLayer(0xF);
            if (Unknown488 == Unknown48C) {
                gShapeRenderer.setColour(white);
                drawPicture(0x65, Unknown360 - width - 42.0f, PanelTop - 33.0f, 0x60, 1.0f, 1.0f);
            } else {
                gShapeRenderer.setColour(white);
                drawPicture(0x64, Unknown360 - width - 41.0f, PanelTop - 52.0f, 0x60, 1.0f, 1.0f);
            }
        }
        graphics->SetDrawLayer(0xD);
        if (Unknown4A8) {
            drawTimeline();
            drawTimelineMarks();
            drawStateText();
            drawHelp();
        } else {
            drawStateText();
            drawShortHelp();
        }
        graphics->SetDepthMask(1);
    }
}
#endif

INCLUDE_RODATA("ui/replayoverlay", D_00393FD0);

INCLUDE_ASM("ui/replayoverlay", drawStateText__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::drawStateText()
{
    if (!cAppMan::TheAppMan->Game->LessonMan) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetBlendMode(3);
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB yellow(1.0f, 0.953f, 0.729f, 0.106f);
        tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
        if (Unknown49C) {
            white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
            yellow = tARGB(0.5f, 0.4f, 0.4f, 0.0f);
            red = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        if (cAppMan::TheAppMan->Game->Replay->isEndOfPlayback()) {
            drawTitle(appText(kOVEOPTitle), 6, 18.0f);
        } else {
            drawTitle(Unknown3F0, 6, 18.0f);
        }
        if (PanelMoving || Unknown488) {
            int text;
            switch (getReplayCameraMode()) {
            case 1:
                text = kOVCameraReverse;
                break;
            case 2:
                text = kOVCameraBoard;
                break;
            case 8:
                text = kOVCameraManual;
                break;
            case 5:
                text = kOVCameraChaseFar;
                break;
            case 6:
                text = kOVCameraChaseOverHead;
                break;
            case 3:
                text = kOVCameraChaseEyes;
                break;
            case 7:
                text = kOVCameraDemo;
                break;
            case 10:
                text = -1;
                break;
            default:
                text = kOVCameraChaseNear;
                break;
            }
            gShapeRenderer.setColour(white);
            float scale = 0.63f;
            float top = PanelTop + -47.0f;
            gShapeRenderer.setColour(yellow);
            graphics->SetDrawLayer(0x11);
            if (text == -1) {
                Unknown34C->textShadowed(scale, 20.0f, top, "Artist");
            } else {
                Unknown34C->textShadowed(scale, 20.0f, top, appText(text));
            }
            float a;
            float b;
            float c;
            float d;
            int rider = 0;
            getReplayCamera(&a, &b, &c, &d, &rider);
            const char* name = gGameData.getRoster()->Entries[rider].Name;
            Unknown34C->textExtent(name, 0, scale);
            Unknown34C->textCentred(scale, 320.0f, top, name);
        }
        if (Marking) {
            gShapeRenderer.setColour(red);
            float x = PanelLeft + Unknown364 - 71.0f;
            float y = PanelTop - 28.0f;
            cFont* font = cAppMan::TheAppMan->MenuFont;
            font->textShadowed(0.9f, x, y, appText(kReplayRecord));
        }
        if (MessageAlpha > 0.0f) {
            gShapeRenderer.setColour(MessageAlpha, 1.0f, 1.0f, 1.0f);
            float width = MessageFont->textExtent(appText(MessageText), 0, 1.0f);
            float x = PanelLeft + (Unknown360 - PanelLeft) * 0.5f - width * 0.5f;
            float y = PanelTop + -2.0f;
            MessageFont->textShadowed(1.0f, x, y, appText(MessageText));
        }
        if (!PanelMoving) {
            gShapeRenderer.setColour(yellow);
            if (Unknown488 == Unknown48C) {
                float x = Unknown360 - 20.0f;
                float y = PanelTop - 49.0f;
                MessageFont->textRight(1.0f, x, y, appText(kOVHelpOff));
            } else {
                float x = Unknown360 - 20.0f;
                float y = PanelTop - 49.0f;
                MessageFont->textRight(1.0f, x, y, appText(kOVHelpOn));
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawTimelineMarks__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::drawTimelineMarks()
{
    if (PanelMoving || Unknown488) {
        beginTimelineView();
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        int now = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
        tARGB red(0.7f, 1.0f, 0.0f, 0.0f);
        tARGB cyan(0.7f, 1.0f, 1.0f, 0.0f);
        tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
        tARGB grey(1.0f, 0.2f, 0.2f, 0.2f);
        tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
        if (Unknown49C) {
            white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
            red = tARGB(0.7f, 0.4f, 0.0f, 0.0f);
            cyan = tARGB(0.7f, 0.4f, 0.4f, 0.0f);
            yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
            marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetBlendMode(3);
        graphics->SetTextureClamp(1, 0);
        if (ViewStart + ViewTicks < now) {
            Unknown474 = 1 - Unknown468;
            ViewStart = now - (ViewTicks - Unknown468);
        } else if (now < ViewStart) {
            ViewStart = now - Unknown468;
            Unknown474 = Unknown468 - 1;
        }
        int last = SaveInfo.Length - ViewTicks;
        if (last < ViewStart) {
            ViewStart = last;
            Unknown474 = 0;
        }
        if (ViewStart < 0) {
            ViewStart = 0;
            Unknown474 = 0;
        }
        int first = ViewStart + Unknown474;
        int i;
        bool atSlot = false;
        float height = getOverlayPicture(0x2A)->Height * 0.85f;
        float y = PanelTop * (448.0f / 480.0f) + 68.92308f;
        float half = height * 0.5f - 1.0f;
        float left = Unknown36C * 0.8f + 15.0f - 179.2f;
        gShapeRenderer.setColour(white);
        drawBox(1, Unknown36C * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(yellow);
        for (i = 0; i < SaveInfo.NumHighlights; i++) {
            int start = SaveInfo.Highlights[i]->Frame->FrameStartTick;
            int end = start + SaveInfo.Highlights[i]->Length;
            int to = first + ViewTicks;
            if (first < end && start < to) {
                int from = first < start ? start : first;
                if (end < to) {
                    to = end;
                }
                drawBox(1, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                    static_cast<float>(to - from) / ViewTicks * 328.4f, height);
            }
            if (SaveInfo.Highlights[i]->Frame->FrameStartTick == now) {
                atSlot = true;
            }
        }
        if (Unknown4A8 && Marking) {
            gShapeRenderer.setColour(marked);
            int from = first < MarkStartTick ? MarkStartTick : first;
            int tick = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
            int to = first + ViewTicks;
            if (tick < to) {
                to = tick;
            }
            drawBox(1, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                static_cast<float>(to - from) / ViewTicks * 328.4f, height);
        }
        if (Unknown4A8) {
            graphics->SetTexture(-1, 0);
            for (i = 0; i < SaveInfo.CameraTrack->count(); i++) {
                int tick = SaveInfo.CameraTrack->getTick(i);
                if (first + ViewTicks < tick) {
                    break;
                }
                if (tick >= first) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput() &&
                        tick == cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                        gShapeRenderer.setColour(cyan);
                    } else {
                        gShapeRenderer.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                    }
                    float x = static_cast<int>(left + static_cast<float>(tick - first) / ViewTicks * 328.4f);
                    gShapeRenderer.drawLine(x, y - (half + 6.0f), x, y - half);
                    gShapeRenderer.drawLine(x + 1.0f, y - (half + 6.0f), x + 1.0f, y - half);
                    gShapeRenderer.drawRect(x - 1.0f, y - (half + 6.0f + 4.0f), 4.0f, 4.0f);
                }
            }
        }
        gShapeRenderer.setColour(grey);
        for (i = 0; i < SaveInfo.FrameCount; i++) {
            int tick = SaveInfo.FrameTicks[i];
            if (first + ViewTicks < tick) {
                break;
            }
            if (tick >= first) {
                float x = left + static_cast<float>(tick - first) / ViewTicks * 328.4f;
                gShapeRenderer.drawLine(x, y - half, x, y + half);
                gShapeRenderer.drawLine(x + 1.0f, y - half, x + 1.0f, y + half);
            }
        }
        gShapeRenderer.setColour(white);
        drawBox(2, Unknown36C * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
        if (now >= first && now <= first + ViewTicks) {
            float x = left + (static_cast<float>(now) - static_cast<float>(first)) / ViewTicks * 328.4f;
            if (atSlot) {
                gShapeRenderer.setColour(cyan);
            } else {
                gShapeRenderer.setColour(red);
            }
            x -= 2.0f;
            y -= half + 2.0f;
            float scale = 7.0f / getOverlayPicture(0x2A)->Width;
            drawPicture(0x2A, x - 1.0f, y - 4.0f, 0, scale, 1.2f);
        }
        endTimelineView();
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", showMessage__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::showMessage(int value)
{
    MessageText = value;
    MessageAlpha = 1.0f;
    Unknown47C = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawTimeline__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::drawTimeline()
{
    if (PanelMoving || Unknown488) {
        beginTimelineView();
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB cyan(0.7f, 1.0f, 1.0f, 0.0f);
        tARGB red(0.8f, 1.0f, 0.0f, 0.0f);
        tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
        tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
        if (Unknown49C) {
            white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
            red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
            yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
            marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        float now = static_cast<int>(cAppMan::TheAppMan->Game->Replay->PlaybackTick);
        float total = SaveInfo.Length;
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        float left = Unknown36C * 0.8f - 204.8f;
        float y = PanelTop * (448.0f / 480.0f) + 26.046511f;
        graphics->SetBlendMode(3);
        gShapeRenderer.setColour(white);
        drawBox(1, left, y, 409.6f, 9.0f);
        graphics->SetTexture(-1, 0);
        if (Unknown4A8) {
            for (int i = 1; i < SaveInfo.CameraTrack->count(); i++) {
                int tick = SaveInfo.CameraTrack->getTick(i);
                if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput() &&
                    tick == cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                    gShapeRenderer.setColour(cyan);
                } else {
                    gShapeRenderer.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                }
                float x = left + tick / total * 409.6f;
                gShapeRenderer.drawLine(x, y - 6.0f, x, y);
                x += 1.0f;
                gShapeRenderer.drawLine(x, y - 6.0f, x, y);
            }
        }
        float progress = now / total;
        gShapeRenderer.setColour(yellow);
        bool atSlot = false;
        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
            float start = SaveInfo.Highlights[i]->Frame->FrameStartTick;
            float length = static_cast<unsigned int>(SaveInfo.Highlights[i]->Length);
            float offset = start / total * 409.6f;
            if (start + length > SaveInfo.Length) {
                length = SaveInfo.Length - start;
            }
            drawBox(1, left + offset, y, length / total * 409.6f, 9.0f);
            if (static_cast<int>(SaveInfo.Highlights[i]->Frame->FrameStartTick) == now) {
                atSlot = true;
            }
        }
        if (Unknown4A8 && Marking) {
            gShapeRenderer.setColour(marked);
            int length = cAppMan::TheAppMan->Game->Replay->PlaybackTick - MarkStartTick;
            drawBox(1, left + MarkStartTick / total * 409.6f, y, length / total * 409.6f, 9.0f);
        }
        gShapeRenderer.setColour(white);
        drawBox(2, left, y, 409.6f, 9.0f);
        if (atSlot) {
            gShapeRenderer.setColour(cyan);
        } else {
            gShapeRenderer.setColour(red);
        }
        float offset = progress * 409.6f;
        float scale = 5.0f / getOverlayPicture(0x2A)->Width;
        drawPicture(0x2A, left + offset - 2.0f, y - 4.0f, 0, scale, 0.6f);
        endTimelineView();
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", beginTimelineView__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::beginTimelineView()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 512.0f, 448.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", endTimelineView__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::endTimelineView()
{
    cAppMan::TheAppMan->GraphicsMan->PopViewport();
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawShortHelp__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::drawShortHelp()
{
    tARGB shadow(0.35f, 1.0f, 1.0f, 1.0f);
    tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (Unknown49C) {
        shadow = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        white = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    float textX0 = 125.0f;
    float textX1 = 340.0f;
    float textX2 = 568.0f;
    float pictureX0 = 154.0f;
    float pictureX1 = 381.0f;
    float pictureX2 = 593.0f;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(0xE);
    graphics->SetBlendMode(3);
    gShapeRenderer.setColour(white);
    float shift = MessageFont->MaxCharHeight * 0.5f;
    if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
        shift -= 1.0f;
        textX1 = 190.0f;
        textX2 = 450.0f;
        pictureX0 = 150.0f;
        pictureX1 = 375.0f;
        pictureX2 = 570.0f;
    }
    float y0 = PanelTop + 35.0f;
    float y1 = PanelTop + 83.0f;
    drawPicture(0x74, pictureX0, y0, 0x60, 1.0f, 1.0f);
    drawPicture(0x6B, pictureX0, y1, 0x60, 1.0f, 1.0f);
    drawPicture(0x6A, pictureX1, y0 - 1.0f, 0x60, 1.0f, 1.0f);
    drawPicture(0x62, pictureX1 - 10.0f, y1, 0x60, 1.0f, 1.0f);
    drawPicture(0x63, pictureX1 + 10.0f, y1, 0x60, 1.0f, 1.0f);
    drawPicture(0x71, pictureX2, y0 + 1.0f, 0x60, 1.0f, 1.0f);
    drawPicture(0x6F, pictureX2, y1 + 1.0f, 0x60, 1.0f, 1.0f);
    gShapeRenderer.setColour(shadow);
    drawPicture(0x61, pictureX1, y1, 0x60, 1.0f, 1.0f);
    gShapeRenderer.setColour(white);
    y0 -= shift;
    y1 -= shift;
    graphics->SetDrawLayer(0xD);
    {
        float x = textX0 - MessageFont->textExtent(appText(kOVReplayButton13), 0, 0.85f);
        MessageFont->textShadowed(0.85f, x, y0, appText(kOVReplayButton13));
    }
    {
        float x = textX0 - MessageFont->textExtent(appText(kOVReplayButton6), 0, 0.85f);
        MessageFont->textShadowed(0.85f, x, y1, appText(kOVReplayButton6));
    }
    {
        float x = textX1 - MessageFont->textExtent(appText(kOVReplayButton5), 0, 0.85f);
        MessageFont->textShadowed(0.85f, x, y0, appText(kOVReplayButton5));
    }
    {
        float x = textX1 - MessageFont->textExtent(appText(kOVReplayButton9), 0, 0.85f);
        MessageFont->textShadowed(0.85f, x, y1, appText(kOVReplayButton9));
    }
    {
        float x = textX2 - MessageFont->textExtent(appText(kOVReplayButton4), 0, 0.85f);
        MessageFont->textShadowed(0.85f, x, y0, appText(kOVReplayButton4));
    }
    {
        float x = textX2 - MessageFont->textExtent(appText(kOVReplayButton3), 0, 0.85f);
        MessageFont->textShadowed(0.85f, x, y1, appText(kOVReplayButton3));
    }
    const char* start = "START";
    const char* select = "SELECT";
    MessageFont->textShadowed(0.7f, pictureX0 - MessageFont->textExtent(start, 0, 0.7f) * 0.5f, y1 + 20.0f, start);
    MessageFont->textShadowed(0.7f, pictureX1 - MessageFont->textExtent(select, 0, 0.8f) * 0.5f, y0 + 20.0f, select);
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawHelp__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::drawHelp()
{
    if (PanelTop >= Unknown354) {
        return;
    }
    tARGB lineColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB pictureColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (Unknown49C) {
        lineColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        pictureColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    float centre = 320.0f;
    float scale = 0.9f;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(0xD);
    graphics->SetBlendMode(3);
    gShapeRenderer.setColour(pictureColour);
    float top = PanelTop + 70.0f;
    if (cAppMan::TheAppMan->Language == kLanguageGerman) {
        scale = 0.7605f;
    } else if (cAppMan::TheAppMan->Language == kLanguageFrench) {
        scale = 0.7605f;
    }
    int i;
    for (i = 0; i < 13; i++) {
        graphics->SetDrawLayer(0xE);
        drawPicture(kReplayHelpPictures[i].Picture, centre + kReplayHelpPictures[i].X, top + kReplayHelpPictures[i].Y,
            0x60, 1.0f, 1.0f);
    }
    graphics->SetDrawLayer(0xD);
    graphics->SetBlendMode(3);
    for (i = 0; i < 18; i++) {
        float offset = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, scale);
        if (kReplayHelpTexts[i].Align == 0) {
            offset *= 0.5f;
        } else if (kReplayHelpTexts[i].Align == 1) {
            offset = 0.0f;
        }
        gShapeRenderer.setColour(textColour);
        float x = centre + kReplayHelpTexts[i].X - offset;
        float y = top + kReplayHelpTexts[i].Y;
        MessageFont->textShadowed(scale, x, y, appText(kReplayHelpTexts[i].Text));
    }
    graphics->SetBlendMode(3);
    gShapeRenderer.setColour(lineColour);
    for (i = 0; i < 18; i++) {
        if (kReplayHelpTexts[i].Length > 0.0f) {
            float x;
            float y;
            float end;
            if (kReplayHelpTexts[i].Align == 0) {
                x = centre + kReplayHelpTexts[i].X;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * scale + 5.0f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(-5, x, y, 0, 3.0f, kReplayHelpTexts[i].Length);
            } else if (kReplayHelpTexts[i].Align == 1) {
                x = centre + kReplayHelpTexts[i].X - 2.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * scale * 0.4f;
                end = x - kReplayHelpTexts[i].Length;
                drawPicture(-5, x, y, 8, kReplayHelpTexts[i].Length, 3.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, scale);
                    tOverlayPicture* picture =
                        static_cast<tOverlayPicture*>(getOverlayPicture(kReplayHelpTexts[i].Picture));
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].Unknown1C == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 7.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 2.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 7.0f);
                        pictureY =
                            top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.5f - picture->Height * 0.5f;
                    }
                    drawPicture(kReplayHelpTexts[i].Picture, pictureX, pictureY, kReplayHelpTexts[i].Unknown1C, 0.65f,
                        0.65f);
                }
            } else {
                x = centre + kReplayHelpTexts[i].X + 4.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * scale * 0.4f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(-5, x, y, 0, kReplayHelpTexts[i].Length, 3.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, scale);
                    tOverlayPicture* picture =
                        static_cast<tOverlayPicture*>(getOverlayPicture(kReplayHelpTexts[i].Picture));
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].Unknown1C == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Width * 0.4f + 10.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 4.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Height * 0.4f + 10.0f);
                        pictureY =
                            top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.5f - picture->Height * 0.5f;
                    }
                    drawPicture(kReplayHelpTexts[i].Picture, pictureX, pictureY, kReplayHelpTexts[i].Unknown1C, 0.65f,
                        0.65f);
                }
            }
            if (kReplayHelpTexts[i].Drop != 0.0f) {
                float drop = EA::Math::fAbs(kReplayHelpTexts[i].Drop);
                if (kReplayHelpTexts[i].Drop < 0.0f) {
                    y += kReplayHelpTexts[i].Drop;
                    if (kReplayHelpTexts[i].Align == 2) {
                        drawPicture(-5, end - 3.0f, y, 0x11, drop, 3.0f);
                    } else {
                        drawPicture(-5, end, y, 0x10, drop, 3.0f);
                    }
                } else {
                    drawPicture(-5, end, y, 0x10, drop, 3.0f);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", __14cReplayOverlayi);
#ifdef SKIP_ASM
cReplayOverlay::cReplayOverlay()
{
    OverlayState = 5;
    NextOverlay = -1;
    Player = -1;
    PreviousRider = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateOverlay__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::updateOverlay()
{
    switch (OverlayState) {
        case 0:
            update();
            if (isManagerDone()) {
                setState(2);
            }
            break;
        case 2:
            updateMenu();
            break;
        case 4:
            updateQuitMessage();
            break;
        case 1:
        case 3:
        case 5:
            break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onShow__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onShow(int arg)
{
    Player = 0;
    findPadPlayer(this);
    int player = Player;
    if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
        cAppMan::TheAppMan->Game->Replay->Player = player;
    }
    cAppMan::TheAppMan->Game->Replay->applyCamera();
    Player = cAppMan::TheAppMan->Game->Replay->Player;
    cAppMan::TheAppMan->Game->Replay->saveGameState();
    ManagerGainState();
    NextOverlay = -1;
    writeSetSize(0x80000);
    writeSetFileType(0);
    PreviousRider = cAppMan::TheAppMan->Game->Views[0].Camera->getRider();
    static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->MinFlipWait = 2;
}
#endif

INCLUDE_ASM("ui/replayoverlay", onHide__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onHide(int arg)
{
    ManagerLoseState();
    if (!cAppMan::TheAppMan->Game->Replay->EndReplay) {
        cAppMan::TheAppMan->Game->restoreViews();
    }
    cAppMan::TheAppMan->Game->Views[0].Camera->setRider(PreviousRider);
    static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", setState__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::setState(int state)
{
    switch (state) {
        case 3:
            setBlocking(0, 0);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->undim();
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->func_001F07D8();
            gpBXAudio->ResumeAudio();
            startFade();
            state = 1;
            break;
        case 1: {
            mSave = true;
            setBlocking(0, 0);
            startReplayCamera(1, Player);
            cAppMan::TheAppMan->Game->Views[0].Camera->stopScript(1);
            if (cAppMan::TheAppMan->Game->Replay->Loaded) {
                if (!gGameData.Options.Settings.FullReplayControls) {
                    cAppMan::TheAppMan->Game->Replay->updateCameraCut(0);
                }
                cAppMan::TheAppMan->Game->Replay->applyCamera();
            } else {
                cAppMan::TheAppMan->Game->Replay->applyCamera();
                cAppMan::TheAppMan->Game->Replay->startReplay(0);
            }
            int view = gGameData.findSlot(
                cAppMan::TheAppMan->Game->AI->Players[Player]->Entry->SlotId);
            // The rider the view's camera follows, named for the match (98.1% without it).
            cBoarder* rider = (cAppMan::TheAppMan->Game->Views + view)->Camera->getRider();
            cAppMan::TheAppMan->Game->Views[0].Camera->setRider(rider);
            if (!cAppMan::TheAppMan->Game->Replay->EndReplay) {
                cAppMan::TheAppMan->Game->useOneView();
            }
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(5, -1);
            gpBXAudio->STREAM_Purge(2);
            gpBXAudio->STREAM_Purge(0);
            gpBXAudio->BANKMONITOR_DestroyAll();
            gpBXAudio->StartEvent();
            gpBXAudio->PauseAudio();
            startFade();
            break;
        }
        case 0:
            setBlocking(0, 1);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->func_001F07E8();
            ManagerStart();
            startFade();
            break;
        case 2:
            setBlocking(0, 1);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->func_001F07D8();
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->dim();
            SelectedLine = 1;
            gpBXAudio->PauseAudio();
            startFade();
            break;
        case 5:
            setBlocking(0, 1);
            if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
                cAppMan::TheAppMan->Game->Replay->stopReplay();
            }
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(9, -1);
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(5, -1);
            if (NextOverlay != -1) {
                cAppMan::TheAppMan->Game->OverlayMan->showOverlay(NextOverlay, -1);
                gpBXAudio->STREAM_Purge(2);
                gpBXAudio->STREAM_Purge(0);
                gpBXAudio->BANKMONITOR_DestroyAll();
                gpBXAudio->ResumeAudio();
                gpBXAudio->MUSIC_Stop();
            } else {
                cAppMan::TheAppMan->Game->Unknown54 = 1;
            }
            startFade();
            break;
        case 4: {
            const unsigned short* line0 = appText(kOVExitReplay);
            const unsigned short* line1 = appText(kOVAreYouSure);
            const unsigned short* prompt0 = appText(kOVYes);
            setMessage(line0, line1, prompt0, 0, appText(kOVNo));
            break;
        }
    }
    OverlayState = state;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EFDB0__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EFDB0(int pad)
{
    if (OverlayState == 1 && (!gOverlayInputPad->Connected || cAppMan::TheAppMan->Pads->GetPad(pad) == gOverlayInputPad)) {
        playConfirmSound();
        setState(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderBack__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::renderBack()
{
    switch (OverlayState) {
        case 2:
            drawReplayMenu();
            break;
        case 0:
            drawManager();
            break;
        case 4:
            drawBackdrop(220.0f, cAppMan::TheAppMan->GraphicsMan->GetDrawLayer() - 1);
            drawPromptMessage();
            break;
        case 1:
        case 3:
        case 5:
            break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateMenu__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::updateMenu()
{
    int pressed = getInput();
    if (pressed & 0x80) {
        playBackSound();
        setState(3);
    } else if (pressed & 0x20) {
        playBackSound();
        setState(3);
    } else if (pressed & 0x800) {
        if (SelectedLine == 0) {
            playConfirmSound();
            setState(0);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->func_001F07E8();
        } else if (SelectedLine == 1) {
            playConfirmSound();
            if (cAppMan::TheAppMan->Game->Replay->Loaded) {
                setState(4);
            } else {
                setState(5);
            }
        } else {
            playBackSound();
            setState(3);
        }
    } else if (pressed & 0x20001) {
        if (SelectedLine == 2) {
            playMoveSound();
            SelectedLine = 1;
        } else if (SelectedLine == 1) {
            playMoveSound();
            SelectedLine = 0;
        }
    } else if (pressed & 0x40002) {
        if (SelectedLine == 0) {
            playMoveSound();
            SelectedLine = 1;
        } else if (SelectedLine == 1) {
            playMoveSound();
            SelectedLine = 2;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateQuitMessage__14cReplayOverlay);
#ifdef SKIP_ASM
// 89.1%, see doc/problematic_functions.md
void cReplayOverlay::updateQuitMessage()
{
    int pad = 0;
    bool found = false;
    for (int i = 0; i < cAppMan::TheAppMan->Pads->NumPads && !found; i++) {
        if (cAppMan::TheAppMan->Pads->GetPad(i) == gOverlayInputPad) {
            pad = i;
            found = true;
        }
    }
    int answer = getMessageAnswer(pad);
    if (answer == 1) {
        setState(5);
    } else if (answer == 2) {
        setState(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawReplayMenu__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::drawReplayMenu()
{
    const unsigned short* texts[3];
    bool flags[] = {true, true, true};
    texts[0] = appText(kOVMenuSaveReplay);
    texts[1] = appText(kOVExitReplay);
    texts[2] = appText(kPauseMainContinue);
    drawBackdrop(165.0f, 0xF);
    drawMenu(320.0f, 240.0f, 0xC, 0, 0.92f, texts, 3, SelectedLine, 0x74, 1, 1, flags);
    drawTitle(appText(kOVReplayMenu), 0x11, 155.0f);
}
#endif

INCLUDE_RODATA("ui/replayoverlay", D_003940B8);

INCLUDE_ASM("ui/replayoverlay", callbackWriteStart__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteStart()
{
    char name[0x40];
    char product[0x10];
    char type[0x10];
    cAppMan::TheAppMan->Game->Replay->initSave();
    tRaceRoster* roster = gGameData.getRoster();
    roster->Checksum = 0;
    roster->Checksum = func_002CE04C(roster, sizeof(tRaceRoster));
    getProductCode(product, 0x10);
    if (mFileType == 0) {
        copyReplayFileName(type, 8);
        sprintf(name, "%s-%s%04d", product, type, mFileCursor + 1);
    } else {
        copySettingsFileName(type, 8);
        sprintf(name, "%s-%s%04d", product, type, 1);
    }
    WriteFile(name, reinterpret_cast<char*>(roster), sizeof(tRaceRoster));
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteUpdate__14cReplayOverlayi);
#ifdef SKIP_ASM
int cReplayOverlay::callbackWriteUpdate(int remaining)
{
    char* data = 0;
    if (cAppMan::TheAppMan->Game->Replay->getSaveData(&data, remaining)) {
        WriteData(data, remaining);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteFailed__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteFailed()
{
    cAppMan::TheAppMan->Game->Replay->freeSaveBuffers();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteEnd__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteEnd()
{
    cAppMan::TheAppMan->Game->Replay->finishSave();
}
#endif

INCLUDE_ASM("ui/replayoverlay", getInput__14cReplayOverlay);
#ifdef SKIP_ASM
int cReplayOverlay::getInput()
{
    return getPressed(-1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", _GLOBAL_$I$__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0560__9c2DRenderRC5tARGB);

INCLUDE_ASM("ui/replayoverlay", func_001F0578__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0580__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0588__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", setNextOverlay__14cReplayOverlayi);

INCLUDE_ASM("ui/replayoverlay", getReplayOverlay__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _$_14cReplayOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$14cReplayOverlay$16cBackdropOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$14cReplayOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", __tf14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07D8__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", undim__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07E8__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", dim__21cReplayControlOverlay);

INCLUDE_RODATA("ui/replayoverlay", D_00394870);

INCLUDE_ASM("ui/replayoverlay", __tf21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0858);

INCLUDE_ASM("ui/replayoverlay", func_001F0878);

INCLUDE_ASM("ui/replayoverlay", func_001F08B8);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "ui/replayoverlay.h"

tButtonListPicture kReplayHelpPictures[13] = {
    { 18.0f, 155.0f, 107 },
    { -18.0f, 155.0f, 106 },
    { 28.0f, 185.0f, 108 },
    { -28.0f, 185.0f, 108 },
    { -68.0f, 155.0f, 97 },
    { 56.0f, 155.0f, 117 },
    { 94.0f, 155.0f, 114 },
    { 75.0f, 136.0f, 115 },
    { 75.0f, 175.0f, 116 },
    { -64.0f, 42.0f, 111 },
    { -64.0f, 72.0f, 110 },
    { 75.0f, 42.0f, 113 },
    { 75.0f, 72.0f, 112 },
};
tButtonListText kReplayHelpTexts[18] = {
    { -108.0f, 64.0f, kOVReplayButton1, 2, 20.0f, 0.0f, -1, 0 },
    { 118.0f, 64.0f, kOVReplayButton2, 1, 21.0f, 0.0f, -1, 0 },
    { -108.0f, 36.0f, kOVReplayButton3, 2, 20.0f, 0.0f, -1, 0 },
    { 118.0f, 36.0f, kOVReplayButton4, 1, 21.0f, 0.0f, -1, 0 },
    { -108.0f, 92.0f, kOVReplayButton5, 2, 85.0f, 48.0f, -1, 0 },
    { 16.0f, 101.0f, kOVReplayButton6, 0, 26.0f, 0.0f, -1, 0 },
    { -108.0f, 120.0f, kOVReplayButton7, 2, 35.0f, 7.0f, -1, 0 },
    { -108.0f, 176.0f, kOVReplayButton8, 2, 38.0f, -7.0f, -1, 0 },
    { -108.0f, 148.0f, kOVReplayButton9, 2, 13.0f, 0.0f, -1, 0 },
    { -108.0f, 232.0f, kOVReplayButton10, 2, 77.0f, -34.0f, 47, 16 },
    { 118.0f, 187.0f, kOVReplayButton11, 1, 62.0f, -29.0f, -1, 0 },
    { 118.0f, 114.0f, kOVReplayButton14, 1, 42.0f, 4.0f, -1, 0 },
    { 118.0f, 139.0f, kOVReplayButton12, 1, 11.0f, 0.0f, -1, 0 },
    { 118.0f, 163.0f, kOVReplayButton13, 1, 29.0f, 0.0f, -1, 0 },
    { 55.0f, 211.0f, kOVReplayButton15, 1, 28.0f, -16.0f, -1, 0 },
    { -108.0f, 204.0f, kOVReplayButton16, 2, 20.0f, 28.0f, 47, 0 },
    { 55.0f, 235.0f, kOVReplayButton17, 1, 28.0f, -22.0f, 47, 16 },
    { 55.0f, 259.0f, kOVReplayButton18, 1, 28.0f, -21.0f, 47, 0 },
};
// Nothing refers to these.
int D_0033F390[2] = { 0 };
