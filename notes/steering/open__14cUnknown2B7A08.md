# open__14cUnknown2B7A08 (_Unknown/tu_002B79F8), from w13

Main: 98.5%. It MATCHES when open takes a parameter and hands it on to the driver:

    int cUnknown2B7A08::open(int value)
    ...
    Driver.unknownSlot1(value);

with `virtual void unknownSlot1(int value);` in CCommDriver and CDeci2CopydataCommDriver, which ignore it (both still match).

For: retail skips $a1 when it fills in the callbacks ($v1, $a2, $a3), as if a value stayed there up to the call of unknownSlot1.
Against: nothing else shows the parameter. open has no caller: no jal, and its address is in no vtable and no data. unknownSlot1
is reached only from open; neither the Deci2 driver's nor CCommDriver's (empty) reads $a1. SSX 3's sources have no such class.
Left out on the coordinator's word (2026-12-24): too thin.
