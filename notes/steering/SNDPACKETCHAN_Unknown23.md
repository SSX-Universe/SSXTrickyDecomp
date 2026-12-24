SETTLED 2026-12-24: volatile is on w05-r3 (90fd83c5), by the coordinator's decision. The member is shared by two threads;
the note below is corrected on that point.

# SNDPACKETCHAN::Unknown23 as volatile: SNDPKTPLAY_start, SNDPKTPLAY_submit, SNDPKTPLAYI_get (snd/cmn/spktplay)

From w06. One of the better founded cases (the coordinator's mark). Not on main: the member is plain there.

Change in include/snd_internal.h, struct SNDPACKETCHAN; the three functions' source stays as it is on main:

    /* 0x23 */ volatile unsigned char Unknown23; // cleared once the master channel has taken the last packet

All three then match (start 98.6%, submit 78.4%, get 99.3% without it). Nothing else in the project changes. A signed
char matches them as well.

For: in the PSP debug info every state member of this struct, from shandle to the outstanding frames, is volatile, apart
from one called pad. Retail keeps the store to 0x23 in order with the stores to the volatile members around it.

Against: the PSP struct has no such member (0x43 there is `char pad`).

Threads (w05, checked in the code; w06's "sound thread only" was wrong): start and submit run on the game's thread
(cAppMan::RunModule, SYNCTASK_run, SNDREAL_systemtask, SNDSYS_service, SNDSTRMI_service). SNDPKTPLAYI_get runs on the
sound thread (SNDDRV_thread, MIX_audioslice, SFILTER_unpackpf, unpackmtpf and unpackxapf).
