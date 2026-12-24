// iSPCH_FindEventSlot (w16), matching version, for src/lib/spch/spchevnt.cpp: the first two loops jump to the end; `return` or `break` gives 92.9%.
INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventSlot);
#ifdef SKIP_ASM
int iSPCH_FindEventSlot(unsigned int level, int slot, int flag)
{
    int result = -1;
    int skip = -1;
    unsigned int now;
    int i;

    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].active == 0) {
            result = i;
            goto end;
        }
    }
    if (flag) {
        skip = D_00348E48.b[slot];
    }
    now = func_002BEBB0();
    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].busy == 0) {
            unsigned int t = D_00348E48.voices[i].sound->timeout;
            if (t != 0 && t < now - D_00348E48.voices[i].age && skip != i) {
                iSPCH_ClearEvent(i);
                result = i;
                goto end;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = D_00348E48.voices[i].sound->level;
            vs = D_00348E48.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                D_00348E48.voices[i].active = 0;
                result = i;
                D_00348E48.counts[vs]--;
                break;
            }
        }
    }
end:
    return result;
}
#endif
