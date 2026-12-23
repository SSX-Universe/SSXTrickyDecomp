#include "common.h"
#include "realmem.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("sound/asyncsys", __9cAsyncSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cAsyncSys::cAsyncSys(eSOUNDDEF_MODE audioMode)
    : cBankMonitor(audioMode), mBusy(0), mFileIndex(0), mUserHandle(4), mFilenameIndex(4), mMemType(4), mMainMemFlags(4)
{
    mpBuffer = 0;
    mBufferSize = 0;
    D_00342C40 = this;
}
#endif

INCLUDE_ASM("sound/asyncsys", _$_9cAsyncSys);
#ifdef SKIP_ASM
cAsyncSys::~cAsyncSys()
{
    func_00208C48();
    D_00342C40 = 0;
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Init__9cAsyncSysUii);
#ifdef SKIP_ASM
void cAsyncSys::ASYNCSYS_Init(unsigned int bufferSize, int memType)
{
    if (bufferSize) {
        mBufferSize = bufferSize;
        mpBuffer = new ("AsyncSysBuffer", memType) char[bufferSize];
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", func_00208C48__9cAsyncSys);

INCLUDE_ASM("sound/asyncsys", func_00208CB0);

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_QueueLoad__9cAsyncSysiPcii);

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Cancel__9cAsyncSysi);

INCLUDE_ASM("sound/asyncsys", func_00209408);

INCLUDE_ASM("sound/asyncsys", func_00209A98__9cAsyncSys);

INCLUDE_ASM("sound/asyncsys", func_00209AA0);

INCLUDE_ASM("sound/asyncsys", func_00209AA8);

INCLUDE_ASM("sound/asyncsys", func_00209AE8);

INCLUDE_ASM("sound/asyncsys", __tf9cAsyncSys);

INCLUDE_ASM("sound/asyncsys", _$_11cCircBuffer);

INCLUDE_ASM("sound/asyncsys", func_00209B98);

INCLUDE_ASM("sound/asyncsys", func_00209BD8);
