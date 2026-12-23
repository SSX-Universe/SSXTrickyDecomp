#include "common.h"

#ifdef SKIP_ASM
#include "math/vector.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00250368", func_00250368__FPvi);
#ifdef SKIP_ASM
// The destructor of a class without members to destroy, which isn't known: only the in-charge flag's delete is left.
void func_00250368(void* object, int inCharge)
{
    if (inCharge & 1) {
        operator delete(object);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00250368", func_00250388__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00250388(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00250368", func_002503C8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_002503C8(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00250368", func_00250408__FP6t4vectffff);
#ifdef SKIP_ASM
void func_00250408(t4vect* vector, float x, float y, float z, float w)
{
    vector->Vector.X = x;
    vector->Vector.Y = y;
    vector->Vector.Z = z;
    vector->Vector.W = w;
}
#endif
