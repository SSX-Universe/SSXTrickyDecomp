// SPCH_AddBank (w16), matching version, for src/lib/spch/spchbank.cpp (ee-gcc 2.9-ee-990721): both checks of the queue jump to the end; `return` there gives 94.9%.
INCLUDE_ASM("lib/spch/spchbank", SPCH_AddBank);
#ifdef SKIP_ASM
int SPCH_AddBank(void* header)
{
    int result = -1;

    if (D_00348DCC != 0) {
        VOXBANKHDR* bank = static_cast<VOXBANKHDR*>(header);

        if (bank->count != 0) {
            unsigned char* data = slotData(bank);
            int skip = 0;
            if (bank->flags & 0x80) {
                skip = (bank->width + 7) / 8 + 1;
            }
            data += skip;
            if (data[0] != 0) {
                goto end;
            }
            for (int i = 0; i < bank->count; i++) {
                if (data[i + 1] != 0xFF) {
                    goto end;
                }
            }
        }
        result = func_002BB110();
        if (result >= 0) {
            if (bank->flags & 0x80) {
                iSPCH_SetCycleBits(bank);
            }
            D_00348DCC[result] = bank;
        }
    }
end:
    return result;
}
#endif
