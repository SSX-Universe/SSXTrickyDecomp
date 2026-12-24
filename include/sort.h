#ifndef SORT_H
#define SORT_H

// EA realcore's sorts (realcore/system/cmn/ssort.cpp, plain C).
extern "C" {
void SORT_radix(int count, int* values, int* temp); // descriptive name
void SORT_shell(int count, int* keys, int* order);
}

#endif /* SORT_H */
