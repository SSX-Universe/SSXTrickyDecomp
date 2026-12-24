# SNDPLATFORMSTATE::lasttransferid as volatile: SNDDRV_queuetransfer (snd/ps2/snddrv)

Not on main (the coordinator, 2026-12-24). Change in include/snddrv.h; the function's source stays as it is on main:

    /* 0x160 */ volatile int lasttransferid;

SNDDRV_queuetransfer then matches (87.9% without).

For: retail stores the id and loads it back at once. SSX 3 declares the member volatile.

Against: in Tricky only SNDDRV_queuetransfer uses it, on the game thread and with interrupts off. No second side is shown.

It becomes a yes with a use from the interrupt or from another thread.
