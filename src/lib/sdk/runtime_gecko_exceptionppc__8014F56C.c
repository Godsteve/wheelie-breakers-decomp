/* lib/sdk/runtime_gecko_exceptionppc__8014F56C.c: ExPPC_PopStackFrame. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014F56C size 0x578 guess: restores registers of one frame */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -inline auto,level=8 -fp_contract off -Cpp_exceptions on -str reuse,pool,readonly */
/* Metrowerks C++ runtime: exception handling for PowerPC (Gecko_ExceptionPPC.cp) */
typedef struct ExceptionTableIndex {
    u32 functionOffset;  /* 0x0, from the start of the code section */
    u32 sizeAndFlags;    /* 0x4, bit 31: the record stands in the index itself; rest: size of the function */
    u32 exceptionOffset; /* 0x8, of the record in the data section */
} ExceptionTableIndex;

typedef struct FragmentInfo {
    ExceptionTableIndex *exceptionStart; /* 0x00 */
    ExceptionTableIndex *exceptionEnd;   /* 0x04 */
    char *codeStart;                     /* 0x08 */
    char *codeEnd;                       /* 0x0C */
    char *dataStart;                     /* 0x10 */
    char *dataEnd;                       /* 0x14 */
    char *toc;                           /* 0x18 */
    s32 active;                          /* 0x1C */
} FragmentInfo;

typedef struct ExceptionRecord {
    u16 flags; /* 0x0, see the EH_ macros */
} ExceptionRecord;

#define EH_SAVED_GPRS(record) ((record)->flags >> 11)
#define EH_SAVED_FPRS(record) (((record)->flags >> 6) & 0x1F)
#define EH_HAS_FRAME_POINTER(record) (((record)->flags >> 4) & 1)
#define EH_IS_LARGE_TABLE(record) (((record)->flags >> 3) & 1)
#define EH_SAVES_FPR_PAIRS(record) (((record)->flags >> 1) & 1)

typedef struct MWExceptionInfo {
    ExceptionRecord *exceptionRecord; /* 0x00 */
    char *currentFunction;            /* 0x04 */
    u8 *actionPointer;                /* 0x08 */
    char *codeSection;                /* 0x0C */
    char *dataSection;                /* 0x10 */
    char *toc;                        /* 0x14 */
} MWExceptionInfo;

typedef struct FPR {
    double d;
    float ps[2]; /* paired single value */
} FPR;

typedef struct ThrowContext {
    FPR fpr[32];              /* 0x000 */
    s32 gpr[32];              /* 0x200 */
    u32 cr;                   /* 0x280 */
    char *sp;                 /* 0x284 */
    char *fp;                 /* 0x288 */
    char *throwSp;            /* 0x28C */
    char *returnAddress;      /* 0x290 */
    char *throwType;          /* 0x294 */
    void *location;           /* 0x298 */
    void *dtor;               /* 0x29C */
    struct CatchInfo *catchInfo; /* 0x2A0 */
} ThrowContext;

/* restores the registers that a function saved and leaves its stack frame; returns its return address */
char *ExPPC_PopStackFrame(ThrowContext *context, MWExceptionInfo *info) {
    ExceptionRecord *record;
    char *callerSp;
    char *savedRegisters;
    s32 savedFprs;
    s32 savedGprs;
    s32 i;
    s32 j;

    record = info->exceptionRecord;
    callerSp = *(char **)context->sp;
    savedFprs = EH_SAVED_FPRS(record);

    if (EH_SAVES_FPR_PAIRS(record)) {
        savedRegisters = callerSp - savedFprs * sizeof(FPR);
    } else {
        savedRegisters = callerSp - savedFprs * sizeof(double);
    }

    if (EH_SAVES_FPR_PAIRS(record)) {
        for (i = 32 - savedFprs, j = 0; i < 32; ++i, ++j) {
            context->fpr[i].ps[0] = ((FPR *)savedRegisters)[j].ps[0];
            context->fpr[i].ps[1] = ((FPR *)savedRegisters)[j].ps[1];
            context->fpr[i].d = ((FPR *)savedRegisters)[j].d;
        }
    } else {
        for (i = 32 - savedFprs, j = 0; i < 32; ++i, ++j) {
            context->fpr[i].d = ((double *)savedRegisters)[j];
        }
    }

    savedGprs = EH_SAVED_GPRS(info->exceptionRecord);
    savedRegisters -= savedGprs * sizeof(s32);
    for (i = 32 - savedGprs, j = 0; i < 32; ++i, ++j) {
        context->gpr[i] = ((s32 *)savedRegisters)[j];
    }

    context->sp = callerSp;
    return *(char **)(callerSp + 4);
}
