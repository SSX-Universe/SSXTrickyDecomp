// func_002BAC78 (w16), matching version, for src/lib/spch/spchrslv.cpp: a bank that is already there jumps to the end; `return` gives 93.8%.
INCLUDE_ASM("lib/spch/spchrslv", func_002BAC78);
#ifdef SKIP_ASM
int func_002BAC78(VoxDat* bank, int key)
{
    int b8, b9;
    int result = 0;
    int i;

    if (bank->Format == 0x803) {
        func_002BC738(bank, &b8, &b9);
        for (i = 0; i < 8; i++) {
            if (D_00348E08[i].bank && D_00348E08[i].bank->b9 == b9 && D_00348E08[i].bank->b8 == b8) {
                goto end;
            }
        }
        for (i = 0; i < 8; i++) {
            if (D_00348E08[i].bank == 0) {
                D_00348E08[i].bank = bank;
                D_00348E08[i].value = key;
                result = 1;
                break;
            }
        }
    }
end:
    return result;
}
#endif
