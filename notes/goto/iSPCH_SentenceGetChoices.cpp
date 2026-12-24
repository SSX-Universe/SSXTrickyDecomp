// iSPCH_SentenceGetChoices (w16), matching version, for src/lib/spch/spchpick.cpp: a missing bank leaves the loop with
// `break`, no choices with a jump to the end. GCC turns the loop round at its last `break`, so both can't be one.
INCLUDE_ASM("lib/spch/spchpick", iSPCH_SentenceGetChoices);
#ifdef SKIP_ASM
int iSPCH_SentenceGetChoices(SentencePickInfo* q, VoxSentence* sentence, int* values, int settings, int missed, int mode)
{
    int result = 1;
    int n = sentence->b3 >> 2;

    if (n > 12) {
        result = 0;
    } else if (!func_002BCF90(sentence, mode)) {
        result = 0;
    } else if (!iSPCH_TestRuleBits(settings, missed, &sentence->rule)) {
        result = 0;
    } else {
        q->b60 = n;
        for (int i = 0; i < n; i++) {
            PhrasePickInfo* pick = &q->entries[i];

            pick->start = q->used;
            VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(reinterpret_cast<char*>(sentence) + sentence->hdr[i] * 4);
            if (!iSPCH_GetPhraseBank(&phrase->key, reinterpret_cast<unsigned int*>(values), reinterpret_cast<UnkSlotRef*>(pick))) {
                result = 0;
                break;
            }
            int count = iSPCH_ChooseSamples(q, pick, phrase, values);
            if (count == 0) {
                result = 0;
                goto end;
            }
            pick->count = count;
        }
    }
end:
    return result;
}
#endif
