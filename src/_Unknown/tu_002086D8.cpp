#include "common.h"
#include "main/loadmodules.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("_Unknown/tu_002086D8", DoCancel__9cAsyncSysb);
#ifdef SKIP_ASM
// Takes the current request off the queues and cancels its file operation if one is running; with bAll the
// waiting requests are dropped too. Then the next load is started.
void cAsyncSys::DoCancel(bool bAll)
{
    // The first pop is written out, with these names, in SSX 3's source (sound/asyncsys); retail does not lay it out like the
    // inline Pop of the other three, which gives 95.7% here.
    int userHandle = -1;
    {
        cCircBuffer* queue = &mUserHandle;
        if (queue->Head != queue->Tail) {
            int value = queue->Array[queue->Tail];
            if (++queue->Tail >= queue->ArraySize) {
                queue->Tail = 0;
            }
            userHandle = value;
        }
    }
    int filenameIndex = mFilenameIndex.Pop();
    int memType = mMemType.Pop();
    mMainMemFlags.Pop();
    if (mBusy) {
        switch (memType) {
        case 0:
        case 2: {
            int result = ASYNCFILE_cancel(mHandle);
            ASYNCFILE_release(mHandle, 0, 0);
            ASYNCSYS_OnEndAsyncLoad(userHandle, -1,
                                    result == 1 ? keAsyncSysEndState_Cancelled : keAsyncSysEndState_Error,
                                    mFilename[filenameIndex], 0, 0);
            mBusy = 0;
            break;
        }
        case 1: {
            int result = ASYNCFILE_cancel(mHandle);
            ASYNCFILE_release(mHandle, 0, 0);
            ASYNCSYS_OnEndAsyncLoad(userHandle, -1,
                                    result == 1 ? keAsyncSysEndState_Cancelled : keAsyncSysEndState_Error,
                                    mFilename[filenameIndex], 0, 0);
            mBusy = 0;
            break;
        }
        }
    }
    if (bAll) {
        mUserHandle.Clear();
        mFilenameIndex.Clear();
        mMemType.Clear();
        mMainMemFlags.Clear();
    }
    ASYNCSYS_StartLoad();
}
#endif
