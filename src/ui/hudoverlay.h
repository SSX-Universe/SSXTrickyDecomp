#ifndef UI_HUDOVERLAY_H
#define UI_HUDOVERLAY_H

#include "ui/overlayman.h"
#include "math/vector.h"

struct tHUDEntry {
    /* 0x00 */ char Unknown00[0x14];
};

struct tHUDTable {
    /* 0x000 */ tHUDEntry Entries[53];
};

// RTTI and the vtable at 0x0038DA80 identify overrides of slots 0 and 12 through 16.
class cHUDOverlay : public cScreenOverlay {
public:
    virtual ~cHUDOverlay();
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);

    void func_001A1968();
    void func_001A6AB8(const t4Vector& v);
    void func_001A6AD0(int index);
    int func_001A6AE0();
    tHUDEntry* func_001A6AF0(int index);
};

#endif
