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

// Declared as arrays: at -G8 they would be small data otherwise, and retail does not address them through $gp.
extern int D_00349D44[];
extern FILEOPERATION_def* D_0034EEE4[];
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
    return ops * sizeof(FILEOPERATION_def) + handles * 0x10C + names * (D_00349D44[0] + 12) + 0x40;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
int FILESYS_opstatus(int op)
{
    OP_def* id = (OP_def*)&op;
    if (id->sep.count != D_0034EEE4[0][id->sep.index].op.sep.count) {
        return -3;
    }
    return D_0034EEE4[0][id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
int FILESYS_operror(int op)
{
    return D_0034EEE4[0][((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
void* FILESYS_opuserdata(int op)
{
    return D_0034EEE4[0][((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_exists);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_open);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_null);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigreadcallback);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_addbigopencallback);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_delbigclosecallback);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setminpriority);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_getcurrentpath);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);

void func_002CB828()
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_bypassqueuefileinfo);

struct FILEOPERATION_def;
void iFILE_perror(FILEOPERATION_def*)
{
}

INCLUDE_ASM("realcore/file/ps2/filesys", reserveop__Fv);

INCLUDE_ASM("realcore/file/ps2/filesys", freeop__FP17FILEOPERATION_def);

INCLUDE_ASM("realcore/file/ps2/filesys", reservehandle__Fv);

INCLUDE_ASM("realcore/file/ps2/filesys", freehandle__FP10HANDLE_def);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002CBC78);
