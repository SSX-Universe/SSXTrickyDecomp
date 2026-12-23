#ifndef UNKNOWN_TU_0026FAA0_H
#define UNKNOWN_TU_0026FAA0_H

#include "ui/uidef.h"

// An operator the menu runs over its entries. No #pragma interface here: the unit emits the class's own destructor.
class cListFE3DSetActiveDefaultStartDataOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

#endif
