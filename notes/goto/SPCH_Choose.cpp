// SPCH_Choose (w16), matching version, for src/lib/spch/spchevnt.cpp: no event left jumps to the end; `return` gives 90.4%.
INCLUDE_ASM("lib/spch/spchevnt", SPCH_Choose);
#ifdef SKIP_ASM
int SPCH_Choose(int slot)
{
    int result = 0;
    int done = 0;

    if (D_00348E48.counts[slot] != 0) {
        int event;
        int next;

        do {
            EventKey key;

            event = iSPCH_ChooseEvent(slot);
            if (event < 0) {
                goto end;
            }
            key = *reinterpret_cast<EventKey*>(D_00348E48.voices[event].data);
            if (func_002BC490(reinterpret_cast<int>(&key)) == 1) {
                done = 1;
            } else {
                iSPCH_ClearEvent(event);
            }
        } while (!done);
        iSPCH_ClearOldEvents(event);
        next = event;
        iSPCH_InitSentenceChoice();
        do {
            result = iSPCH_ChooseSingleSentence(next);
            next = D_00348E48.voices[next].next;
        } while (next != -1 && result != 0);
        iSPCH_ClearEvent(event);
    }
end:
    return result;
}
#endif
