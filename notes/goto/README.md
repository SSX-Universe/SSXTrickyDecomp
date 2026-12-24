# Functions that match only with a goto

The user's rule is no goto, so all of these are partials. DECIDED 2026-12-24: it stays banned, also where nothing else matches; the original didn't use it, so its structure is still to be found. The versions here only show what that structure compiles to.

| Function | Unit | What the goto does |
|---|---|---|
| HUFF_decompress (0x2C3730) | _Unknown/tu_002C3730 (EA library) | enters the main decode loop in the middle; SSX 3's source has it; 96.4% without |
| HUFF_decompress (the game's copy) | util/huffread | the same; 99.96% with it, so not a full match either (w10) |
| SNDBANKI_playpatch | snd/cmn/stagpat | jumps from the loop to the clean-up (w16) |
| SNDPKTPLAY_create | snd/cmn/spktplay | jumps out of the search loop to the code after it; 68.7% without (w16, w06) |
| SNDPLATFORM_memalloc | snd/ps2/snddrv | three paths share the insert at the end (w16) |
| DTSENC_transform7 | snd/ps2/dtsencoder | the loop itself: retail's top isn't aligned, and GCC aligns every real loop; 94.4% without (w16) |
| ManagerLoadSaveUpdate (state 1 jumps into case 1 of the last switch; 99.6% without) | main/memcard | if/else, an early return and an if around the body all miss it (w07) |
| SNDSTRMI_create | snd/cmn/sst | jumps out of the search loop to the code after it; 83.4% without (w16) |
| SNDSTRMI_isheld | snd/cmn/sst | jumps back to the "buffered enough" exit from the test after it; 81.3% without (w16) |
| SNDSTRMI_framescallback | snd/cmn/sst | the loop itself: retail aligns neither its top nor the code after its first exit; 97.8% without (w06) |
| SNDMEMI_allocz | snd/cmn/smemman | jumps out of the search loop to the insert after it, and to one shared failure exit; 89.8% without (w15) |
| HUFF_decompress (0x240EF8) | util/huffread | jumps back to the quick decoder from its end; 99.98% with, 98.6% without (w16) |
| func_00260060 | _Unknown/tu_0025EDF0 | the outer loop itself: retail keeps its constants inside; 95.2% with, so not a full match either, 56.3% without (w11) |

Speech library (w16). The compiler matters here: "now" is 991111-01, "990721" is ee-gcc 2.9-ee-990721, whose approval is
open. All of them match with the goto under both; the two last columns are the best form without it.

| Function | Unit | What the goto does | now | 990721 |
|---|---|---|---|---|
| iSPCH_SentenceMakeChoice | lib/spch/spchpick | both failures jump past the loop to the shared return | 97.1% | 97.1% |
| iSPCH_FindEventSlot | lib/spch/spchevnt | the first two loops jump to the end | 92.9% | 93.0% |
| iSPCH_SentenceGetChoices | lib/spch/spchpick | no choices jumps to the end | 84.6% | 84.3% |
| SPCH_Choose | lib/spch/spchevnt | no event left jumps to the end | 90.4% | 99.5%: `done` declared before `result`; two registers stay swapped |
| func_002BAC78 | lib/spch/spchrslv | a bank already there jumps to the end | 93.8% | 100%: no goto needed |
| PATH_destroy | _Unknown/tu_002BECA0 | leaves both loops when the track is closed (SSX 3 has the same goto) | 97.2% | 991111b base, SN library compiler: 100% with it |
| CString::func_002B99F8 | _Unknown/tu_002B7F58 | goes back to the start when the line is blank | 89.2% | 991111b base: 100% with it |
| iSPCHBank_GetSampleTimeInQueue | lib/spch/spchbank | the sample found jumps out of the loop to the end | - | 96.6% |
| SPCH_AddBank | lib/spch/spchbank | both checks of the bank's queue jump to the end | - | 94.9% |
