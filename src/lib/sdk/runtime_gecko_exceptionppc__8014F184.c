/* lib/sdk/runtime_gecko_exceptionppc__8014F184.c: ExPPC_FindExceptionFragment. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014F184 size 0x88 likely: finds the fragment for a code address */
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

typedef struct __eti_init_info {
    ExceptionTableIndex *etiStart; /* 0x0 */
    ExceptionTableIndex *etiEnd;   /* 0x4 */
    char *codeStart;               /* 0x8 */
    u32 codeSize;                  /* 0xC */
} __eti_init_info;

typedef struct ProcessInfo {
    __eti_init_info *exceptionInfo; /* 0x0 */
    char *toc;                      /* 0x4 */
    s32 active;                     /* 0x8 */
} ProcessInfo;

#define FRAGMENT_COUNT 1

extern ProcessInfo fragmentinfo_802C42A8[FRAGMENT_COUNT];

/* finds the program part that holds a return address */
s32 ExPPC_FindExceptionFragment(char *returnAddress, FragmentInfo *fragment) {
    ProcessInfo *process;
    __eti_init_info *info;
    s32 i;

    for (i = 0, process = fragmentinfo_802C42A8; i < FRAGMENT_COUNT; ++i, ++process) {
        if (process->active) {
            for (info = process->exceptionInfo;; ++info) {
                if (info->codeSize == 0) {
                    break;
                }
                if (returnAddress >= info->codeStart && returnAddress < info->codeStart + info->codeSize) {
                    fragment->exceptionStart = info->etiStart;
                    fragment->exceptionEnd = info->etiEnd;
                    fragment->codeStart = 0;
                    fragment->codeEnd = 0;
                    fragment->dataStart = 0;
                    fragment->dataEnd = 0;
                    fragment->toc = process->toc;
                    fragment->active = process->active;
                    return 1;
                }
            }
        }
    }
    return 0;
}
