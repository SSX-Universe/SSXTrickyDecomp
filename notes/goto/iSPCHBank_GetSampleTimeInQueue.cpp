// iSPCHBank_GetSampleTimeInQueue (w16), matching version, for src/lib/spch/spchbank.cpp (ee-gcc 2.9-ee-990721): the sample found jumps out of the loop to the end; `return` there gives 96.6%.
INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_GetSampleTimeInQueue);
#ifdef SKIP_ASM
int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value)
{
    int count = slot->count;
    int result = 0;
    int skip;
    int idx;
    unsigned char* data;
    unsigned char* ring;

    if (count > 0) {
        data = slotData(slot);
        skip = 0;
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        idx = *ring++;
        for (int i = 0; i < count; i++) {
            idx--;
            if (idx < 0) {
                idx = count - 1;
            }
            if (ring[idx] == value) {
                result = i + 1;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif
