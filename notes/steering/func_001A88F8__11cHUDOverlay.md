# func_001A88F8__11cHUDOverlay (ui/hudoverlay)
Left at 99.6%. The version with the local `run` matches, but the local only steers. It is in commit 30be11ef:
```cpp
INCLUDE_ASM("ui/hudoverlay", func_001A88F8__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A88F8()
{
    func_001A1EB0();
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        cScreenOverlay::func_001A88F8();
        return;
    }
    switch (D_0032DE8C) {
    case 1:
    case 2:
    case 4:
    case 6:
    case 7:
        break;
    case 3:
    case 5: {
        int last = EA::Math::floatToInt(Unknown614);
        int time = EA::Math::floatToInt(D_00337C58->Unknown730->Unknown1C->Unknown08);
        if (time >= 1 && time <= 10 && time == last - 1) {
            int i = 0;
            do {
                cBoarder* boarder = (&D_00337C58->Unknown730->Views[i])->Unknown14;
                if (boarder && boarder->Unknown418 < 0) {
                    if (time == 10) {
                        func_00233FF0(D_00343050, boarder);
                    }
                    D_00343050->func_00216930();
                    break;
                }
                i++;
            } while (i < 4);
        }
        break;
    }
    }
    Unknown614 = EA::Math::floatToInt(D_00337C58->Unknown730->Unknown1C->Unknown08);
    for (int i = 0; i < 4; i++) {
        cBoarder* boarder = (&D_00337C58->Unknown730->Views[i])->Unknown14;
        if (boarder) {
            tHUDRider* rider = &Riders[i];
            int state = boarder->Unknown428;
            rider->Unknown09C = (rider->Unknown09C + 1) % 54;
            rider->Unknown0A0 = 0;
            rider->Unknown0A4 = false;
            if (state == 0x13 || boarder->Unknown290 == 0) {
                if (rider->Unknown09C >= 0x13) {
                    rider->Unknown0A0 = 1;
                }
            } else {
                rider->Unknown09C = 0;
            }
            cAIUnknown5820& score = boarder->Unknown5820;
            int points = score.func_00155440();
            if (points > 0 && points >= rider->Unknown004) {
                float previous = rider->Unknown004;
                rider->Unknown004 = rateslide(rider->Unknown004, points, 50);
                rider->Unknown008 = score.func_001554C0();
                if (Unknown104 & 0x10000) {
                    if (rider->Unknown004 % 100 < EA::Math::floatToInt(previous) % 100) {
                        D_00343050->func_0021A210();
                    }
                }
            } else {
                rider->Unknown004 = 0;
                rider->Unknown008 = 0;
            }
            rider->Unknown07C = rateslide(rider->Unknown07C, boarder->Unknown1C, 0.3f * (1.0f / 60.0f));
            rider->Unknown080 = rateslide(rider->Unknown080, score.func_00155410(), 0.3f * (1.0f / 60.0f));
            if (D_0032B390.getRoster()->getMode() == 6 && D_00337C58->Unknown730->LessonMan->func_0014EF00()) {
                rider->Unknown07C = boarder->Unknown1C;
                if (boarder->Unknown24 >= 20.0f) {
                    for (int j = 0; j < 14; j++) {
                        rider->Unknown00C[j].Unknown4 = 1;
                        rider->Unknown00C[j].Unknown0 = D_00338008[j].Unknown04;
                    }
                }
            }
            float first = rider->Unknown07C;
            float second = rider->Unknown080;
            for (int j = 0; j < 14; j++) {
                float part;
                if (first > 0.0f) {
                    rider->Unknown00C[j].Unknown4 = 1;
                    part = first / (1.0f / 14.0f);
                } else {
                    rider->Unknown00C[j].Unknown4 = 0;
                    part = (second + first) / (1.0f / 14.0f);
                }
                part = bracket(0.0f, part, 1.0f);
                rider->Unknown00C[j].Unknown0 = part * D_00338008[j].Unknown04 + (1.0f - part) * D_00338008[j].Unknown00;
                first -= 1.0f / 14.0f;
            }
            rider->Unknown084 = 1.0f;
            rider->Unknown088 = 0.0f;
            for (int j = 0; j < 12; j++) {
                const tRiderScoreEvent& event = score.Events[j];
                if (event.getType() == 2 || event.getType() == 3) {
                    rider->Unknown084 = func_001A68F8(event.Time / event.Duration, 1.4f) + 1.0f;
                    rider->Unknown088 = event.Time / event.Duration;
                }
            }
            if (rider->Unknown090 > 0.0f) {
                rider->Unknown090 += 1.0f / 120.0f;
                if (rider->Unknown090 > 1.0f) {
                    rider->Unknown090 = 0.0f;
                }
            }
            if (~static_cast<const t4Vector&>(boarder->Unknown150) >= 3319.4443f) {
                if (!rider->Unknown08C) {
                    rider->Unknown090 = 1.0f / 120.0f;
                    rider->Unknown08C = true;
                }
            } else {
                rider->Unknown08C = false;
            }
            float position = boarder->func_001170D0();
            if (boarder->Unknown418 >= 0) {
                position = 0.0f;
            }
            for (int j = 0; j < D_00337C58->Unknown730->Unknown1C->getNumRiders(); j++) {
                float distance = D_00337C58->Unknown730->func_001814A8(j)->func_001170D0() - position;
                rider->Unknown0C4[j] -= (rider->Unknown0C4[j] - distance) / 36.0f;
            }
            for (int j = 0; j < NumMarkers; j++) {
                float distance = MarkerPositions[j] - position;
                rider->MarkerDistances[j] -= (rider->MarkerDistances[j] - distance) / 36.0f;
            }
            if (!boarder->Unknown110) {
                if (rider->Unknown000 < 1.0f) {
                    rider->Unknown000 += 1.0f / 180.0f;
                } else {
                    rider->Unknown000 = 1.0f;
                }
            } else {
                rider->Unknown000 = 0.0f;
            }
            if (boarder->Unknown1B4 != boarder->Unknown464->Unknown40) {
                rider->Unknown0A4 = true;
            }
            if (D_0032B390.getRoster()->getMode() == 3 || D_0032B390.getRoster()->getMode() == 5) {
                const tAIUnknown5894& run = boarder->Unknown5820.Unknown74;
                if (rider->Unknown098 > 0.0f) {
                    rider->Unknown098 += 1.0f / 120.0f;
                    if (rider->Unknown098 > 1.0f) {
                        rider->Unknown098 = 0.0f;
                    }
                } else {
                    if (run.Unknown7C >= Unknown0F8[0] && rider->Unknown094 == 2) {
                        rider->Unknown094 = 3;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (run.Unknown7C >= Unknown0F8[1] && rider->Unknown094 == 1) {
                        rider->Unknown094 = 2;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (run.Unknown7C >= Unknown0F8[2] && rider->Unknown094 == 0) {
                        rider->Unknown094 = 1;
                        rider->Unknown098 += 1.0f / 120.0f;
                    }
                }
            }
        }
    }
}
#endif
```
