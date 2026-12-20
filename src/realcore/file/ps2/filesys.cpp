#include "common.h"

#ifdef SKIP_ASM
#include "filesys.h"

union OP_def {
    struct {
        unsigned int count : 20;
        unsigned int type : 4;
        unsigned int index : 8;
    } sep;
    int id;
};

struct FILEOPERATION_def {
    /* 0x00 */ OP_def op;
    /* 0x04 */ int cancelled;
    /* 0x08 */ int status;
    /* 0x0C */ int error;
    /* 0x10 */ int priority;
    /* 0x14 */ void* userdata;
    /* 0x18 */ char Unknown18[0x18];
};

extern int D_00349D44;
extern FILEOPERATION_def* D_0034EEE4;
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_overhead);
#ifdef SKIP_ASM
int FILESYS_overhead(int handles, int names, int ops)
{
    if (handles == 0) {
        handles = 16;
    }
    if (names == 0) {
        names = 1000;
    }
    if (ops == 0) {
        ops = 32;
    }
    return ops * sizeof(FILEOPERATION_def) + handles * 0x10C + names * (D_00349D44 + 12) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA368);
#ifdef SKIP_ASM
int func_002CA368(int op)
{
    OP_def* id = (OP_def*)&op;
    if (id->sep.count != D_0034EEE4[id->sep.index].op.sep.count) {
        return -3;
    }
    return D_0034EEE4[id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA3B0);
#ifdef SKIP_ASM
int func_002CA3B0(int op)
{
    return D_0034EEE4[((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA3E0);
#ifdef SKIP_ASM
void* func_002CA3E0(int op)
{
    return D_0034EEE4[((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA5C0);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA628);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA6F8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA7F8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CA8A8);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_null);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigreadcallback);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CAE70);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CAFA8);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CB1F0);

INCLUDE_ASM("realcore/file/ps2/filesys", REAL__FILESYS_setcurrentpath);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CB300);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CB328);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);

void func_002CB828()
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);

void func_002CB9C8()
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", reserveop__Fv);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CBB18);

INCLUDE_ASM("realcore/file/ps2/filesys", reservehandle__Fv);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CBC28);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CBC78);
