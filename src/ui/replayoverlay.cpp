// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif

#ifdef SKIP_ASM
#pragma implementation "replayoverlay.h"
#include "ui/replayoverlay.h"
#include "camera/camcontrol.h"
#include "input/padcache.h"
#include "main/lessonman.h"
#include "math/eamath.h"
#include "main/gamedata.h"
#include "sound/bxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "stdio.h"
#include "ui/overlayman_callees.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/camera.h"
#include "replay/replay.h"
#include "_Unknown/tu_00196128.h"
#include "render/ps2graphicsman.h"
#include "render/font.h"
#include "render/unknown337fe8.h"
// The interface defaults this file's static initialiser sets up (0x001F04B8); the colours come first in retail.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

extern tUnknown33F0B0 D_0033F0B0[13];
extern tUnknown33F150 D_0033F150[18];
#endif

INCLUDE_ASM("ui/replayoverlay", __21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::cReplayControlOverlay()
{
    func_0017CC80(Unknown3F0, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEB8));
    Unknown348 = D_00337C58->Unknown60;
    Unknown34C = D_00337C58->Unknown5C;
    tRect extent;
    Unknown348->textExtent(Unknown3F0, &extent, 1.0f);
    Unknown370 = extent.W;
    Unknown374 = Unknown348->MaxCharHeight;
    Unknown464 = 0;
    Unknown484 = -1;
    Unknown488 = 1;
    Unknown48C = 1;
    Unknown490 = 0;
    Unknown494 = 0;
    Unknown46C = 0;
    Unknown470 = 0;
    Unknown4A4 = false;
    Unknown478 = 0.0f;
    Unknown47C = 0;
    Unknown480 = 0;
    Unknown4A8 = false;
}
#endif

INCLUDE_ASM("ui/replayoverlay", _$_21cReplayControlOverlay);
#ifdef SKIP_ASM
cReplayControlOverlay::~cReplayControlOverlay()
{
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001A88F8__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001A88F8()
{
    if (!D_003381E0) {
        return;
    }
    func_001EC728();
    if (Unknown478 > 0.0f) {
        if (Unknown47C > 0) {
            Unknown47C--;
        } else {
            Unknown478 -= 0.016f;
            if (Unknown478 < 0.0f) {
                Unknown478 = 0.0f;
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
    if (D_00337C58->Unknown730->Unknown40->isPlaybackStart()) {
        return;
    }
    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
        Unknown4A0 = false;
    }
    if (D_00337C58->Unknown730->Unknown40->isInstantPlayback()) {
        return;
    }
    int command = 0;
    int pressed = D_003381E0->Unknown10 & ~D_003381E0->Unknown0C;
    int held = D_003381E0->Unknown10;
    int repeat = Unknown490;
    Unknown490 = 0;
    if (Unknown494) {
        pressed &= Unknown494 | 0x1E00200;
        held &= Unknown494 | 0x1E00200;
    }
    if (!(held & Unknown494)) {
        repeat = 0;
    }
    Unknown494 = 0;
    if (pressed & 1) {
        if (Unknown488 < Unknown48C) {
            D_00343050->func_00214428();
            Unknown4A4 = true;
            Unknown488++;
        }
    } else if (pressed & 2) {
        if (Unknown488 > 0) {
            D_00343050->func_00214428();
            Unknown4A4 = true;
            Unknown488--;
        }
    }
    if (held & 0x200000) {
        if (func_001786C0() == 8) {
            if (held & 0x200) {
                func_00178BE8(6, 1.0f);
            } else {
                func_00178BE8(2, 1.0f);
            }
        }
    } else if (held & 0x400000) {
        if (func_001786C0() == 8) {
            if (held & 0x200) {
                func_00178BE8(7, 1.0f);
            } else {
                func_00178BE8(3, 1.0f);
            }
        }
    } else if (held & 0x1000000) {
        if (func_001786C0() == 8) {
            if (held & 0x200) {
                func_00178BE8(8, 1.0f);
            } else {
                func_00178BE8(0, 1.0f);
            }
        }
    } else if (held & 0x800000) {
        if (func_001786C0() == 8) {
            if (held & 0x200) {
                func_00178BE8(9, 1.0f);
            } else {
                func_00178BE8(1, 1.0f);
            }
        }
    } else {
        int frameStep = held & 0x200;
        if (frameStep && (pressed & 0x1000)) {
            D_00343050->func_00228D10(0);
            D_00337C58->Unknown730->Unknown40->func_00191B18(0);
            if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                if (D_00337C58->Unknown730->Unknown40->Unknown34) {
                    func_001A8648();
                    command = 1;
                }
            } else {
                func_001A8648();
                command = 7;
            }
        } else if (frameStep && (pressed & 0x2000)) {
            D_00343050->func_00228D10(0);
            D_00337C58->Unknown730->Unknown40->func_00191B18(0);
            if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                if (!D_00337C58->Unknown730->Unknown40->isEndOfPlayback() &&
                    D_00337C58->Unknown730->Unknown40->Unknown34 != D_00337C58->Unknown730->Unknown40->Unknown2C) {
                    func_001A8648();
                    command = 2;
                }
            } else {
                func_001A8648();
                command = 7;
            }
        } else if (!frameStep || (held & 0x2000)) {
            if ((pressed & 0x1000) || (held & 0x1000)) {
                Unknown494 = 0x1000;
                if (repeat && repeat < 15) {
                    Unknown490 = ++repeat;
                } else {
                    repeat = 0;
                }
                if (!repeat) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        if (D_00337C58->Unknown730->Unknown40->Unknown34) {
                            D_00343050->func_00228D10(0);
                            if (pressed & 0x1000) {
                                func_001A8648();
                            }
                            command = 3;
                            Unknown490 = 1;
                        }
                    } else {
                        func_001A8648();
                        command = 7;
                        Unknown494 = 0;
                    }
                }
            } else if ((pressed & 0x2000) || (held & 0x2000)) {
                Unknown494 = 0x2000;
                if (repeat && repeat < 15) {
                    Unknown490 = ++repeat;
                } else {
                    repeat = 0;
                }
                if (!repeat) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        if (D_00337C58->Unknown730->Unknown40->Unknown34 != D_00337C58->Unknown730->Unknown40->Unknown2C) {
                            D_00343050->func_00228D10(0);
                            if (pressed & 0x2000) {
                                func_001A8648();
                            }
                            command = 4;
                            Unknown490 = 1;
                        }
                    } else {
                        func_001A8648();
                        command = 7;
                        Unknown494 = 0;
                    }
                }
            } else if ((pressed & 0x400) || (held & 0x400)) {
                if (Unknown4A8 && !D_00337C58->Unknown730->Unknown40->isEndOfPlayback()) {
                    if (!repeat || repeat >= 15) {
                        if (pressed & 0x400) {
                            func_001A8648();
                        }
                        command = 5;
                    }
                    Unknown494 = 0x400;
                    Unknown490 = ++repeat;
                }
            } else if (pressed & 0x20) {
                if (Unknown4A8) {
                    D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        if (!D_00337C58->Unknown730->Unknown40->Unknown34) {
                            func_001A8648();
                            func_001EDED0(0x15B);
                        } else if (D_00337C58->Unknown730->Unknown40->func_00190CB8(D_00337C58->Unknown730->Unknown40->Unknown34)) {
                            func_001A8648();
                            func_001EDED0(0x14F);
                        }
                    } else {
                        func_001A8648();
                        command = 7;
                    }
                }
            } else if (pressed & 0x40) {
                if (Unknown4A8) {
                    D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        if (!D_00337C58->Unknown730->Unknown40->isEndOfPlayback()) {
                            int result = D_00337C58->Unknown730->Unknown40->func_001921E0();
                            if (result == 1) {
                                func_001A8648();
                                command = 8;
                                Unknown4A0 = result;
                                Unknown46C = D_00337C58->Unknown730->Unknown40->Unknown34;
                            } else if (!D_00337C58->Unknown730->Unknown40->func_001921E0()) {
                                func_001A8648();
                                func_001EDED0(0x16D);
                            }
                        }
                    } else {
                        func_001A8648();
                        command = 7;
                    }
                }
            } else if (pressed & 0x10) {
                if (Unknown4A8) {
                    D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        if (D_00337C58->Unknown730->Unknown40->func_001925F8()) {
                            func_001A8648();
                            func_001EDED0(0x16C);
                        }
                    } else {
                        func_001A8648();
                        command = 7;
                    }
                }
            } else if (pressed & 0x800) {
                if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                    if (!D_00337C58->Unknown730->Unknown40->isEndOfPlayback()) {
                        command = 6;
                        func_001A8648();
                        D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    }
                } else {
                    command = 7;
                    func_001A8648();
                    D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                }
            } else if (pressed & 0x80) {
                // nothing
            } else if (pressed & 0x100) {
                func_001A8648();
                D_00343050->func_00214650();
                func_00178680(1);
                if (!Unknown4A8 && func_001786C0() == 8) {
                    func_00178680(1);
                }
                D_00337C58->Unknown730->Unknown40->func_00190C70(D_00337C58->Unknown730->Unknown40->Unknown34);
            } else if (pressed & 0xC) {
                if (D_00337C58->Unknown730->Unknown1C->Unknown88 >= 2) {
                    func_001A8648();
                    D_00337C58->Unknown730->Unknown40->func_00190C28();
                    if (pressed & 4) {
                        func_00178BE8(4, 1.0f);
                    } else {
                        func_00178BE8(5, 1.0f);
                    }
                    gWorldTriggerManager->Update();
                    D_00343050->func_00215370(D_00337C58->Unknown730->CurrentView);
                    D_00337C58->Unknown730->Unknown40->func_00190C70(D_00337C58->Unknown730->Unknown40->Unknown34);
                }
            } else if (pressed & 0x100000) {
                if (Unknown4A8) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        Unknown430.func_00195690();
                        for (int i = 0; i < Unknown378.SlotCount; i++) {
                            Unknown430.func_001955B8(Unknown378.Slots[i]);
                        }
                        if (Unknown430.count() > 0) {
                            if (Unknown430.func_00195510(D_00337C58->Unknown730->Unknown40->Unknown34)) {
                                func_001A8648();
                                command = 10;
                                Unknown430.func_00195510(D_00337C58->Unknown730->Unknown40->Unknown34);
                                D_00337C58->Unknown730->Unknown40->func_00191B18(&Unknown430);
                            }
                        } else {
                            D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                        }
                    } else {
                        command = 7;
                        func_001A8648();
                        D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    }
                }
            } else if (pressed & 0x80000) {
                if (Unknown4A8) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        Unknown430.func_00195690();
                        for (int i = 0; i < Unknown378.SlotCount; i++) {
                            Unknown430.func_001955B8(Unknown378.Slots[i]);
                        }
                        if (Unknown430.count() > 0) {
                            if (Unknown430.func_001954B8(D_00337C58->Unknown730->Unknown40->Unknown34)) {
                                func_001A8648();
                                command = 9;
                                D_00337C58->Unknown730->Unknown40->func_00191B18(&Unknown430);
                            }
                        } else {
                            D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                        }
                    } else {
                        command = 7;
                        func_001A8648();
                        D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    }
                }
            } else if (pressed & 0x20000) {
                if (Unknown4A8) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        Unknown430.func_00195690();
                        for (int i = 0; i < Unknown378.SlotCount; i++) {
                            cUnknown193A78* slot = Unknown378.Slots[i];
                            int end = slot->Unknown00->Unknown20 + slot->Unknown04;
                            int tick = D_00337C58->Unknown730->Unknown40->Unknown34;
                            if (end >= tick) {
                                Unknown430.func_001955B8(slot);
                            }
                        }
                        if (Unknown430.count() > 0) {
                            func_001A8648();
                            command = 6;
                            Unknown430.func_001955E0(0);
                            D_00337C58->Unknown730->Unknown40->func_00191B18(&Unknown430);
                        }
                    } else {
                        command = 7;
                        func_001A8648();
                        D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    }
                }
            } else if (pressed & 0x40000) {
                if (Unknown4A8 && Unknown430.count() > 0) {
                    D_00337C58->Unknown730->Unknown40->func_00191B18(0);
                    if (!D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        func_001A8648();
                        command = 7;
                    }
                }
            } else if (pressed & 0x8000) {
                if (Unknown4A8) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
                        if (D_00337C58->Unknown730->Unknown40->func_00190C88()) {
                            if (D_00337C58->Unknown730->Unknown40->func_00190C40(D_00337C58->Unknown730->Unknown40->Unknown34)) {
                                func_001A8648();
                                func_001EDED0(0x149);
                            }
                        } else {
                            func_001A8648();
                            func_001EDED0(0x153);
                        }
                    } else {
                        command = 7;
                    }
                }
            }
        }
    }
    if ((held & 0x1E00000) && Unknown4A8 && func_001786C0() == 8) {
        D_00337C58->Unknown730->Unknown40->func_00190C70(D_00337C58->Unknown730->Unknown40->Unknown34);
    }
    if (command == 0) {
        if (D_00337C58->Unknown730->Unknown40->isPlaybackInput()) {
            D_00343050->PauseAudio();
        }
    } else if (command == 6) {
        D_00343050->ResumeAudio();
    } else {
        D_00343050->PauseAudio();
    }
    if (command) {
        D_00337C58->Unknown730->Unknown40->Unknown28 = command;
    }
    D_00337C58->Unknown730->Unknown40->func_00191D88(&Unknown378);
    if (Unknown378.Unknown04 > 0 && Unknown378.Unknown04 < 1800) {
        Unknown460 = Unknown378.Unknown04;
        Unknown468 = 1;
    } else {
        Unknown460 = 1800;
        Unknown468 = Unknown460 / 10;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive names: numPlayers is the number of players, and findPadPlayer sets the overlay's player to the one whose
// pad the menus read, or leaves it alone when there is none. Written in place, the two func_001C0050 are at 94.5% and
// 93.1%; with these they match.
inline int numPlayers()
{
    return D_00337C58->Unknown730->Unknown1C->getNumPlayers();
}

inline void findPadPlayer(cReplayControlOverlay* overlay)
{
    for (int i = 0; i < numPlayers(); i++) {
        if (D_00337C58->Unknown730->Unknown1C->Unknown8C[i]->Unknown870->Pad ==
            D_003381E0) {
            overlay->Unknown484 = i;
            return;
        }
    }
}

inline void findPadPlayer(cReplayOverlay* overlay)
{
    for (int i = 0; i < numPlayers(); i++) {
        if (D_00337C58->Unknown730->Unknown1C->Unknown8C[i]->Unknown870->Pad ==
            D_003381E0) {
            overlay->Unknown448 = i;
            return;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001C0050__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001C0050(int arg)
{
    Unknown484 = 0;
    Unknown4A8 = D_0032B390.Options.Unknown16B4 == 1;
    findPadPlayer(this);
    int player = Unknown484;
    if (!D_00337C58->Unknown730->Unknown40->Loaded) {
        D_00337C58->Unknown730->Unknown40->Unknown24 = player;
    }
    D_00337C58->Unknown730->Unknown40->func_00190C28();
    Unknown484 = D_00337C58->Unknown730->Unknown40->Unknown24;
    D_00337C58->Unknown730->Unknown40->func_00191D88(&Unknown378);
    D_00337C58->Unknown730->Unknown40->Unknown28 = 1;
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
    Unknown35C = 0.0f;
    Unknown364 = 640.0f;
    Unknown36C = 320.0f;
    Unknown49C = false;
    Unknown498 = false;
    Unknown46C = 0;
    Unknown474 = 0;
    func_001EC6E8();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EC6E8__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EC6E8()
{
    if (Unknown488 == 2) {
        Unknown350 = Unknown358;
    } else if (Unknown488 == 1) {
        Unknown350 = Unknown354;
    } else {
        Unknown350 = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EC728__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EC728()
{
    float target = Unknown350;
    Unknown4A4 = false;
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
    if (Unknown350 != target) {
        if (Unknown350 < target) {
            Unknown350 += 6.0f;
            if (Unknown350 > target) {
                Unknown350 = target;
            }
        } else {
            Unknown350 -= 6.0f;
            if (Unknown350 < target) {
                Unknown350 = target;
            }
        }
        Unknown4A4 = true;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001C0048__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001C0048(int arg)
{
    if (!D_00337C58->Unknown730->Unknown40->Loaded) {
        func_001785C0(0, 0);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001C0060__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001C0060()
{
    if (!D_00337C58->Unknown730->LessonMan && !Unknown498) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->func_001E9418(3);
        graphics->func_001E9338(1, 0);
        graphics->func_001E94E8(0);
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
        if (Unknown4A4 || Unknown488) {
            float width = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown04;
            float height = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08;
            float scale = 340.0f / width;
            float top = Unknown350 - 26.0f;
            float bottomEdge = height * 0.21f;
            float topEdge = height * 0.26f;
            float half = scale * width;
            float sideEdge = half * 0.455f;
            graphics->func_001E9458(0xA);
            if (Unknown49C) {
                D_00337FE8.setColour(0.8f, 0.1f, 0.1f, 0.1f);
                func_001C0068(-5, 0.0f, 0.0f, 0, 640.0f, 480.0f);
                D_00337FE8.setColour(0.5f, 0.5f, 0.5f, 0.5f);
            } else {
                D_00337FE8.func_0014EEE8(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
                func_001C0068(-5, Unknown35C, Unknown350, 0, Unknown364, 480.0f - Unknown350);
                func_001C0068(-5, sideEdge + -20.0f, top + topEdge, 0, (half - sideEdge) * 2.0f, height - bottomEdge - topEdge);
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            graphics->func_001E9458(0xC);
            func_001C0068(0x37, -20.0f, top, 2, scale, 1.0f);
            func_001C0068(0x37, 320.0f, top, 3, scale, 1.0f);
        }
        graphics->func_001E9458(0xD);
        if (!Unknown4A4) {
            float width;
            if (Unknown488 == Unknown48C) {
                width = Unknown348->textExtent(appText(0x16A), 0, 1.0f);
            } else {
                width = Unknown348->textExtent(appText(0x16B), 0, 1.0f);
            }
            graphics->func_001E9458(0xE);
            D_00337FE8.func_0014EEE8(shadow);
            func_001C0068(0x61, Unknown360 - width - 42.0f, Unknown350 - 43.0f, 0x60, 1.0f, 1.0f);
            graphics->func_001E9458(0xF);
            if (Unknown488 == Unknown48C) {
                D_00337FE8.func_0014EEE8(white);
                func_001C0068(0x65, Unknown360 - width - 42.0f, Unknown350 - 33.0f, 0x60, 1.0f, 1.0f);
            } else {
                D_00337FE8.func_0014EEE8(white);
                func_001C0068(0x64, Unknown360 - width - 41.0f, Unknown350 - 52.0f, 0x60, 1.0f, 1.0f);
            }
        }
        graphics->func_001E9458(0xD);
        if (Unknown4A8) {
            func_001EDEF0();
            func_001ED490();
            func_001ECEA0();
            func_001EEE00();
        } else {
            func_001ECEA0();
            func_001EE720();
        }
        graphics->func_001E94E8(1);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001ECEA0__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001ECEA0()
{
    if (!D_00337C58->Unknown730->LessonMan) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->func_001E9418(3);
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB yellow(1.0f, 0.953f, 0.729f, 0.106f);
        tARGB red(1.0f, 1.0f, 0.0f, 0.0f);
        if (Unknown49C) {
            white = tARGB(0.5f, 0.4f, 0.4f, 0.4f);
            yellow = tARGB(0.5f, 0.4f, 0.4f, 0.0f);
            red = tARGB(0.5f, 0.4f, 0.0f, 0.0f);
        }
        if (D_00337C58->Unknown730->Unknown40->isEndOfPlayback()) {
            func_001A9928(appText(0xEBA), 6, 18.0f);
        } else {
            func_001A9928(Unknown3F0, 6, 18.0f);
        }
        if (Unknown4A4 || Unknown488) {
            int text;
            switch (func_001786C0()) {
            case 1:
                text = 0x152;
                break;
            case 2:
                text = 0x14A;
                break;
            case 8:
                text = 0x151;
                break;
            case 5:
                text = 0x14C;
                break;
            case 6:
                text = 0x14E;
                break;
            case 3:
                text = 0x14B;
                break;
            case 7:
                text = 0x150;
                break;
            case 10:
                text = -1;
                break;
            default:
                text = 0x14D;
                break;
            }
            D_00337FE8.func_0014EEE8(white);
            float scale = 0.63f;
            float top = Unknown350 + -47.0f;
            D_00337FE8.func_0014EEE8(yellow);
            graphics->func_001E9458(0x11);
            if (text == -1) {
                Unknown34C->func_0019D3F0(scale, 20.0f, top, "Artist");
            } else {
                Unknown34C->func_0019D568(scale, 20.0f, top, appText(text));
            }
            float a;
            float b;
            float c;
            float d;
            int rider = 0;
            func_00178968(&a, &b, &c, &d, &rider);
            const char* name = D_0032B390.getRoster()->Entries[rider].Name;
            Unknown34C->textExtent(name, 0, scale);
            Unknown34C->func_0019D6E0(scale, 320.0f, top, name);
        }
        if (Unknown4A0) {
            D_00337FE8.func_0014EEE8(red);
            float x = Unknown35C + Unknown364 - 71.0f;
            float y = Unknown350 - 28.0f;
            cFont* font = D_00337C58->Unknown60;
            font->func_0019D568(0.9f, x, y, appText(0xDEC));
        }
        if (Unknown478 > 0.0f) {
            D_00337FE8.setColour(Unknown478, 1.0f, 1.0f, 1.0f);
            float width = Unknown348->textExtent(appText(Unknown480), 0, 1.0f);
            float x = Unknown35C + (Unknown360 - Unknown35C) * 0.5f - width * 0.5f;
            float y = Unknown350 + -2.0f;
            Unknown348->func_0019D568(1.0f, x, y, appText(Unknown480));
        }
        if (!Unknown4A4) {
            D_00337FE8.func_0014EEE8(yellow);
            if (Unknown488 == Unknown48C) {
                float x = Unknown360 - 20.0f;
                float y = Unknown350 - 49.0f;
                Unknown348->func_0019D868(1.0f, x, y, appText(0x16A));
            } else {
                float x = Unknown360 - 20.0f;
                float y = Unknown350 - 49.0f;
                Unknown348->func_0019D868(1.0f, x, y, appText(0x16B));
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001ED490__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001ED490()
{
    if (Unknown4A4 || Unknown488) {
        func_001EE660();
        tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
        int now = D_00337C58->Unknown730->Unknown40->Unknown34;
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
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->func_001E9418(3);
        graphics->func_001E9338(1, 0);
        if (Unknown464 + Unknown460 < now) {
            Unknown474 = 1 - Unknown468;
            Unknown464 = now - (Unknown460 - Unknown468);
        } else if (now < Unknown464) {
            Unknown464 = now - Unknown468;
            Unknown474 = Unknown468 - 1;
        }
        int last = Unknown378.Unknown04 - Unknown460;
        if (last < Unknown464) {
            Unknown464 = last;
            Unknown474 = 0;
        }
        if (Unknown464 < 0) {
            Unknown464 = 0;
            Unknown474 = 0;
        }
        int first = Unknown464 + Unknown474;
        int i;
        bool atSlot = false;
        float height = static_cast<tOverlayPicture*>(func_001C0020(0x2A))->Unknown08 * 0.85f;
        float y = Unknown350 * (448.0f / 480.0f) + 68.92308f;
        float half = height * 0.5f - 1.0f;
        float left = Unknown36C * 0.8f + 15.0f - 179.2f;
        D_00337FE8.func_0014EEE8(white);
        func_001A9F80(1, Unknown36C * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0014EEE8(yellow);
        for (i = 0; i < Unknown378.SlotCount; i++) {
            int start = Unknown378.Slots[i]->Unknown00->Unknown20;
            int end = start + Unknown378.Slots[i]->Unknown04;
            int to = first + Unknown460;
            if (first < end && start < to) {
                int from = first < start ? start : first;
                if (end < to) {
                    to = end;
                }
                func_001A9F80(1, left + static_cast<float>(from - first) / Unknown460 * 328.4f, y - height * 0.5f, static_cast<float>(to - from) / Unknown460 * 328.4f, height);
            }
            if (Unknown378.Slots[i]->Unknown00->Unknown20 == now) {
                atSlot = true;
            }
        }
        if (Unknown4A8 && Unknown4A0) {
            D_00337FE8.func_0014EEE8(marked);
            int from = first < Unknown46C ? Unknown46C : first;
            int tick = D_00337C58->Unknown730->Unknown40->Unknown34;
            int to = first + Unknown460;
            if (tick < to) {
                to = tick;
            }
            func_001A9F80(1, left + static_cast<float>(from - first) / Unknown460 * 328.4f, y - height * 0.5f, static_cast<float>(to - from) / Unknown460 * 328.4f, height);
        }
        if (Unknown4A8) {
            graphics->SetTexture(-1, 0);
            for (i = 0; i < Unknown378.Unknown74->count(); i++) {
                int tick = Unknown378.Unknown74->func_001953A0(i);
                if (first + Unknown460 < tick) {
                    break;
                }
                if (tick >= first) {
                    if (D_00337C58->Unknown730->Unknown40->isPlaybackInput() && tick == D_00337C58->Unknown730->Unknown40->Unknown34) {
                        D_00337FE8.func_0014EEE8(cyan);
                    } else {
                        D_00337FE8.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                    }
                    float x = static_cast<int>(left + static_cast<float>(tick - first) / Unknown460 * 328.4f);
                    D_00337FE8.func_0019C1E8(x, y - (half + 6.0f), x, y - half);
                    D_00337FE8.func_0019C1E8(x + 1.0f, y - (half + 6.0f), x + 1.0f, y - half);
                    D_00337FE8.func_0019B108(x - 1.0f, y - (half + 6.0f + 4.0f), 4.0f, 4.0f);
                }
            }
        }
        D_00337FE8.func_0014EEE8(grey);
        for (i = 0; i < Unknown378.FrameCount; i++) {
            int tick = Unknown378.FrameTicks[i];
            if (first + Unknown460 < tick) {
                break;
            }
            if (tick >= first) {
                float x = left + static_cast<float>(tick - first) / Unknown460 * 328.4f;
                D_00337FE8.func_0019C1E8(x, y - half, x, y + half);
                D_00337FE8.func_0019C1E8(x + 1.0f, y - half, x + 1.0f, y + half);
            }
        }
        D_00337FE8.func_0014EEE8(white);
        func_001A9F80(2, Unknown36C * 0.8f - 179.2f, y - height * 0.5f, 358.4f, height);
        if (now >= first && now <= first + Unknown460) {
            float x = left + (static_cast<float>(now) - static_cast<float>(first)) / Unknown460 * 328.4f;
            if (atSlot) {
                D_00337FE8.func_0014EEE8(cyan);
            } else {
                D_00337FE8.func_0014EEE8(red);
            }
            x -= 2.0f;
            y -= half + 2.0f;
            float scale = 7.0f / static_cast<tOverlayPicture*>(func_001C0020(0x2A))->Unknown04;
            func_001C0068(0x2A, x - 1.0f, y - 4.0f, 0, scale, 1.2f);
        }
        func_001EE6E8();
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EDED0__21cReplayControlOverlayi);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EDED0(int value)
{
    Unknown480 = value;
    Unknown478 = 1.0f;
    Unknown47C = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EDEF0__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EDEF0()
{
    if (Unknown4A4 || Unknown488) {
        func_001EE660();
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
        float now = static_cast<int>(D_00337C58->Unknown730->Unknown40->Unknown34);
        float total = Unknown378.Unknown04;
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        float left = Unknown36C * 0.8f - 204.8f;
        float y = Unknown350 * (448.0f / 480.0f) + 26.046511f;
        graphics->func_001E9418(3);
        D_00337FE8.func_0014EEE8(white);
        func_001A9F80(1, left, y, 409.6f, 9.0f);
        graphics->SetTexture(-1, 0);
        if (Unknown4A8) {
            for (int i = 1; i < Unknown378.Unknown74->count(); i++) {
                int tick = Unknown378.Unknown74->func_001953A0(i);
                if (D_00337C58->Unknown730->Unknown40->isPlaybackInput() && tick == D_00337C58->Unknown730->Unknown40->Unknown34) {
                    D_00337FE8.func_0014EEE8(cyan);
                } else {
                    D_00337FE8.setColour(0.8f, 1.0f, 0.0f, 0.0f);
                }
                float x = left + tick / total * 409.6f;
                D_00337FE8.func_0019C1E8(x, y - 6.0f, x, y);
                x += 1.0f;
                D_00337FE8.func_0019C1E8(x, y - 6.0f, x, y);
            }
        }
        float progress = now / total;
        D_00337FE8.func_0014EEE8(yellow);
        bool atSlot = false;
        for (int i = 0; i < Unknown378.SlotCount; i++) {
            float start = Unknown378.Slots[i]->Unknown00->Unknown20;
            float length = static_cast<unsigned int>(Unknown378.Slots[i]->Unknown04);
            float offset = start / total * 409.6f;
            if (start + length > Unknown378.Unknown04) {
                length = Unknown378.Unknown04 - start;
            }
            func_001A9F80(1, left + offset, y, length / total * 409.6f, 9.0f);
            if (static_cast<int>(Unknown378.Slots[i]->Unknown00->Unknown20) == now) {
                atSlot = true;
            }
        }
        if (Unknown4A8 && Unknown4A0) {
            D_00337FE8.func_0014EEE8(marked);
            int length = D_00337C58->Unknown730->Unknown40->Unknown34 - Unknown46C;
            func_001A9F80(1, left + Unknown46C / total * 409.6f, y, length / total * 409.6f, 9.0f);
        }
        D_00337FE8.func_0014EEE8(white);
        func_001A9F80(2, left, y, 409.6f, 9.0f);
        if (atSlot) {
            D_00337FE8.func_0014EEE8(cyan);
        } else {
            D_00337FE8.func_0014EEE8(red);
        }
        float offset = progress * 409.6f;
        float scale = 5.0f / static_cast<tOverlayPicture*>(func_001C0020(0x2A))->Unknown04;
        func_001C0068(0x2A, left + offset - 2.0f, y - 4.0f, 0, scale, 0.6f);
        func_001EE6E8();
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EE660__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EE660()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 512.0f, 448.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EE6E8__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EE6E8()
{
    D_00337C58->Unknown724->PopViewport();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EE720__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EE720()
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
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(0xE);
    graphics->func_001E9418(3);
    D_00337FE8.func_0014EEE8(white);
    float shift = Unknown348->MaxCharHeight * 0.5f;
    if (D_00337C58->Unknown58 == kLanguageJapanese) {
        shift -= 1.0f;
        textX1 = 190.0f;
        textX2 = 450.0f;
        pictureX0 = 150.0f;
        pictureX1 = 375.0f;
        pictureX2 = 570.0f;
    }
    float y0 = Unknown350 + 35.0f;
    float y1 = Unknown350 + 83.0f;
    func_001C0068(0x74, pictureX0, y0, 0x60, 1.0f, 1.0f);
    func_001C0068(0x6B, pictureX0, y1, 0x60, 1.0f, 1.0f);
    func_001C0068(0x6A, pictureX1, y0 - 1.0f, 0x60, 1.0f, 1.0f);
    func_001C0068(0x62, pictureX1 - 10.0f, y1, 0x60, 1.0f, 1.0f);
    func_001C0068(0x63, pictureX1 + 10.0f, y1, 0x60, 1.0f, 1.0f);
    func_001C0068(0x71, pictureX2, y0 + 1.0f, 0x60, 1.0f, 1.0f);
    func_001C0068(0x6F, pictureX2, y1 + 1.0f, 0x60, 1.0f, 1.0f);
    D_00337FE8.func_0014EEE8(shadow);
    func_001C0068(0x61, pictureX1, y1, 0x60, 1.0f, 1.0f);
    D_00337FE8.func_0014EEE8(white);
    y0 -= shift;
    y1 -= shift;
    graphics->func_001E9458(0xD);
    {
        float x = textX0 - Unknown348->textExtent(appText(0x1A9), 0, 0.85f);
        Unknown348->func_0019D568(0.85f, x, y0, appText(0x1A9));
    }
    {
        float x = textX0 - Unknown348->textExtent(appText(0x1B4), 0, 0.85f);
        Unknown348->func_0019D568(0.85f, x, y1, appText(0x1B4));
    }
    {
        float x = textX1 - Unknown348->textExtent(appText(0x1B3), 0, 0.85f);
        Unknown348->func_0019D568(0.85f, x, y0, appText(0x1B3));
    }
    {
        float x = textX1 - Unknown348->textExtent(appText(0x1B7), 0, 0.85f);
        Unknown348->func_0019D568(0.85f, x, y1, appText(0x1B7));
    }
    {
        float x = textX2 - Unknown348->textExtent(appText(0x1B2), 0, 0.85f);
        Unknown348->func_0019D568(0.85f, x, y0, appText(0x1B2));
    }
    {
        float x = textX2 - Unknown348->textExtent(appText(0x1B1), 0, 0.85f);
        Unknown348->func_0019D568(0.85f, x, y1, appText(0x1B1));
    }
    const char* start = "START";
    const char* select = "SELECT";
    Unknown348->func_0019D3F0(0.7f, pictureX0 - Unknown348->textExtent(start, 0, 0.7f) * 0.5f, y1 + 20.0f, start);
    Unknown348->func_0019D3F0(0.7f, pictureX1 - Unknown348->textExtent(select, 0, 0.8f) * 0.5f, y0 + 20.0f, select);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EEE00__21cReplayControlOverlay);
#ifdef SKIP_ASM
void cReplayControlOverlay::func_001EEE00()
{
    if (Unknown350 >= Unknown354) {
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
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(0xD);
    graphics->func_001E9418(3);
    D_00337FE8.func_0014EEE8(pictureColour);
    float top = Unknown350 + 70.0f;
    if (D_00337C58->Unknown58 == kLanguageGerman) {
        scale = 0.7605f;
    } else if (D_00337C58->Unknown58 == kLanguageFrench) {
        scale = 0.7605f;
    }
    int i;
    for (i = 0; i < 13; i++) {
        graphics->func_001E9458(0xE);
        func_001C0068(D_0033F0B0[i].Picture, centre + D_0033F0B0[i].X, top + D_0033F0B0[i].Y, 0x60, 1.0f, 1.0f);
    }
    graphics->func_001E9458(0xD);
    graphics->func_001E9418(3);
    for (i = 0; i < 18; i++) {
        float offset = Unknown348->textExtent(appText(D_0033F150[i].Text), 0, scale);
        if (D_0033F150[i].Align == 0) {
            offset *= 0.5f;
        } else if (D_0033F150[i].Align == 1) {
            offset = 0.0f;
        }
        D_00337FE8.func_0014EEE8(textColour);
        float x = centre + D_0033F150[i].X - offset;
        float y = top + D_0033F150[i].Y;
        Unknown348->func_0019D568(scale, x, y, appText(D_0033F150[i].Text));
    }
    graphics->func_001E9418(3);
    D_00337FE8.func_0014EEE8(lineColour);
    for (i = 0; i < 18; i++) {
        if (D_0033F150[i].Length > 0.0f) {
            float x;
            float y;
            float end;
            if (D_0033F150[i].Align == 0) {
                x = centre + D_0033F150[i].X;
                y = top + D_0033F150[i].Y + Unknown348->MaxCharHeight * scale + 5.0f;
                end = x + D_0033F150[i].Length;
                func_001C0068(-5, x, y, 0, 3.0f, D_0033F150[i].Length);
            } else if (D_0033F150[i].Align == 1) {
                x = centre + D_0033F150[i].X - 2.0f;
                y = top + D_0033F150[i].Y + Unknown348->MaxCharHeight * scale * 0.4f;
                end = x - D_0033F150[i].Length;
                func_001C0068(-5, x, y, 8, D_0033F150[i].Length, 3.0f);
                if (D_0033F150[i].Picture != -1) {
                    float width = Unknown348->textExtent(appText(D_0033F150[i].Text), 0, scale);
                    tOverlayPicture* picture = static_cast<tOverlayPicture*>(func_001C0020(D_0033F150[i].Picture));
                    float pictureX;
                    float pictureY;
                    if (D_0033F150[i].Unknown1C == 0) {
                        pictureX = centre + D_0033F150[i].X + (width + 7.0f);
                        pictureY = top + D_0033F150[i].Y + 2.0f;
                    } else {
                        pictureX = centre + D_0033F150[i].X + (width + 7.0f);
                        pictureY = top + D_0033F150[i].Y + Unknown348->MaxCharHeight * 0.5f - picture->Unknown08 * 0.5f;
                    }
                    func_001C0068(D_0033F150[i].Picture, pictureX, pictureY, D_0033F150[i].Unknown1C, 0.65f, 0.65f);
                }
            } else {
                x = centre + D_0033F150[i].X + 4.0f;
                y = top + D_0033F150[i].Y + Unknown348->MaxCharHeight * scale * 0.4f;
                end = x + D_0033F150[i].Length;
                func_001C0068(-5, x, y, 0, D_0033F150[i].Length, 3.0f);
                if (D_0033F150[i].Picture != -1) {
                    float width = Unknown348->textExtent(appText(D_0033F150[i].Text), 0, scale);
                    tOverlayPicture* picture = static_cast<tOverlayPicture*>(func_001C0020(D_0033F150[i].Picture));
                    float pictureX;
                    float pictureY;
                    if (D_0033F150[i].Unknown1C == 0) {
                        pictureX = centre + D_0033F150[i].X - (width + picture->Unknown04 * 0.4f + 10.0f);
                        pictureY = top + D_0033F150[i].Y + 4.0f;
                    } else {
                        pictureX = centre + D_0033F150[i].X - (width + picture->Unknown08 * 0.4f + 10.0f);
                        pictureY = top + D_0033F150[i].Y + Unknown348->MaxCharHeight * 0.5f - picture->Unknown08 * 0.5f;
                    }
                    func_001C0068(D_0033F150[i].Picture, pictureX, pictureY, D_0033F150[i].Unknown1C, 0.65f, 0.65f);
                }
            }
            if (D_0033F150[i].Drop != 0.0f) {
                float drop = EA::Math::fAbs(D_0033F150[i].Drop);
                if (D_0033F150[i].Drop < 0.0f) {
                    y += D_0033F150[i].Drop;
                    if (D_0033F150[i].Align == 2) {
                        func_001C0068(-5, end - 3.0f, y, 0x11, drop, 3.0f);
                    } else {
                        func_001C0068(-5, end, y, 0x10, drop, 3.0f);
                    }
                } else {
                    func_001C0068(-5, end, y, 0x10, drop, 3.0f);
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
    Unknown438 = 5;
    Unknown440 = -1;
    Unknown448 = -1;
    Unknown444 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001A88F8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001A88F8()
{
    switch (Unknown438) {
        case 0:
            update();
            if (isManagerDone()) {
                func_001EF990(2);
            }
            break;
        case 2:
            func_001EFEF0();
            break;
        case 4:
            func_001F00C8();
            break;
        case 1:
        case 3:
        case 5:
            break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001C0050__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001C0050(int arg)
{
    Unknown448 = 0;
    findPadPlayer(this);
    int player = Unknown448;
    if (!D_00337C58->Unknown730->Unknown40->Loaded) {
        D_00337C58->Unknown730->Unknown40->Unknown24 = player;
    }
    D_00337C58->Unknown730->Unknown40->func_00190C28();
    Unknown448 = D_00337C58->Unknown730->Unknown40->Unknown24;
    D_00337C58->Unknown730->Unknown40->func_00193D30();
    ManagerGainState();
    Unknown440 = -1;
    writeSetSize(0x80000);
    writeSetFileType(0);
    Unknown444 = D_00337C58->Unknown730->Views[0].Unknown10->func_00174008();
    D_00337C58->Unknown724->MinFlipWait = 2;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001C0048__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001C0048(int arg)
{
    ManagerLoseState();
    if (!D_00337C58->Unknown730->Unknown40->EndReplay) {
        func_00181D50(D_00337C58->Unknown730);
    }
    D_00337C58->Unknown730->Views[0].Unknown10->func_00173C50(Unknown444);
    D_00337C58->Unknown724->MinFlipWait = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EF990__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EF990(int state)
{
    switch (state) {
        case 3:
            func_001C0128(0, 0);
            static_cast<cReplayControlOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C40())->func_001F07E0();
            static_cast<cReplayControlOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C40())->func_001F07D8();
            D_00343050->ResumeAudio();
            func_00174C30();
            state = 1;
            break;
        case 1: {
            mSave = true;
            func_001C0128(0, 0);
            func_001785C0(1, Unknown448);
            D_00337C58->Unknown730->Views[0].Unknown10->func_00175EB8(1);
            if (D_00337C58->Unknown730->Unknown40->Loaded) {
                if (!D_0032B390.Options.Unknown16B4) {
                    D_00337C58->Unknown730->Unknown40->func_00190C70(0);
                }
                D_00337C58->Unknown730->Unknown40->func_00190C28();
            } else {
                D_00337C58->Unknown730->Unknown40->func_00190C28();
                D_00337C58->Unknown730->Unknown40->func_00191B60(0);
            }
            int view = D_0032B390.func_00166550(
                D_00337C58->Unknown730->Unknown1C->Unknown8C[Unknown448]->Unknown464->Unknown65);
            // The rider the view's camera follows, named for the match (98.1% without it).
            cBoarder* rider = (D_00337C58->Unknown730->Views + view)->Unknown10->func_00174008();
            D_00337C58->Unknown730->Views[0].Unknown10->func_00173C50(rider);
            if (!D_00337C58->Unknown730->Unknown40->EndReplay) {
                D_00337C58->Unknown730->func_00181D60();
            }
            D_00337C58->Unknown730->Unknown38->func_001A7848(5, -1);
            D_00343050->STREAM_Purge(2);
            D_00343050->STREAM_Purge(0);
            D_00343050->BANKMONITOR_DestroyAll();
            D_00343050->func_00215288();
            D_00343050->PauseAudio();
            func_00174C30();
            break;
        }
        case 0:
            func_001C0128(0, 1);
            static_cast<cReplayControlOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C40())->func_001F07E8();
            ManagerStart();
            func_00174C30();
            break;
        case 2:
            func_001C0128(0, 1);
            static_cast<cReplayControlOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C40())->func_001F07D8();
            static_cast<cReplayControlOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C40())->func_001F07F8();
            Unknown43C = 1;
            D_00343050->PauseAudio();
            func_00174C30();
            break;
        case 5:
            func_001C0128(0, 1);
            if (!D_00337C58->Unknown730->Unknown40->Loaded) {
                D_00337C58->Unknown730->Unknown40->func_00191BE0();
            }
            D_00337C58->Unknown730->Unknown38->func_001A7860(9, -1);
            D_00337C58->Unknown730->Unknown38->func_001A7860(5, -1);
            if (Unknown440 != -1) {
                D_00337C58->Unknown730->Unknown38->func_001A7848(Unknown440, -1);
                D_00343050->STREAM_Purge(2);
                D_00343050->STREAM_Purge(0);
                D_00343050->BANKMONITOR_DestroyAll();
                D_00343050->ResumeAudio();
                D_00343050->MUSIC_Stop();
            } else {
                D_00337C58->Unknown730->Unknown54 = 1;
            }
            func_00174C30();
            break;
        case 4: {
            const unsigned short* line0 = appText(0x161);
            const unsigned short* line1 = appText(0x146);
            const unsigned short* prompt0 = appText(0x1D6);
            func_001AA090(line0, line1, prompt0, 0, appText(0x188));
            break;
        }
    }
    Unknown438 = state;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EFDB0__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EFDB0(int pad)
{
    if (Unknown438 == 1 && (!D_003381E0->Unknown04 || D_00337C58->Pads->GetPad(pad) == D_003381E0)) {
        func_001A8668();
        func_001EF990(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001C0060__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001C0060()
{
    switch (Unknown438) {
        case 2:
            func_001F01E8();
            break;
        case 0:
            func_001CF628();
            break;
        case 4:
            func_001A9BB8(220.0f, D_00337C58->Unknown724->func_001E9448() - 1);
            func_001AA268();
            break;
        case 1:
        case 3:
        case 5:
            break;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EFEF0__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EFEF0()
{
    int pressed = func_001D3B00();
    if (pressed & 0x80) {
        func_001A8658();
        func_001EF990(3);
    } else if (pressed & 0x20) {
        func_001A8658();
        func_001EF990(3);
    } else if (pressed & 0x800) {
        if (Unknown43C == 0) {
            func_001A8668();
            func_001EF990(0);
            static_cast<cReplayControlOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7C40())->func_001F07E8();
        } else if (Unknown43C == 1) {
            func_001A8668();
            if (D_00337C58->Unknown730->Unknown40->Loaded) {
                func_001EF990(4);
            } else {
                func_001EF990(5);
            }
        } else {
            func_001A8658();
            func_001EF990(3);
        }
    } else if (pressed & 0x20001) {
        if (Unknown43C == 2) {
            func_001A8648();
            Unknown43C = 1;
        } else if (Unknown43C == 1) {
            func_001A8648();
            Unknown43C = 0;
        }
    } else if (pressed & 0x40002) {
        if (Unknown43C == 0) {
            func_001A8648();
            Unknown43C = 1;
        } else if (Unknown43C == 1) {
            func_001A8648();
            Unknown43C = 2;
        }
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F00C8__14cReplayOverlay);
#ifdef SKIP_ASM
// Descriptive names for the next three. Retail's search loop has the shape of a longer one than its code shows: the
// compiler leaves a break inside the loop only when more than 30 instructions come before it, and inlined calls count.
// Written in place, the function drops to 53.6%.
inline cApplication* getApplication()
{
    return D_00337C58;
}

inline cPadCache* getPadCache()
{
    return getApplication()->Pads;
}

inline bool isInputPad(cPadDevice* pad)
{
    return pad == D_003381E0;
}

void cReplayOverlay::func_001F00C8()
{
    int pad = 0;
    for (int i = 0; i < getPadCache()->numPads(); i++) {
        if (isInputPad(getPadCache()->GetPad(i))) {
            pad = i;
            break;
        }
    }
    int answer = func_001AAC08(pad);
    if (answer == 1) {
        func_001EF990(5);
    } else if (answer == 2) {
        func_001EF990(2);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F01E8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F01E8()
{
    const unsigned short* texts[3];
    bool flags[] = {true, true, true};
    texts[0] = appText(0x187);
    texts[1] = appText(0x161);
    texts[2] = appText(0x1DB);
    func_001A9BB8(165.0f, 0xF);
    func_001AA630(0xC, 320.0f, 240.0f, 0, 0.92f, texts, 3, Unknown43C, 0x74, 1, 1, flags);
    func_001A9928(appText(0xE53), 0x11, 155.0f);
}
#endif

INCLUDE_RODATA("ui/replayoverlay", D_003940B8);

INCLUDE_ASM("ui/replayoverlay", func_001D3AF8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001D3AF8()
{
    char name[0x40];
    char product[0x10];
    char type[0x10];
    D_00337C58->Unknown730->Unknown40->initSave();
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    roster->Unknown334 = 0;
    roster->Unknown334 = func_002CE04C(roster, sizeof(tAIUnknownRoster));
    getProductCode(product, 0x10);
    if (mFileType == 0) {
        func_001D2FA0(type, 8);
        sprintf(name, "%s-%s%04d", product, type, mFileCursor + 1);
    } else {
        func_001D2FC8(type, 8);
        sprintf(name, "%s-%s%04d", product, type, 1);
    }
    WriteFile(name, reinterpret_cast<char*>(roster), sizeof(tAIUnknownRoster));
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteUpdate__14cReplayOverlayi);
#ifdef SKIP_ASM
int cReplayOverlay::callbackWriteUpdate(int remaining)
{
    char* data = 0;
    if (D_00337C58->Unknown730->Unknown40->getSaveData(&data, remaining)) {
        WriteData(data, remaining);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001D3AE0__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001D3AE0()
{
    D_00337C58->Unknown730->Unknown40->func_00194870();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteEnd__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteEnd()
{
    D_00337C58->Unknown730->Unknown40->func_001948C0();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001D3B00__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _GLOBAL_$I$func_001F0588__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0560__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001F0560(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F0578__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0580__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0588__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0590__14cReplayOverlayi);

INCLUDE_ASM("ui/replayoverlay", func_001C01E0__14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", _$_14cReplayOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$14cReplayOverlay$16cBackdropOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$14cReplayOverlay);

INCLUDE_RODATA("ui/replayoverlay", _vt$21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", __tf14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07D8__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07E0__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07E8__21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07F8__21cReplayControlOverlay);

INCLUDE_RODATA("ui/replayoverlay", D_00394870);

INCLUDE_ASM("ui/replayoverlay", __tf21cReplayControlOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F0858);

INCLUDE_ASM("ui/replayoverlay", func_001F0878);

INCLUDE_ASM("ui/replayoverlay", func_001F08B8);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "ui/replayoverlay.h"

tUnknown33F0B0 D_0033F0B0[13] = {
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
tUnknown33F150 D_0033F150[18] = {
    { -108.0f, 64.0f, 421, 2, 20.0f, 0.0f, -1, 0 },
    { 118.0f, 64.0f, 432, 1, 21.0f, 0.0f, -1, 0 },
    { -108.0f, 36.0f, 433, 2, 20.0f, 0.0f, -1, 0 },
    { 118.0f, 36.0f, 434, 1, 21.0f, 0.0f, -1, 0 },
    { -108.0f, 92.0f, 435, 2, 85.0f, 48.0f, -1, 0 },
    { 16.0f, 101.0f, 436, 0, 26.0f, 0.0f, -1, 0 },
    { -108.0f, 120.0f, 437, 2, 35.0f, 7.0f, -1, 0 },
    { -108.0f, 176.0f, 438, 2, 38.0f, -7.0f, -1, 0 },
    { -108.0f, 148.0f, 439, 2, 13.0f, 0.0f, -1, 0 },
    { -108.0f, 232.0f, 422, 2, 77.0f, -34.0f, 47, 16 },
    { 118.0f, 187.0f, 423, 1, 62.0f, -29.0f, -1, 0 },
    { 118.0f, 114.0f, 426, 1, 42.0f, 4.0f, -1, 0 },
    { 118.0f, 139.0f, 424, 1, 11.0f, 0.0f, -1, 0 },
    { 118.0f, 163.0f, 425, 1, 29.0f, 0.0f, -1, 0 },
    { 55.0f, 211.0f, 427, 1, 28.0f, -16.0f, -1, 0 },
    { -108.0f, 204.0f, 429, 2, 20.0f, 28.0f, 47, 0 },
    { 55.0f, 235.0f, 430, 1, 28.0f, -22.0f, 47, 16 },
    { 55.0f, 259.0f, 431, 1, 28.0f, -21.0f, 47, 0 },
};
// Nothing refers to these.
int D_0033F390[2] = { 0 };
