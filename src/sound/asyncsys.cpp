#include "common.h"
#include "realmem.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("sound/asyncsys", __9cAsyncSys14eSOUNDDEF_MODE);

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
