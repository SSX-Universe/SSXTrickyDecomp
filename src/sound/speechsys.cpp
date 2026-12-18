#include "common.h"
#include "realmem.h"
#include "spch.h"
#include "sound/speechsys.h"

INCLUDE_ASM("sound/speechsys", LoadSpeechBank__FPCcPv);

INCLUDE_ASM("sound/speechsys", __11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::cSpeechBank()
{
    mOwnsData = 0;
    mBank = -1;
    mData = 0;
    mName[0] = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", _$_11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::~cSpeechBank()
{
    func_002BB2B0(mBank);
    if (mOwnsData) {
        REAL__MEM_free(mData);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", IsBank__11cSpeechBanki);
#ifdef SKIP_ASM
int cSpeechBank::IsBank(int bank)
{
    return bank == mBank;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00227CB8);

INCLUDE_ASM("sound/speechsys", func_00227D70);

INCLUDE_ASM("sound/speechsys", func_00228168);

INCLUDE_ASM("sound/speechsys", func_002282E0);

INCLUDE_ASM("sound/speechsys", func_00228370);

INCLUDE_ASM("sound/speechsys", AddBank__15cSpeechInstancePCcPv);
#ifdef SKIP_ASM
void cSpeechInstance::AddBank(const char* name, void* data)
{
    mBanks[mNumBanks] = LoadSpeechBank(name, data);
    if (mBanks[mNumBanks]) {
        mNumBanks++;
        D_00343704++;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228400);

INCLUDE_ASM("sound/speechsys", func_002286D8__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002286D8(int value)
{
    Unknown348 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002286E0__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002286E0(int value)
{
    Unknown34C = value;
}
#endif

INCLUDE_ASM("sound/speechsys", Purge__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::Purge()
{
    D_00343700->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", IsPlaying__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::IsPlaying()
{
    return D_00343700->STREAM_Playing(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228728);

INCLUDE_ASM("sound/speechsys", func_002287D8);

INCLUDE_ASM("sound/speechsys", func_00228830);

INCLUDE_ASM("sound/speechsys", func_002288D8);

INCLUDE_ASM("sound/speechsys", func_00228958);

INCLUDE_ASM("sound/speechsys", func_00228998);

INCLUDE_ASM("sound/speechsys", func_00228A00);
