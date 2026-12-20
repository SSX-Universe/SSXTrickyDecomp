#ifndef FE_FE3DSTATEMCOVERLAY_H
#define FE_FE3DSTATEMCOVERLAY_H

#include "fe/fe3dstate.h"

class cFE3DIconEntry : public cFE3DWEntry {
public:
    virtual ~cFE3DIconEntry();
    virtual int unknownSlot19();
    virtual int unknownSlot40();
};

class cFE3DIconText : public cFE3DIconEntry {
public:
    virtual ~cFE3DIconText();
    virtual int unknownSlot19();
    virtual int unknownSlot22();
    virtual int unknownSlot41();
};

#endif
