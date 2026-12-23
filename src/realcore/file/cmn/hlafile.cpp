#include "common.h"

INCLUDE_ASM("realcore/file/cmn/hlafile", queueadd__FP12REQUESTQUEUEP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", queuefetch__FP12REQUESTQUEUE);

INCLUDE_ASM("realcore/file/cmn/hlafile", newrequestid__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", locaterequest__Fi);

INCLUDE_ASM("realcore/file/cmn/hlafile", releaserequest__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", finishrequest__FP16REQUESTSTRUCTtag);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileclosecallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilereadcallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileopencallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", readfilereadcallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002C5C60);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002C5D30);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load__FPCci);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002C5ED0);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_read__FiiPvi);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_setcallback__FiPFi_v);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_getstatus__Fi);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release__FiPPvPi);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel__Fi);
