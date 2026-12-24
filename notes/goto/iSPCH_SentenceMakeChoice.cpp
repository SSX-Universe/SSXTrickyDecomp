// iSPCH_SentenceMakeChoice (w16), matching version, for src/lib/spch/spchpick.cpp: both failures jump past the loop to
// the shared return. With `break` GCC turns the loop round, with `return` it returns 0 without setting result.
INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceMakeChoice);
#ifdef SKIP_ASM
int iSPCH_SentenceMakeChoice(SentencePickInfo* q, VoxSentence* sentence, int mode, int limit)
{
    int result;

    func_002BC788();
    if (mode == 1) {
        iSPCH_RandomizeSentencePicks(sentence, q);
        result = iSPCH_ChooseSentenceIteratively(sentence, q, limit);
    } else {
        int n = sentence->b3 >> 2;

        result = 1;
        for (int i = 0; i < n; i++) {
            if (q->entries[i].count == 0) {
                result = 0;
                goto end;
            }
            if (!iSPCH_PickPhraseSample(
                    q, reinterpret_cast<VoxPhrase*>(reinterpret_cast<char*>(sentence) + sentence->hdr[i] * 4),
                    &q->entries[i])) {
                result = 0;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif
