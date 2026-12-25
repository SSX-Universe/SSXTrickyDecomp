// Descriptive file name. The rider's first base, apart from ai/boarder.h: some files need only this class.
#ifndef AI_BOARDERCACHE_H
#define AI_BOARDERCACHE_H

#include "math/matrix.h"
#include "object/objunknown346488.h"

struct tBoarderInputRecord; // in ai/player.cpp

// The rider's first base: none of its functions does anything.
class cBoarderCache {
public:
    virtual ~cBoarderCache() {}
    virtual void func_00122FF0() {}
    virtual void func_00122FE8() {}
    virtual void func_00122FE0() {}
    virtual void func_00122FD8() {}
    virtual int func_00122FD0() { return 0; }
    // Descriptive name: where cPlayer::getControlCmd leaves a copy of the frame's input, if a class wants it. None does.
    virtual tBoarderInputRecord* getInputRecord() { return 0; }
};

// Descriptive name: a row of a matrix by value.
inline t4Vector getRow(const t4Matrix& matrix, int row)
{
    t4Vector vector = matrix.Rows[row];
    return vector;
}

#endif /* AI_BOARDERCACHE_H */
