#ifndef SORT_H
#define SORT_H

// EA realcore's sorts (realcore/system/cmn/ssort.cpp, plain C).
extern "C" {
void func_002CFC00(int count, int* values, int* temp);
void SORT_shell(int count, int* keys, int* order);
}

#endif /* SORT_H */
