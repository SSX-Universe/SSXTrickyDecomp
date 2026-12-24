#include "common.h"

#ifdef SKIP_ASM
#include "mutex.h"
#include "eekernel.h"
#include "filesys_internal.h"
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_create);
#ifdef SKIP_ASM
int MUTEX_create(MUTEX* mutex)
{
    struct SemaParam param;
    param.maxCount = 1;
    param.initCount = 1;
    mutex->reserved[0] = CreateSema(&param);
    mutex->reserved[1] = 0;
    mutex->reserved[2] = 0;
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_destroy);
#ifdef SKIP_ASM
int MUTEX_destroy(MUTEX* mutex)
{
    DeleteSema(mutex->reserved[0]);
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_lock);
#ifdef SKIP_ASM
// Takes the mutex; the owning thread may take it again (the lock counts). Returns 0 for the first lock and the new
// count for the others.
int MUTEX_lock(MUTEX* mutex)
{
    if (mutex->reserved[2] == GetThreadId()) {
        return ++mutex->reserved[1];
    }
    WaitSema(mutex->reserved[0]);
    mutex->reserved[2] = GetThreadId();
    mutex->reserved[1]++;
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_unlock);
#ifdef SKIP_ASM
// Releases one lock; the semaphore is signalled when the owner's count reaches 0 (or by a non-owner). Returns the locks
// left.
int MUTEX_unlock(MUTEX* mutex)
{
    if (mutex->reserved[2] == GetThreadId()) {
        if (--mutex->reserved[1] != 0) {
            return mutex->reserved[1];
        }
        mutex->reserved[2] = 0;
    }
    SignalSema(mutex->reserved[0]);
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", func_002CEBB0);
#ifdef SKIP_ASM
// Does nothing. syncfile and hlsfile call it, with one to four arguments; what it did isn't known.
int func_002CEBB0(...)
{
    return 0;
}
#endif
