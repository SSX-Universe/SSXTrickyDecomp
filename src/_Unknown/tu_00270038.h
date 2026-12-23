#ifndef UNKNOWN_TU_00270038_H
#define UNKNOWN_TU_00270038_H

#include "math/matrix.h"
#include "ui/uilistops.h"

// An unnamed class that is or holds one matrix and has a destructor. cFE3DGroup's slot 10 and func_0026FEB8 fill a
// local one from t4Matrix::Identity and give its address to cListFE3DRenderOp. Size 0x40.
class cUnknown270218 : public t4Matrix {
public:
    ~cUnknown270218();
};

// Size 0x8. The implicit destructor matches the tail call to the base destructor.
class cListFE3DFindHashNameOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x04 */ int Hash;
};

#endif /* UNKNOWN_TU_00270038_H */
