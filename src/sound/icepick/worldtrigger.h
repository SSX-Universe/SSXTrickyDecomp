#ifndef SOUND_ICEPICK_WORLDTRIGGER_H
#define SOUND_ICEPICK_WORLDTRIGGER_H

// What sound/icepick/worldtrigger gives other files.

// Gives the triggers of an instance's (up to four) audio volumes, 0 for those it doesn't have (SSX 3's
// cWorldSound::GetAudioVolumeTriggers; worldtriggermanager.cpp passes the instance as an int).
void GetAudioVolumeTriggers(void* worldSound, int pInst, int& trigger0, int& trigger1, int& trigger2, int& trigger3);

#endif /* SOUND_ICEPICK_WORLDTRIGGER_H */
