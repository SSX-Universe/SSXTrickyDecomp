#ifndef MUTEX_H
#define MUTEX_H

// EA realcore's mutexes (plain C; names from SSX 3).

// A kernel mutex the owning thread can take more than once. Size 0xC (SSX 3 has a fourth word).
struct MUTEX {
    /* 0x0 */ int reserved[3]; // the semaphore, the lock count and the owner's thread id
};

extern "C" {
int MUTEX_create(MUTEX* mutex); // returns 0
int MUTEX_destroy(MUTEX* mutex); // returns 0
int MUTEX_lock(MUTEX* mutex);
int MUTEX_unlock(MUTEX* mutex);
}

#endif /* MUTEX_H */
