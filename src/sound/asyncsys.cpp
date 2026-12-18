#include "common.h"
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

INCLUDE_ASM("sound/asyncsys", func_00208B78);
