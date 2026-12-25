# SNDSYSI_timerservice (snd/cmn/sserver, 0x002D05A0): 91.3% without, match with (sp3, 2026-12-25). Decided: stays out
In include/snd_internal.h, both together (one alone doesn't match):

    /* 0x1DA */ volatile unsigned char inserver;
    /* 0x2B2 */ volatile short numskipped;

Against: only this function uses them, on the sound thread (SNDDRV_thread), and retail reloads neither. Their neighbours are volatile.
