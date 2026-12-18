#ifndef SOUND_WORLDTRIGGERMANAGER_H
#define SOUND_WORLDTRIGGERMANAGER_H

#include "common.h"

// The world trigger manager: sounds the track's objects play (allocation tag "WorldTriggerManager", 0x4448 bytes,
// built by 0x22BE18). SSX 3's cWorldTriggerManager (sound/icepick/worldtriggermanager.h); Tricky's layout is
// larger. Only what decompiled code uses is declared.
class cWorldTriggerManager {
public:
    // Turns trigger monitoring on or off; turning it on can be delayed (SSX 3's name).
    void MonitorTriggers(bool monitor, bool delayed);
    // Reads the trigger settings file (SSX 3's name; Tricky's takes the path of the file).
    void LoadTriggerInfo(const char* path);

    /* 0x0000 */ char Unknown0000[0x443C];
    /* 0x443C */ int mMonitorTriggers;
    /* 0x4440 */ char Unknown4440[8];
};

// The one world trigger manager (SSX 3's name).
extern cWorldTriggerManager* gWorldTriggerManager;

#endif /* SOUND_WORLDTRIGGERMANAGER_H */
