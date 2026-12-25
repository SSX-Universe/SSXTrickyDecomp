// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/textids.h"
#include "ui/menudrawing.h"

// Descriptive names: how many pictures and texts the help has.
enum { NUM_HELP_PICTURES = 13, NUM_HELP_TEXTS = 18 };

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
#include "render/drawlayers.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaypictures.h"

// Descriptive name: The pictures of the replay's help and where they go.
extern tButtonListPicture kReplayHelpPictures[NUM_HELP_PICTURES];
// Descriptive name: The texts of the replay's help and where they go.
extern tButtonListText kReplayHelpTexts[NUM_HELP_TEXTS];
#endif

#ifdef SKIP_ASM
// Descriptive names: the stick that moves the camera, and what else is read while a button repeats.
enum { REPLAY_CAMERA_STICK = PAD_RJOY_UP | PAD_RJOY_DOWN | PAD_RJOY_RIGHT | PAD_RJOY_LEFT };
enum { REPLAY_ALWAYS_READ = REPLAY_CAMERA_STICK | PAD_LSHIFT };
#endif

INCLUDE_ASM("ui/replayoverlay", __21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::cReplayControlOverlay()
{
    copyText(Title, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVReplayTitle));
    MessageFont = cAppMan::TheAppMan->MenuFont;
    TitleFont = cAppMan::TheAppMan->TitleFont;
    tRect extent;
    MessageFont->textExtent(Title, &extent, 1.0f);
    TitleWidth = extent.W;
    TitleHeight = MessageFont->MaxCharHeight;
    ViewStart = 0;
    Player = -1;
    PanelSize = kReplayPanel_Controls;
    MaxPanelSize = kReplayPanel_Controls;
    RepeatFrames = 0;
    RepeatButton = 0;
    MarkStartTick = 0;
    FrameCount = 0;
    PanelMoving = false;
    MessageAlpha = 0.0f;
    MessageFrames = 0;
    MessageText = 0;
    FullControls = false;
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
// Descriptive name: moves the camera of the manual mode, one way while the left shift button is held and another without it.
#define MOVE_FREE_CAMERA(held, shiftedMove, move)      \
    if (getReplayCameraMode() == kCameraMode_Manual) { \
        if (held & PAD_LSHIFT) {                       \
            moveReplayCamera(shiftedMove, 1.0f);       \
        } else {                                       \
            moveReplayCamera(move, 1.0f);              \
        }                                              \
    }

void cReplayControlOverlay::updateOverlay()
{
    if (!gOverlayInputPad) {
        return;
    }
    slidePanel();
    // the message stays for a while, then fades out
    if (MessageAlpha > 0.0f) {
        if (MessageFrames > 0) {
            MessageFrames--;
        } else {
            MessageAlpha -= 0.016f;
            if (MessageAlpha < 0.0f) {
                MessageAlpha = 0.0f;
            }
        }
    }
    // the time line slides back into place
    if (ScrollOffset) {
        if (ScrollOffset < 0) {
            ScrollOffset += 5;
            if (ScrollOffset > 0) {
                ScrollOffset = 0;
            }
        } else {
            ScrollOffset -= 5;
            if (ScrollOffset < 0) {
                ScrollOffset = 0;
            }
        }
    }
    if (IsDimmed) {
        return;
    }
    FrameCount++;
    if (FrameCount > 60) {
        FrameCount = 0;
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
    // A held button works again every 15 frames, and then only that button is read.
    int repeat = RepeatFrames;
    RepeatFrames = 0;
    if (RepeatButton) {
        pressed &= RepeatButton | REPLAY_ALWAYS_READ;
        held &= RepeatButton | REPLAY_ALWAYS_READ;
    }
    if (!(held & RepeatButton)) {
        repeat = 0;
    }
    RepeatButton = 0;
    // up and down show more or less of the panel
    if (pressed & PAD_DPAD_UP) {
        if (PanelSize < MaxPanelSize) {
            gpBXAudio->PlayReplayPanelMove();
            PanelMoving = true;
            PanelSize++;
        }
    } else if (pressed & PAD_DPAD_DOWN) {
        if (PanelSize > kReplayPanel_Hidden) {
            gpBXAudio->PlayReplayPanelMove();
            PanelMoving = true;
            PanelSize--;
        }
    }
    // the right stick moves the camera
    if (held & PAD_RJOY_UP) {
        MOVE_FREE_CAMERA(held, kReplayCamera_ZoomIn, kReplayCamera_TurnUp);
    } else if (held & PAD_RJOY_DOWN) {
        MOVE_FREE_CAMERA(held, kReplayCamera_ZoomOut, kReplayCamera_TurnDown);
    } else if (held & PAD_RJOY_LEFT) {
        MOVE_FREE_CAMERA(held, kReplayCamera_Closer, kReplayCamera_TurnLeft);
    } else if (held & PAD_RJOY_RIGHT) {
        MOVE_FREE_CAMERA(held, kReplayCamera_Farther, kReplayCamera_TurnRight);
    } else {
        int shiftHeld = held & PAD_LSHIFT;
        if (shiftHeld && (pressed & PAD_LSHIFT2)) {
            // to the first frame; while the replay runs these buttons only stop it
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
        } else if (shiftHeld && (pressed & PAD_RSHIFT2)) {
            // to the last frame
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
        } else if (!shiftHeld || (held & PAD_RSHIFT2)) {
            if ((pressed & PAD_LSHIFT2) || (held & PAD_LSHIFT2)) {
                // one frame back
                RepeatButton = PAD_LSHIFT2;
                if (repeat && repeat < 15) {
                    RepeatFrames = ++repeat;
                } else {
                    repeat = 0;
                }
                if (!repeat) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        if (cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                            gpBXAudio->ClearAndPurge(0);
                            if (pressed & PAD_LSHIFT2) {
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
            } else if ((pressed & PAD_RSHIFT2) || (held & PAD_RSHIFT2)) {
                // one frame on
                RepeatButton = PAD_RSHIFT2;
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
                            if (pressed & PAD_RSHIFT2) {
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
            } else if ((pressed & PAD_RSHIFT) || (held & PAD_RSHIFT)) {
                if (FullControls && !cAppMan::TheAppMan->Game->Replay->isEndOfPlayback()) {
                    if (!repeat || repeat >= 15) {
                        if (pressed & PAD_RSHIFT) {
                            playMoveSound();
                        }
                        command = kReplayCmd_Step;
                    }
                    RepeatButton = PAD_RSHIFT;
                    RepeatFrames = ++repeat;
                }
            } else if (pressed & PAD_TRIANGLE) {
                // deletes the camera change at this place
                if (FullControls) {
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
            } else if (pressed & PAD_CIRCLE) {
                // starts a highlight
                if (FullControls) {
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
            } else if (pressed & PAD_SQUARE) {
                // deletes the highlight at this place
                if (FullControls) {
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
            } else if (pressed & PAD_X) {
                // plays or stops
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
            } else if (pressed & PAD_START) {
                // nothing
            } else if (pressed & PAD_SELECT) {
                // the next camera; without the full controls the manual one is left out
                playMoveSound();
                gpBXAudio->PlayReplayCameraChange();
                nextReplayCamera(1);
                if (!FullControls && getReplayCameraMode() == kCameraMode_Manual) {
                    nextReplayCamera(1);
                }
                cAppMan::TheAppMan->Game->Replay->updateCameraCut(
                    cAppMan::TheAppMan->Game->Replay->PlaybackTick);
            } else if (pressed & (PAD_DPAD_RIGHT | PAD_DPAD_LEFT)) {
                // the camera goes to the next or previous rider
                if (cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated >= 2) {
                    playMoveSound();
                    cAppMan::TheAppMan->Game->Replay->applyCamera();
                    if (pressed & PAD_DPAD_RIGHT) {
                        moveReplayCamera(kReplayCamera_NextRider, 1.0f);
                    } else {
                        moveReplayCamera(kReplayCamera_PreviousRider, 1.0f);
                    }
                    gWorldTriggerManager->Update();
                    gpBXAudio->UpdateCrowdAnticipation(cAppMan::TheAppMan->Game->CurrentView);
                    cAppMan::TheAppMan->Game->Replay->updateCameraCut(
                        cAppMan::TheAppMan->Game->Replay->PlaybackTick);
                }
            } else if (pressed & PAD_LJOY_LEFT) {
                // to the highlight before this place
                if (FullControls) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        Playlist.clear();
                        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
                            Playlist.add(SaveInfo.Highlights[i]);
                        }
                        if (Playlist.count() > 0) {
                            if (Playlist.seekPrev(cAppMan::TheAppMan->Game->Replay->PlaybackTick)) {
                                playMoveSound();
                                command = kReplayCmd_PrevHighlight;
                                Playlist.seekPrev(cAppMan::TheAppMan->Game->Replay->PlaybackTick);
                                cAppMan::TheAppMan->Game->Replay->setPlaylist(&Playlist);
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
            } else if (pressed & PAD_LJOY_RIGHT) {
                // to the highlight after this place
                if (FullControls) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        Playlist.clear();
                        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
                            Playlist.add(SaveInfo.Highlights[i]);
                        }
                        if (Playlist.count() > 0) {
                            if (Playlist.seekNext(cAppMan::TheAppMan->Game->Replay->PlaybackTick)) {
                                playMoveSound();
                                command = kReplayCmd_NextHighlight;
                                cAppMan::TheAppMan->Game->Replay->setPlaylist(&Playlist);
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
            } else if (pressed & PAD_LJOY_UP) {
                // plays the highlights that aren't over yet, one after the other
                if (FullControls) {
                    if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        Playlist.clear();
                        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
                            cHighlight* highlight = SaveInfo.Highlights[i];
                            int end = highlight->Frame->FrameStartTick + highlight->Length;
                            int tick = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
                            if (end >= tick) {
                                Playlist.add(highlight);
                            }
                        }
                        if (Playlist.count() > 0) {
                            playMoveSound();
                            command = kReplayCmd_PlayPause;
                            Playlist.setCurrent(0);
                            cAppMan::TheAppMan->Game->Replay->setPlaylist(&Playlist);
                        }
                    } else {
                        command = kReplayCmd_Pause;
                        playMoveSound();
                        cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    }
                }
            } else if (pressed & PAD_LJOY_DOWN) {
                // stops playing the highlights
                if (FullControls && Playlist.count() > 0) {
                    cAppMan::TheAppMan->Game->Replay->setPlaylist(0);
                    if (!cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
                        playMoveSound();
                        command = kReplayCmd_Pause;
                    }
                }
            } else if (pressed & PAD_RJOY) {
                // adds a camera change at this place
                if (FullControls) {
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
    if ((held & REPLAY_CAMERA_STICK) && FullControls && getReplayCameraMode() == kCameraMode_Manual) {
        cAppMan::TheAppMan->Game->Replay->updateCameraCut(
            cAppMan::TheAppMan->Game->Replay->PlaybackTick);
    }
    if (command == kReplayCmd_None) {
        if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput()) {
            gpBXAudio->PauseAudio();
        }
    } else if (command == kReplayCmd_PlayPause) {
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
        ScrollTicks = 1;
    } else {
        ViewTicks = 1800;
        ScrollTicks = ViewTicks / 10;
    }
}
#undef MOVE_FREE_CAMERA
#endif

#ifdef SKIP_ASM
// Descriptive names: numPlayers is the number of players, and findPadPlayer sets the overlay's player to the one whose
// pad the menus read, or leaves it alone when there is none.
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
void cReplayControlOverlay::onShow(int view)
{
    Player = 0;
    FullControls = gGameData.Options.Settings.FullReplayControls == 1;
    findPadPlayer(this);
    int player = Player;
    if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
        cAppMan::TheAppMan->Game->Replay->Player = player;
    }
    cAppMan::TheAppMan->Game->Replay->applyCamera();
    Player = cAppMan::TheAppMan->Game->Replay->Player;
    cAppMan::TheAppMan->Game->Replay->fillSaveInfo(&SaveInfo);
    cAppMan::TheAppMan->Game->Replay->Cmd = kReplayCmd_FirstFrame;
    if (FullControls) {
        ControlsTop = 360.0f;
        FullTop = 105.0f;
        MaxPanelSize = kReplayPanel_Full;
        PanelSize = kReplayPanel_Controls;
    } else {
        FullTop = ControlsTop = 360.0f;
        MaxPanelSize = kReplayPanel_Controls;
        PanelSize = kReplayPanel_Hidden;
    }
    PanelRight = 640.0f;
    PanelLeft = 0.0f;
    PanelWidth = 640.0f;
    PanelCentre = 320.0f;
    IsDimmed = false;
    IsHidden = false;
    MarkStartTick = 0;
    ScrollOffset = 0;
    snapPanel();
}
#endif

INCLUDE_ASM("ui/replayoverlay", snapPanel__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::snapPanel()
{
    if (PanelSize == kReplayPanel_Full) {
        PanelTop = FullTop;
    } else if (PanelSize == kReplayPanel_Controls) {
        PanelTop = ControlsTop;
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
    if (PanelSize == kReplayPanel_Full) {
        rest = FullTop;
    } else if (PanelSize == kReplayPanel_Controls) {
        rest = ControlsTop;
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
void cReplayControlOverlay::onHide(int view)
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
    if (!cAppMan::TheAppMan->Game->LessonMan && !IsHidden) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
        graphics->SetDepthMask(0);
        tARGB shadow(0.43f, 1.0f, 1.0f, 1.0f);
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
        tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
        if (IsDimmed) {
            shadow = tARGB(0.25f, 0.4f, 0.4f, 0.4f);
            white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
            red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
            yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
        }
        // The panel; if dimmed the whole screen is dark.
        if (PanelMoving || PanelSize) {
            float width = getOverlayPicture(PICTURE_PANEL_CORNER)->Width;
            float height = getOverlayPicture(PICTURE_PANEL_CORNER)->Height;
            float scale = 340.0f / width;
            float top = PanelTop - 26.0f;
            float bottomEdge = height * 0.21f;
            float topEdge = height * 0.26f;
            float half = scale * width;
            float sideEdge = half * 0.455f;
            graphics->SetDrawLayer(REPLAY_LAYER_PANEL);
            if (IsDimmed) {
                gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
                drawPicture(PICTURE_PLAIN, 0.0f, 0.0f, 0, 640.0f, 480.0f);
                gShapeRenderer.setColour(0.5f, 0.5f, 0.5f, 0.5f);
            } else {
                gShapeRenderer.setColour(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
                drawPicture(PICTURE_PLAIN, PanelLeft, PanelTop, 0, PanelWidth, 480.0f - PanelTop);
                drawPicture(PICTURE_PLAIN, sideEdge + -20.0f, top + topEdge, 0, (half - sideEdge) * 2.0f,
                    height - bottomEdge - topEdge);
                gShapeRenderer.setColour(COLOUR_WHITE);
            }
            graphics->SetDrawLayer(REPLAY_LAYER_PANEL_CORNERS);
            drawPicture(PICTURE_PANEL_CORNER, -20.0f, top, PICTURE_UPSIDE_DOWN, scale, 1.0f);
            drawPicture(PICTURE_PANEL_CORNER, 320.0f, top, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN, scale, 1.0f);
        }
        graphics->SetDrawLayer(REPLAY_LAYER_CONTENTS);
        // The buttons to open and close the help, left of their text.
        if (!PanelMoving) {
            float width;
            if (PanelSize == MaxPanelSize) {
                width = MessageFont->textExtent(appText(kOVHelpOff), 0, 1.0f);
            } else {
                width = MessageFont->textExtent(appText(kOVHelpOn), 0, 1.0f);
            }
            graphics->SetDrawLayer(REPLAY_LAYER_BUTTONS);
            gShapeRenderer.setColour(shadow);
            drawPicture(PICTURE_DPAD, PanelRight - width - 42.0f, PanelTop - 43.0f, PICTURE_CENTRED, 1.0f, 1.0f);
            graphics->SetDrawLayer(REPLAY_LAYER_PRESSED);
            if (PanelSize == MaxPanelSize) {
                gShapeRenderer.setColour(white);
                drawPicture(PICTURE_DPAD_DOWN, PanelRight - width - 42.0f, PanelTop - 33.0f, PICTURE_CENTRED, 1.0f,
                            1.0f);
            } else {
                gShapeRenderer.setColour(white);
                drawPicture(PICTURE_DPAD_UP, PanelRight - width - 41.0f, PanelTop - 52.0f, PICTURE_CENTRED, 1.0f, 1.0f);
            }
        }
        graphics->SetDrawLayer(REPLAY_LAYER_CONTENTS);
        if (FullControls) {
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
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB yellow(1.0f, 0.953f, 0.729f, 0.106f);
        tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
        if (IsDimmed) {
            white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
            yellow = tARGB(0.5f, 0.4f, 0.4f, 0.0f);
            red = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        if (cAppMan::TheAppMan->Game->Replay->isEndOfPlayback()) {
            drawTitle(appText(kOVEOPTitle), REPLAY_LAYER_TITLE, 18.0f);
        } else {
            drawTitle(Title, REPLAY_LAYER_TITLE, 18.0f);
        }
        // The camera's kind and the rider it follows.
        if (PanelMoving || PanelSize) {
            int text;
            switch (getReplayCameraMode()) {
            case kCameraMode_Reverse:
                text = kOVCameraReverse;
                break;
            case kCameraMode_Board:
                text = kOVCameraBoard;
                break;
            case kCameraMode_Manual:
                text = kOVCameraManual;
                break;
            case kCameraMode_ChaseFar:
                text = kOVCameraChaseFar;
                break;
            case kCameraMode_ChaseOverHead:
                text = kOVCameraChaseOverHead;
                break;
            case kCameraMode_ChaseEyes:
                text = kOVCameraChaseEyes;
                break;
            case kCameraMode_Demo:
                text = kOVCameraDemo;
                break;
            case kCameraMode_ManualTarget:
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
            graphics->SetDrawLayer(REPLAY_LAYER_CAMERA_TEXT);
            if (text == -1) {
                TitleFont->textShadowed(scale, 20.0f, top, "Artist");
            } else {
                TitleFont->textShadowed(scale, 20.0f, top, appText(text));
            }
            float yaw;
            float pitch;
            float distance;
            float fieldOfView;
            int rider = 0;
            getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &rider);
            const char* name = gGameData.getRoster()->Entries[rider].Name;
            TitleFont->textExtent(name, 0, scale);
            TitleFont->textCentred(scale, 320.0f, top, name);
        }
        // That yaw highlight is being marked.
        if (Marking) {
            gShapeRenderer.setColour(red);
            float x = PanelLeft + PanelWidth - 71.0f;
            float y = PanelTop - 28.0f;
            cFont* font = cAppMan::TheAppMan->MenuFont;
            font->textShadowed(0.9f, x, y, appText(kReplayRecord));
        }
        // The message, as long as it fades.
        if (MessageAlpha > 0.0f) {
            gShapeRenderer.setColour(MessageAlpha, 1.0f, 1.0f, 1.0f);
            float width = MessageFont->textExtent(appText(MessageText), 0, 1.0f);
            float x = PanelLeft + (PanelRight - PanelLeft) * 0.5f - width * 0.5f;
            float y = PanelTop + -2.0f;
            MessageFont->textShadowed(1.0f, x, y, appText(MessageText));
        }
        // What up and down on the pad do: show or hide the help.
        if (!PanelMoving) {
            gShapeRenderer.setColour(yellow);
            if (PanelSize == MaxPanelSize) {
                float x = PanelRight - 20.0f;
                float y = PanelTop - 49.0f;
                MessageFont->textRight(1.0f, x, y, appText(kOVHelpOff));
            } else {
                float x = PanelRight - 20.0f;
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
    if (PanelMoving || PanelSize) {
        beginTimelineView();
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        int now = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
        tARGB red(0.7f, 1.0f, 0.0f, 0.0f);
        tARGB cyan(0.7f, 1.0f, 1.0f, 0.0f);
        tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
        tARGB grey(1.0f, 0.2f, 0.2f, 0.2f);
        tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
        if (IsDimmed) {
            white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
            red = tARGB(0.7f, 0.4f, 0.0f, 0.0f);
            cyan = tARGB(0.7f, 0.4f, 0.4f, 0.0f);
            yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
            marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
        // Keep the tick that is played in view.
        if (ViewStart + ViewTicks < now) {
            ScrollOffset = 1 - ScrollTicks;
            ViewStart = now - (ViewTicks - ScrollTicks);
        } else if (now < ViewStart) {
            ViewStart = now - ScrollTicks;
            ScrollOffset = ScrollTicks - 1;
        }
        int last = SaveInfo.Length - ViewTicks;
        if (last < ViewStart) {
            ViewStart = last;
            ScrollOffset = 0;
        }
        if (ViewStart < 0) {
            ViewStart = 0;
            ScrollOffset = 0;
        }
        int first = ViewStart + ScrollOffset;
        int i;
        bool atHighlight = false;
        // The timeline is a box of 358.4 with 15 to spare at each end, in a view of 512 x 448 (the overlay counts in
        // 640 x 480).
        float height = getOverlayPicture(PICTURE_BOX_FILLING)->Height * 0.85f;
        float y = PanelTop * (448.0f / 480.0f) + 68.92308f;
        float half = height * 0.5f - 1.0f;
        float left = PanelCentre * 0.8f + 15.0f - 179.2f;
        gShapeRenderer.setColour(white);
        drawBox(BOX_FILLING, PanelCentre * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(yellow);
        // The highlights as yellow bars.
        for (i = 0; i < SaveInfo.NumHighlights; i++) {
            int start = SaveInfo.Highlights[i]->Frame->FrameStartTick;
            int end = start + SaveInfo.Highlights[i]->Length;
            int to = first + ViewTicks;
            if (first < end && start < to) {
                int from = first < start ? start : first;
                if (end < to) {
                    to = end;
                }
                drawBox(BOX_FILLING, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                    static_cast<float>(to - from) / ViewTicks * 328.4f, height);
            }
            if (SaveInfo.Highlights[i]->Frame->FrameStartTick == now) {
                atHighlight = true;
            }
        }
        // The highlight being marked, up to now.
        if (FullControls && Marking) {
            gShapeRenderer.setColour(marked);
            int from = first < MarkStartTick ? MarkStartTick : first;
            int tick = cAppMan::TheAppMan->Game->Replay->PlaybackTick;
            int to = first + ViewTicks;
            if (tick < to) {
                to = tick;
            }
            drawBox(BOX_FILLING, left + static_cast<float>(from - first) / ViewTicks * 328.4f, y - height * 0.5f,
                static_cast<float>(to - from) / ViewTicks * 328.4f, height);
        }
        if (FullControls) {
            // The camera's cuts as pins above the box; the one at this tick can be changed.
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
        // The recorded frames as grey lines.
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
        drawBox(BOX_FRAME, PanelCentre * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
        // The place that is played, in another colour at the start of a highlight.
        if (now >= first && now <= first + ViewTicks) {
            float x = left + (static_cast<float>(now) - static_cast<float>(first)) / ViewTicks * 328.4f;
            if (atHighlight) {
                gShapeRenderer.setColour(cyan);
            } else {
                gShapeRenderer.setColour(red);
            }
            x -= 2.0f;
            y -= half + 2.0f;
            float scale = 7.0f / getOverlayPicture(PICTURE_BOX_FILLING)->Width;
            drawPicture(PICTURE_BOX_FILLING, x - 1.0f, y - 4.0f, 0, scale, 1.2f);
        }
        endTimelineView();
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", showMessage__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::showMessage(int textId)
{
    MessageText = textId;
    MessageAlpha = 1.0f;
    MessageFrames = 60;
}
#endif

// Descriptive name: the width of the line that stands for the whole replay.
#define TIMELINE_WIDTH 409.6f

INCLUDE_ASM("ui/replayoverlay", drawTimeline__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::drawTimeline()
{
    if (PanelMoving || PanelSize) {
        beginTimelineView();
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB cyan(0.7f, 1.0f, 1.0f, 0.0f);
        tARGB red(0.8f, 1.0f, 0.0f, 0.0f);
        tARGB marked(0.5f, 1.0f, 0.0f, 0.0f);
        tARGB yellow(1.0f, 1.0f, 0.8784314f, 0.13725491f);
        if (IsDimmed) {
            white = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
            red = tARGB(1.0f, 0.4f, 0.0f, 0.0f);
            yellow = tARGB(1.0f, 0.4f, 0.4f, 0.0f);
            marked = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        float now = static_cast<int>(cAppMan::TheAppMan->Game->Replay->PlaybackTick);
        float total = SaveInfo.Length;
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        float left = PanelCentre * 0.8f - TIMELINE_WIDTH * 0.5f;
        float y = PanelTop * (448.0f / 480.0f) + 26.046511f;
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        gShapeRenderer.setColour(white);
        drawBox(BOX_FILLING, left, y, TIMELINE_WIDTH, 9.0f);
        graphics->SetTexture(-1, 0);
        // A mark for each cut of the camera.
        if (FullControls) {
            for (int i = 1; i < SaveInfo.CameraTrack->count(); i++) {
                int tick = SaveInfo.CameraTrack->getTick(i);
                if (cAppMan::TheAppMan->Game->Replay->isPlaybackInput() &&
                    tick == cAppMan::TheAppMan->Game->Replay->PlaybackTick) {
                    gShapeRenderer.setColour(cyan);
                } else {
                    gShapeRenderer.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                }
                float x = left + tick / total * TIMELINE_WIDTH;
                gShapeRenderer.drawLine(x, y - 6.0f, x, y);
                x += 1.0f;
                gShapeRenderer.drawLine(x, y - 6.0f, x, y);
            }
        }
        float progress = now / total;
        gShapeRenderer.setColour(yellow);
        bool atHighlight = false;
        // The highlights, and the one that is being marked.
        for (int i = 0; i < SaveInfo.NumHighlights; i++) {
            float start = SaveInfo.Highlights[i]->Frame->FrameStartTick;
            float length = static_cast<unsigned int>(SaveInfo.Highlights[i]->Length);
            float offset = start / total * TIMELINE_WIDTH;
            if (start + length > SaveInfo.Length) {
                length = SaveInfo.Length - start;
            }
            drawBox(BOX_FILLING, left + offset, y, length / total * TIMELINE_WIDTH, 9.0f);
            if (static_cast<int>(SaveInfo.Highlights[i]->Frame->FrameStartTick) == now) {
                atHighlight = true;
            }
        }
        if (FullControls && Marking) {
            gShapeRenderer.setColour(marked);
            int length = cAppMan::TheAppMan->Game->Replay->PlaybackTick - MarkStartTick;
            drawBox(BOX_FILLING, left + MarkStartTick / total * TIMELINE_WIDTH, y, length / total * TIMELINE_WIDTH, 9.0f);
        }
        gShapeRenderer.setColour(white);
        drawBox(BOX_FRAME, left, y, TIMELINE_WIDTH, 9.0f);
        // Where the playback is.
        if (atHighlight) {
            gShapeRenderer.setColour(cyan);
        } else {
            gShapeRenderer.setColour(red);
        }
        float offset = progress * TIMELINE_WIDTH;
        float scale = 5.0f / getOverlayPicture(PICTURE_BOX_FILLING)->Width;
        drawPicture(PICTURE_BOX_FILLING, left + offset - 2.0f, y - 4.0f, 0, scale, 0.6f);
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
    if (IsDimmed) {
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
    graphics->SetDrawLayer(REPLAY_LAYER_BUTTONS);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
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
    // Three columns of two rows, each a button with its text on the left.
    float y0 = PanelTop + 35.0f;
    float y1 = PanelTop + 83.0f;
    drawPicture(PICTURE_X, pictureX0, y0, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(PICTURE_START, pictureX0, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(PICTURE_SELECT, pictureX1, y0 - 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(PICTURE_DPAD_LEFT, pictureX1 - 10.0f, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(PICTURE_DPAD_RIGHT, pictureX1 + 10.0f, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(PICTURE_RSHIFT2, pictureX2, y0 + 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    drawPicture(PICTURE_LSHIFT2, pictureX2, y1 + 1.0f, PICTURE_CENTRED, 1.0f, 1.0f);
    gShapeRenderer.setColour(shadow);
    drawPicture(PICTURE_DPAD, pictureX1, y1, PICTURE_CENTRED, 1.0f, 1.0f);
    gShapeRenderer.setColour(white);
    y0 -= shift;
    y1 -= shift;
    graphics->SetDrawLayer(REPLAY_LAYER_CONTENTS);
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
    if (PanelTop >= ControlsTop) {
        return;
    }
    tARGB lineColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB textColour(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB pictureColour(1.0f, 1.0f, 1.0f, 1.0f);
    if (IsDimmed) {
        lineColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        textColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
        pictureColour = tARGB(0.2f, 0.8f, 0.8f, 0.8f);
    }
    float centre = 320.0f;
    float scale = 0.9f;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(REPLAY_LAYER_CONTENTS);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(pictureColour);
    float top = PanelTop + 70.0f;
    if (cAppMan::TheAppMan->Language == kLanguageGerman) {
        scale = 0.7605f;
    } else if (cAppMan::TheAppMan->Language == kLanguageFrench) {
        scale = 0.7605f;
    }
    // The pad's pictures.
    int i;
    for (i = 0; i < NUM_HELP_PICTURES; i++) {
        graphics->SetDrawLayer(REPLAY_LAYER_BUTTONS);
        drawPicture(kReplayHelpPictures[i].Picture, centre + kReplayHelpPictures[i].X, top + kReplayHelpPictures[i].Y,
            PICTURE_CENTRED, 1.0f, 1.0f);
    }
    // What each button does.
    graphics->SetDrawLayer(REPLAY_LAYER_CONTENTS);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    for (i = 0; i < NUM_HELP_TEXTS; i++) {
        float offset = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, scale);
        if (kReplayHelpTexts[i].Align == BUTTON_TEXT_CENTRED) {
            offset *= 0.5f;
        } else if (kReplayHelpTexts[i].Align == BUTTON_TEXT_FROM_X) {
            offset = 0.0f;
        }
        gShapeRenderer.setColour(textColour);
        float x = centre + kReplayHelpTexts[i].X - offset;
        float y = top + kReplayHelpTexts[i].Y;
        MessageFont->textShadowed(scale, x, y, appText(kReplayHelpTexts[i].Text));
    }
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    // The lines from the texts to the pad: down from a centred text, else to the side and then up or down.
    gShapeRenderer.setColour(lineColour);
    for (i = 0; i < NUM_HELP_TEXTS; i++) {
        if (kReplayHelpTexts[i].Length > 0.0f) {
            float x;
            float y;
            float end;
            if (kReplayHelpTexts[i].Align == BUTTON_TEXT_CENTRED) {
                x = centre + kReplayHelpTexts[i].X;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * scale + 5.0f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(PICTURE_PLAIN, x, y, 0, 3.0f, kReplayHelpTexts[i].Length);
            } else if (kReplayHelpTexts[i].Align == BUTTON_TEXT_FROM_X) {
                x = centre + kReplayHelpTexts[i].X - 2.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * scale * 0.4f;
                end = x - kReplayHelpTexts[i].Length;
                drawPicture(PICTURE_PLAIN, x, y, PICTURE_FROM_RIGHT, kReplayHelpTexts[i].Length, 3.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, scale);
                    tOverlayPicture* picture =
                        static_cast<tOverlayPicture*>(getOverlayPicture(kReplayHelpTexts[i].Picture));
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].DrawFlags == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 7.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 2.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X + (width + 7.0f);
                        pictureY =
                            top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.5f - picture->Height * 0.5f;
                    }
                    drawPicture(kReplayHelpTexts[i].Picture, pictureX, pictureY, kReplayHelpTexts[i].DrawFlags, 0.65f,
                        0.65f);
                }
            } else {
                x = centre + kReplayHelpTexts[i].X + 4.0f;
                y = top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * scale * 0.4f;
                end = x + kReplayHelpTexts[i].Length;
                drawPicture(PICTURE_PLAIN, x, y, 0, kReplayHelpTexts[i].Length, 3.0f);
                if (kReplayHelpTexts[i].Picture != -1) {
                    float width = MessageFont->textExtent(appText(kReplayHelpTexts[i].Text), 0, scale);
                    tOverlayPicture* picture =
                        static_cast<tOverlayPicture*>(getOverlayPicture(kReplayHelpTexts[i].Picture));
                    float pictureX;
                    float pictureY;
                    if (kReplayHelpTexts[i].DrawFlags == 0) {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Width * 0.4f + 10.0f);
                        pictureY = top + kReplayHelpTexts[i].Y + 4.0f;
                    } else {
                        pictureX = centre + kReplayHelpTexts[i].X - (width + picture->Height * 0.4f + 10.0f);
                        pictureY =
                            top + kReplayHelpTexts[i].Y + MessageFont->MaxCharHeight * 0.5f - picture->Height * 0.5f;
                    }
                    drawPicture(kReplayHelpTexts[i].Picture, pictureX, pictureY, kReplayHelpTexts[i].DrawFlags, 0.65f,
                        0.65f);
                }
            }
            if (kReplayHelpTexts[i].Drop != 0.0f) {
                float drop = EA::Math::fAbs(kReplayHelpTexts[i].Drop);
                if (kReplayHelpTexts[i].Drop < 0.0f) {
                    y += kReplayHelpTexts[i].Drop;
                    if (kReplayHelpTexts[i].Align == BUTTON_TEXT_UP_TO_X) {
                        drawPicture(PICTURE_PLAIN, end - 3.0f, y, PICTURE_MIRRORED | PICTURE_ON_SIDE, drop, 3.0f);
                    } else {
                        drawPicture(PICTURE_PLAIN, end, y, PICTURE_ON_SIDE, drop, 3.0f);
                    }
                } else {
                    drawPicture(PICTURE_PLAIN, end, y, PICTURE_ON_SIDE, drop, 3.0f);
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
    OverlayState = REPLAY_OVERLAY_LEAVING;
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
        case REPLAY_OVERLAY_SAVING:
            update();
            if (isManagerDone()) {
                setState(REPLAY_OVERLAY_MENU);
            }
            break;
        case REPLAY_OVERLAY_MENU:
            updateMenu();
            break;
        case REPLAY_OVERLAY_ASKING_TO_LEAVE:
            updateQuitMessage();
            break;
        case REPLAY_OVERLAY_PLAYING:
        case REPLAY_OVERLAY_RESUMING:
        case REPLAY_OVERLAY_LEAVING:
            break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", onShow__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onShow(int view)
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
    writeSetSize(kReplayFileSize);
    writeSetFileType(kMCFileType_Replay);
    PreviousRider = cAppMan::TheAppMan->Game->Views[0].Camera->getRider();
    static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->MinFlipWait = 2;
}
#endif

INCLUDE_ASM("ui/replayoverlay", onHide__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::onHide(int view)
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
        case REPLAY_OVERLAY_RESUMING:
            setBlocking(false, false);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->undim();
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->unhide();
            gpBXAudio->ResumeAudio();
            startFade();
            state = REPLAY_OVERLAY_PLAYING;
            break;
        case REPLAY_OVERLAY_PLAYING: {
            // The first view shows the replay of the chosen player's rider.
            mSave = true;
            setBlocking(false, false);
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
            cBoarder* rider = (cAppMan::TheAppMan->Game->Views + view)->Camera->getRider();
            cAppMan::TheAppMan->Game->Views[0].Camera->setRider(rider);
            if (!cAppMan::TheAppMan->Game->Replay->EndReplay) {
                cAppMan::TheAppMan->Game->useOneView();
            }
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayReplayControl, -1);
            gpBXAudio->STREAM_Purge(SOUND_STREAM_AMBIENCE);
            gpBXAudio->STREAM_Purge(SOUND_STREAM_NARRATOR);
            gpBXAudio->BANKMONITOR_DestroyAll();
            gpBXAudio->StartEvent();
            gpBXAudio->PauseAudio();
            startFade();
            break;
        }
        case REPLAY_OVERLAY_SAVING:
            setBlocking(false, true);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->hide();
            ManagerStart();
            startFade();
            break;
        case REPLAY_OVERLAY_MENU:
            setBlocking(false, true);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->unhide();
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->dim();
            SelectedLine = REPLAY_MENU_EXIT;
            gpBXAudio->PauseAudio();
            startFade();
            break;
        case REPLAY_OVERLAY_LEAVING:
            setBlocking(false, true);
            if (!cAppMan::TheAppMan->Game->Replay->Loaded) {
                cAppMan::TheAppMan->Game->Replay->stopReplay();
            }
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayReplay, -1);
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayReplayControl, -1);
            // On to the overlay that asked for the replay, or out of the race.
            if (NextOverlay != -1) {
                cAppMan::TheAppMan->Game->OverlayMan->showOverlay(NextOverlay, -1);
                gpBXAudio->STREAM_Purge(SOUND_STREAM_AMBIENCE);
                gpBXAudio->STREAM_Purge(SOUND_STREAM_NARRATOR);
                gpBXAudio->BANKMONITOR_DestroyAll();
                gpBXAudio->ResumeAudio();
                gpBXAudio->MUSIC_Stop();
            } else {
                cAppMan::TheAppMan->Game->IsLeaving = 1;
            }
            startFade();
            break;
        case REPLAY_OVERLAY_ASKING_TO_LEAVE: {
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

INCLUDE_ASM("ui/replayoverlay", openMenu__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::openMenu(int pad)
{
    if (OverlayState == REPLAY_OVERLAY_PLAYING &&
        (!gOverlayInputPad->Connected || cAppMan::TheAppMan->Pads->GetPad(pad) == gOverlayInputPad)) {
        playConfirmSound();
        setState(REPLAY_OVERLAY_MENU);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", renderBack__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::renderBack()
{
    switch (OverlayState) {
        case REPLAY_OVERLAY_MENU:
            drawReplayMenu();
            break;
        case REPLAY_OVERLAY_SAVING:
            drawManager();
            break;
        case REPLAY_OVERLAY_ASKING_TO_LEAVE:
            drawBackdrop(220.0f, cAppMan::TheAppMan->GraphicsMan->GetDrawLayer() - 1);
            drawPromptMessage();
            break;
        case REPLAY_OVERLAY_PLAYING:
        case REPLAY_OVERLAY_RESUMING:
        case REPLAY_OVERLAY_LEAVING:
            break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateMenu__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::updateMenu()
{
    int pressed = getInput();
    if (pressed & PAD_START) {
        playBackSound();
        setState(REPLAY_OVERLAY_RESUMING);
    } else if (pressed & PAD_TRIANGLE) {
        playBackSound();
        setState(REPLAY_OVERLAY_RESUMING);
    } else if (pressed & PAD_X) {
        if (SelectedLine == REPLAY_MENU_SAVE) {
            playConfirmSound();
            setState(REPLAY_OVERLAY_SAVING);
            static_cast<cReplayControlOverlay*>(
                cAppMan::TheAppMan->Game->OverlayMan->getReplayControlOverlay())->hide();
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playConfirmSound();
            if (cAppMan::TheAppMan->Game->Replay->Loaded) {
                setState(REPLAY_OVERLAY_ASKING_TO_LEAVE);
            } else {
                setState(REPLAY_OVERLAY_LEAVING);
            }
        } else {
            playBackSound();
            setState(REPLAY_OVERLAY_RESUMING);
        }
    } else if (pressed & PAD_UP) {
        if (SelectedLine == REPLAY_MENU_CONTINUE) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_EXIT;
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_SAVE;
        }
    } else if (pressed & PAD_DOWN) {
        if (SelectedLine == REPLAY_MENU_SAVE) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_EXIT;
        } else if (SelectedLine == REPLAY_MENU_EXIT) {
            playMoveSound();
            SelectedLine = REPLAY_MENU_CONTINUE;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", updateQuitMessage__14cReplayOverlay);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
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
    if (answer == ANSWER_ACCEPT) {
        setState(REPLAY_OVERLAY_LEAVING);
    } else if (answer == ANSWER_CANCEL) {
        setState(REPLAY_OVERLAY_MENU);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", drawReplayMenu__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::drawReplayMenu()
{
    const unsigned short* texts[3];
    bool flags[] = {true, true, true};
    texts[REPLAY_MENU_SAVE] = appText(kOVMenuSaveReplay);
    texts[REPLAY_MENU_EXIT] = appText(kOVExitReplay);
    texts[REPLAY_MENU_CONTINUE] = appText(kPauseMainContinue);
    drawBackdrop(165.0f, REPLAY_LAYER_MENU);
    drawMenu(320.0f, 240.0f, MENU_CENTRED_X | MENU_CENTRED_Y, 0, 0.92f, texts, 3, SelectedLine, PICTURE_X, 1, 1, flags);
    drawTitle(appText(kOVReplayMenu), REPLAY_LAYER_MENU_TITLE, 155.0f);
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
    roster->Checksum = 0; // counts as 0 in the sum
    roster->Checksum = MEM_checksum(roster, sizeof(tRaceRoster));
    getProductCode(product, 0x10);
    if (mFileType == kMCFileType_Replay) {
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

INCLUDE_ASM("ui/replayoverlay", playMove__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", playBack__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", playConfirm__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", setNextOverlay__14cReplayOverlayi);

INCLUDE_ASM("ui/replayoverlay", getReplayOverlay__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _$_14cReplayOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$14cReplayOverlay$16cBackdropOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$14cReplayOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", __tf14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", unhide__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", undim__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", hide__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", dim__21cReplayControlOverlay);

INCLUDE_RODATA("ui/replayoverlay", D_00394870);

INCLUDE_ASM("ui/replayoverlay", __tf21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0858);

INCLUDE_ASM("ui/replayoverlay", func_001F0878);

INCLUDE_ASM("ui/replayoverlay", func_001F08B8);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "ui/replayoverlay.h"

tButtonListPicture kReplayHelpPictures[NUM_HELP_PICTURES] = {
    { 18.0f, 155.0f, PICTURE_START },
    { -18.0f, 155.0f, PICTURE_SELECT },
    { 28.0f, 185.0f, PICTURE_STICK },
    { -28.0f, 185.0f, PICTURE_STICK },
    { -68.0f, 155.0f, PICTURE_DPAD },
    { 56.0f, 155.0f, PICTURE_SQUARE },
    { 94.0f, 155.0f, PICTURE_CIRCLE },
    { 75.0f, 136.0f, PICTURE_TRIANGLE },
    { 75.0f, 175.0f, PICTURE_X },
    { -64.0f, 42.0f, PICTURE_LSHIFT2 },
    { -64.0f, 72.0f, PICTURE_LSHIFT },
    { 75.0f, 42.0f, PICTURE_RSHIFT2 },
    { 75.0f, 72.0f, PICTURE_RSHIFT },
};
tButtonListText kReplayHelpTexts[NUM_HELP_TEXTS] = {
    { -108.0f, 64.0f, kOVReplayButton1, BUTTON_TEXT_UP_TO_X, 20.0f, 0.0f, -1, 0 },
    { 118.0f, 64.0f, kOVReplayButton2, BUTTON_TEXT_FROM_X, 21.0f, 0.0f, -1, 0 },
    { -108.0f, 36.0f, kOVReplayButton3, BUTTON_TEXT_UP_TO_X, 20.0f, 0.0f, -1, 0 },
    { 118.0f, 36.0f, kOVReplayButton4, BUTTON_TEXT_FROM_X, 21.0f, 0.0f, -1, 0 },
    { -108.0f, 92.0f, kOVReplayButton5, BUTTON_TEXT_UP_TO_X, 85.0f, 48.0f, -1, 0 },
    { 16.0f, 101.0f, kOVReplayButton6, BUTTON_TEXT_CENTRED, 26.0f, 0.0f, -1, 0 },
    { -108.0f, 120.0f, kOVReplayButton7, BUTTON_TEXT_UP_TO_X, 35.0f, 7.0f, -1, 0 },
    { -108.0f, 176.0f, kOVReplayButton8, BUTTON_TEXT_UP_TO_X, 38.0f, -7.0f, -1, 0 },
    { -108.0f, 148.0f, kOVReplayButton9, BUTTON_TEXT_UP_TO_X, 13.0f, 0.0f, -1, 0 },
    { -108.0f, 232.0f, kOVReplayButton10, BUTTON_TEXT_UP_TO_X, 77.0f, -34.0f, PICTURE_ARROWS, 0x10 },
    { 118.0f, 187.0f, kOVReplayButton11, BUTTON_TEXT_FROM_X, 62.0f, -29.0f, -1, 0 },
    { 118.0f, 114.0f, kOVReplayButton14, BUTTON_TEXT_FROM_X, 42.0f, 4.0f, -1, 0 },
    { 118.0f, 139.0f, kOVReplayButton12, BUTTON_TEXT_FROM_X, 11.0f, 0.0f, -1, 0 },
    { 118.0f, 163.0f, kOVReplayButton13, BUTTON_TEXT_FROM_X, 29.0f, 0.0f, -1, 0 },
    { 55.0f, 211.0f, kOVReplayButton15, BUTTON_TEXT_FROM_X, 28.0f, -16.0f, -1, 0 },
    { -108.0f, 204.0f, kOVReplayButton16, BUTTON_TEXT_UP_TO_X, 20.0f, 28.0f, PICTURE_ARROWS, 0 },
    { 55.0f, 235.0f, kOVReplayButton17, BUTTON_TEXT_FROM_X, 28.0f, -22.0f, PICTURE_ARROWS, 0x10 },
    { 55.0f, 259.0f, kOVReplayButton18, BUTTON_TEXT_FROM_X, 28.0f, -21.0f, PICTURE_ARROWS, 0 },
};
// Nothing refers to it.
int D_0033F390[2] = { 0 };
