/* lib/sdk/runtime_gecko_exceptionppc__8014F3BC.c: ExPPC_NextAction. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014F3BC size 0x1B0 guess: steps to the next action or frame */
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

enum {
    EHA_BRANCH = 1,
    EHA_DESTROY_LOCAL,
    EHA_DESTROY_LOCAL_COND,
    EHA_DESTROY_LOCAL_POINTER,
    EHA_DESTROY_LOCAL_ARRAY,
    EHA_DESTROY_BASE,
    EHA_DESTROY_MEMBER,
    EHA_DESTROY_MEMBER_COND,
    EHA_DESTROY_MEMBER_ARRAY,
    EHA_DELETE_POINTER,
    EHA_DELETE_POINTER_COND,
    EHA_CATCH_BLOCK,
    EHA_ACTIVE_CATCH_BLOCK,
    EHA_TERMINATE,
    EHA_SPECIFICATION,
    EHA_CATCH_BLOCK_32
};

#define EHA_END_BIT 0x80
#define EHA_TYPE_MASK 0x7F

typedef void (*Destructor)(void *object, s16 mode);
typedef void (*DeleteFunction)(void *object);

typedef struct { u8 action; u8 pad; u16 target; } EHBranch;
typedef struct { u8 action; u8 pad; s16 local; void *dtor; } EHDestroyLocal;
typedef struct { u8 action; u8 flags; s16 cond; s16 local; void *dtor; } EHDestroyLocalCond;
typedef struct { u8 action; u8 flags; s16 pointer; void *dtor; } EHDestroyLocalPointer;
typedef struct { u8 action; u8 pad; s16 localArray; u16 elements; u16 elementSize; void *dtor; } EHDestroyLocalArray;
typedef struct { u8 action; u8 flags; s16 objectPointer; s32 offset; void *dtor; } EHDestroyMember;
typedef struct { u8 action; u8 flags; s16 cond; s16 objectPointer; s32 offset; void *dtor; } EHDestroyMemberCond;
typedef struct { u8 action; u8 flags; s16 objectPointer; s32 offset; s32 elements; s32 elementSize; void *dtor; } EHDestroyMemberArray;
typedef struct { u8 action; u8 flags; s16 objectPointer; void *deleteFunction; } EHDeletePointer;
typedef struct { u8 action; u8 flags; s16 cond; s16 objectPointer; void *deleteFunction; } EHDeletePointerCond;
typedef struct { u8 action; u8 pad[3]; char *catchType; u16 catchPcOffset; s16 catchInfoOffset; } EHCatchBlock;
typedef struct { u8 action; u8 pad; s16 catchInfoOffset; } EHActiveCatchBlock;
typedef struct { u8 action; u8 pad; u16 specs; s32 pcOffset; s32 catchInfoOffset; char *spec[1]; } EHSpecification;
typedef struct { u8 action; u8 pad[3]; char *catchType; s32 catchPcOffset; s32 catchInfoOffset; } EHCatchBlock32;

typedef struct ActionIterator {
    MWExceptionInfo info; /* 0x00 */
    char *currentSp;      /* 0x18 */
    char *currentFp;      /* 0x1C */
    s32 currentR31;       /* 0x20 */
} ActionIterator;

void ExPPC_FindExceptionRecord(char *returnAddress, MWExceptionInfo *info);
void terminate(void);

/* moves on to the next action, across stack frames where needed; returns its type */
u8 ExPPC_NextAction(ActionIterator *iterator) {
    u8 type;

    for (;;) {
        if (iterator->info.actionPointer == 0 || (*iterator->info.actionPointer & EHA_END_BIT)) {
            char *sp;
            s32 savedGprs;

            sp = *(char **)iterator->currentSp;
            savedGprs = EH_SAVED_GPRS(iterator->info.exceptionRecord);
            if (savedGprs) {
                iterator->currentR31 = *(s32 *)(sp - EH_SAVED_FPRS(iterator->info.exceptionRecord) * 8 - 4);
            }

            ExPPC_FindExceptionRecord(*(char **)(sp + 4), &iterator->info);
            if (iterator->info.exceptionRecord == 0) {
                terminate();
            }

            iterator->currentSp = sp;
            iterator->currentFp = EH_HAS_FRAME_POINTER(iterator->info.exceptionRecord) ? (char *)iterator->currentR31 : sp;
            if (iterator->info.actionPointer == 0) {
                continue;
            }
        } else {
            switch (*iterator->info.actionPointer) {
                case EHA_DESTROY_LOCAL:
                    iterator->info.actionPointer += sizeof(EHDestroyLocal);
                    break;
                case EHA_DESTROY_LOCAL_COND:
                    iterator->info.actionPointer += sizeof(EHDestroyLocalCond);
                    break;
                case EHA_DESTROY_LOCAL_POINTER:
                    iterator->info.actionPointer += sizeof(EHDestroyLocalPointer);
                    break;
                case EHA_DESTROY_LOCAL_ARRAY:
                    iterator->info.actionPointer += sizeof(EHDestroyLocalArray);
                    break;
                case EHA_DESTROY_BASE:
                case EHA_DESTROY_MEMBER:
                    iterator->info.actionPointer += sizeof(EHDestroyMember);
                    break;
                case EHA_DESTROY_MEMBER_COND:
                    iterator->info.actionPointer += sizeof(EHDestroyMemberCond);
                    break;
                case EHA_DESTROY_MEMBER_ARRAY:
                    iterator->info.actionPointer += sizeof(EHDestroyMemberArray);
                    break;
                case EHA_DELETE_POINTER:
                    iterator->info.actionPointer += sizeof(EHDeletePointer);
                    break;
                case EHA_DELETE_POINTER_COND:
                    iterator->info.actionPointer += sizeof(EHDeletePointerCond);
                    break;
                case EHA_CATCH_BLOCK:
                    iterator->info.actionPointer += sizeof(EHCatchBlock);
                    break;
                case EHA_CATCH_BLOCK_32:
                    iterator->info.actionPointer += sizeof(EHCatchBlock32);
                    break;
                case EHA_ACTIVE_CATCH_BLOCK:
                    iterator->info.actionPointer += sizeof(EHActiveCatchBlock);
                    break;
                case EHA_SPECIFICATION:
                    iterator->info.actionPointer += ((EHSpecification *)iterator->info.actionPointer)->specs * 4 + 12;
                    break;
                default:
                    terminate();
                    break;
            }
        }
        break;
    }

    type = *iterator->info.actionPointer & EHA_TYPE_MASK;
    if (type == EHA_BRANCH) {
        iterator->info.actionPointer = (u8 *)iterator->info.exceptionRecord + ((EHBranch *)iterator->info.actionPointer)->target;
        type = *iterator->info.actionPointer & EHA_TYPE_MASK;
    }
    return type;
}
