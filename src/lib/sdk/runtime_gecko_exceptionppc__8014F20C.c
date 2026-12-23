/* lib/sdk/runtime_gecko_exceptionppc__8014F20C.c: ExPPC_FindExceptionRecord. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014F20C size 0x1B0 proven: binary search in the exception table index */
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
    union {
        char *codeStart; /* 0x08 */
        u32 codeAddress;
    };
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

#define ETI_IS_DIRECT(index) ((index)->sizeAndFlags >> 31)
#define ETI_FUNCTION_SIZE(index) ((index)->sizeAndFlags & 0x7FFFFFFF)

typedef struct ExceptionRangeSmall {
    u16 start;  /* 0x0 */
    u16 end;    /* 0x2 */
    u16 action; /* 0x4 */
} ExceptionRangeSmall;

typedef struct ExceptionRangeLarge {
    u32 start;  /* 0x0 */
    u16 range;  /* 0x4, in words */
    u16 action; /* 0x6 */
} ExceptionRangeLarge;

typedef struct ExceptionTableSmall {
    u16 flags;                     /* 0x0 */
    ExceptionRangeSmall ranges[1]; /* 0x2 */
} ExceptionTableSmall;

typedef struct ExceptionTableLarge {
    u16 flags;                     /* 0x0 */
    ExceptionRangeLarge ranges[1]; /* 0x4 */
} ExceptionTableLarge;

s32 ExPPC_FindExceptionFragment(char *returnAddress, FragmentInfo *fragment);

/* finds the exception record of the function and the first action for a return address */
void ExPPC_FindExceptionRecord(char *returnAddress, MWExceptionInfo *info) {
    FragmentInfo fragment;
    ExceptionTableIndex *index;
    ExceptionRecord *record;
    u32 returnOffset;
    s32 low;
    s32 middle;
    s32 high;
    ExceptionTableIndex *table;

    info->exceptionRecord = 0;
    info->actionPointer = 0;

    if (!ExPPC_FindExceptionFragment(returnAddress, &fragment)) {
        return;
    }

    info->codeSection = fragment.codeStart;
    info->dataSection = fragment.dataStart;
    info->toc = fragment.toc;

    table = fragment.exceptionStart;
    returnOffset = (u32)returnAddress - fragment.codeAddress;
    for (low = 0, high = fragment.exceptionEnd - fragment.exceptionStart;;) {
        if (low > high) {
            return;
        }
        middle = (low + high) / 2;
        index = &table[middle];
        if (returnOffset < index->functionOffset) {
            high = middle - 1;
        } else if (returnOffset > index->functionOffset + ETI_FUNCTION_SIZE(index)) {
            low = middle + 1;
        } else {
            break;
        }
    }

    info->currentFunction = fragment.codeStart + index->functionOffset;

    record = ETI_IS_DIRECT(index) ? (ExceptionRecord *)&index->exceptionOffset : (ExceptionRecord *)(fragment.dataStart + index->exceptionOffset);
    info->exceptionRecord = record;

    returnOffset -= index->functionOffset;

    if (EH_IS_LARGE_TABLE(record)) {
        ExceptionRangeLarge *range;

        for (range = ((ExceptionTableLarge *)record)->ranges; range->start != 0; ++range) {
            u32 start = range->start;
            u32 end = start + range->range * 4;

            if (start <= returnOffset && end >= returnOffset) {
                info->actionPointer = (u8 *)record + range->action;
                break;
            }
        }
    } else {
        ExceptionRangeSmall *range;

        for (range = ((ExceptionTableSmall *)record)->ranges; range->start != 0; ++range) {
            if (range->start <= returnOffset && range->end >= returnOffset) {
                info->actionPointer = (u8 *)record + range->action;
                break;
            }
        }
    }
}
