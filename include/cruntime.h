#ifndef CRUNTIME_H
#define CRUNTIME_H

// The empty functions of the compiler's runtime and the C library that are written out in src/libgcc and src/libc.
extern "C" {
void __empty();
void __unwinding_cleanup(); // called when nobody handles an exception and only destructors are left to run
void __malloc_lock(void* reent); // around malloc and free
void __malloc_unlock(void* reent);
}

#endif
