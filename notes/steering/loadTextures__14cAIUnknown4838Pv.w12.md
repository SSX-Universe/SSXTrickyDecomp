# loadTextures (_Unknown/tu_00203E98): matches with a helper, not taken (w12)
    static inline int addTex(const SHAPE* s, const char* name) { return cAppMan::TheAppMan->Unknown724->AddTexture(s, name, GM_TEXTYPE_DYNAMIC); }
used for each AddTexture call. It also keeps the code of tu_001F8C98 (13 calls) and main/loadmodules, but breaks
func_002609D0 (tu_0025EDF0, the "wrld" loop), so it isn't one general helper. No other evidence for it.
