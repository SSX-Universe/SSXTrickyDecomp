#ifndef REALTHREAD_H
#define REALTHREAD_H

extern "C" {
int func_002CF468(void);
int func_002CF4B0(int sema);
int func_002CF4D0(int sema);
int func_002CF550(int sema);
void func_002CF598(void (*callback)(void));
void func_002CF608(void (*callback)(void));
void REAL_addexit(void (*func)(void));
void REAL_removeexit(void (*func)(void));
int func_002CF408(int sema);
}

#endif
