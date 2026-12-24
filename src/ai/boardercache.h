// Descriptive file name. The rider's first base, apart from ai/boarder.h: retail has files with the type name of this class
// and none of the rider's other classes. No #pragma interface here, for the same reason.
#ifndef AI_BOARDERCACHE_H
#define AI_BOARDERCACHE_H

#include "math/matrix.h"
#include "object/objunknown346488.h"

// RTTI name; vtable 0x3676F0, destructor 0x122FF8.
class cBoarderCache {
public:
    virtual ~cBoarderCache() {}
    virtual void func_00122FF0() {}
    virtual void func_00122FE8() {}
    virtual void func_00122FE0() {}
    virtual void func_00122FD8() {}
    virtual int func_00122FD0() { return 0; }
    virtual int func_00122FC8() { return 0; }
};

// Descriptive name: a row of a matrix by value. Retail has the copy in line in functions 0x11A098 and 0x136C48.
inline t4Vector getRow(const t4Matrix& matrix, int row)
{
    t4Vector v = matrix.Rows[row];
    return v;
}

#endif /* AI_BOARDERCACHE_H */
