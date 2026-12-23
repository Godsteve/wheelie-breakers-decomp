/* lib/sdk/runtime_gecko_exceptionppc__801502EC.c: ExPPC_ThrowHandler. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 801502EC size 0x400 likely: searches the handler and unwinds */
#include "wb/sdk.h"

void __unexpected(void *arg0);
/* wb-cc: GC/3.0a5 */
/* wb-flags: -inline auto,level=8 -fp_contract off -Cpp_exceptions on -str reuse,pool,readonly */
/* Metrowerks C++ runtime: exception handling for PowerPC (Gecko_ExceptionPPC.cp) */
#pragma cplusplus on
extern "C" {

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

typedef struct CatchInfo {
    void *location;       /* 0x00 */
    void *typeInfo;       /* 0x04 */
    void *dtor;           /* 0x08 */
    void *sublocation;    /* 0x0C */
    s32 pointerCopy;      /* 0x10 */
    void *stackPointer;   /* 0x14 */
} CatchInfo;

typedef struct ActionIterator {
    MWExceptionInfo info; /* 0x00 */
    char *currentSp;      /* 0x18 */
    char *currentFp;      /* 0x1C */
    s32 currentR31;       /* 0x20 */
} ActionIterator;

u8 ExPPC_NextAction(ActionIterator *iterator);
void ExPPC_FindExceptionRecord(char *returnAddress, MWExceptionInfo *info);
void ExPPC_UnwindStack(ThrowContext *context, MWExceptionInfo *info, void *catcher);
void ExPPC_LongJump(ThrowContext *context, char *toc, char *target);
s8 __throw_catch_compare(const char *throwType, const char *catchType, s32 *offset);
void terminate(void);

static inline u8 CurrentAction(const ActionIterator *iterator) {
    if (iterator->info.actionPointer == 0) {
        return 0;
    }
    return *iterator->info.actionPointer & EHA_TYPE_MASK;
}

/* is the thrown type in the exception specification? */
static inline s32 IsInSpecification(char *throwType, EHSpecification *specification) {
    s32 i;
    s32 offset;

    for (i = 0; i < specification->specs; ++i) {
        if (__throw_catch_compare(throwType, specification->spec[i], &offset)) {
            return 1;
        }
    }
    return 0;
}

/* goes on at the call of __unexpected() for an exception that the specification does not allow */
static inline void HandleUnexpected(ThrowContext *context, MWExceptionInfo *info, EHSpecification *block) {
    CatchInfo *caught;

    ExPPC_UnwindStack(context, info, block);
    caught = (CatchInfo *)(context->fp + block->catchInfoOffset);
    caught->location = context->location;
    caught->typeInfo = context->throwType;
    caught->dtor = context->dtor;
    caught->stackPointer = block;
    ExPPC_LongJump(context, info->toc, info->currentFunction + block->pcOffset);
}

/* finds the catch block for an exception, unwinds the stack up to it and goes on there */
void ExPPC_ThrowHandler(ThrowContext *context) {
    MWExceptionInfo info;
    ActionIterator iterator;
    CatchInfo *caught;
    s32 offset;
    u8 action;

    ExPPC_FindExceptionRecord(context->returnAddress, &info);
    if (info.exceptionRecord == 0) {
        terminate();
    }
    context->fp = EH_HAS_FRAME_POINTER(info.exceptionRecord) ? (char *)context->gpr[31] : context->sp;

    if (context->throwType == 0) {
        /* "throw;": the exception of the active catch block is thrown again */
        iterator.info = info;
        iterator.currentSp = context->sp;
        iterator.currentFp = context->fp;
        iterator.currentR31 = context->gpr[31];

        for (action = CurrentAction(&iterator);; action = ExPPC_NextAction(&iterator)) {
            switch (action) {
                case 0:
                case EHA_DESTROY_LOCAL:
                case EHA_DESTROY_LOCAL_COND:
                case EHA_DESTROY_LOCAL_POINTER:
                case EHA_DESTROY_LOCAL_ARRAY:
                case EHA_DESTROY_BASE:
                case EHA_DESTROY_MEMBER:
                case EHA_DESTROY_MEMBER_COND:
                case EHA_DESTROY_MEMBER_ARRAY:
                case EHA_DELETE_POINTER:
                case EHA_DELETE_POINTER_COND:
                case EHA_CATCH_BLOCK:
                case EHA_CATCH_BLOCK_32:
                case EHA_SPECIFICATION:
                    continue;
                case EHA_ACTIVE_CATCH_BLOCK:
                    break;
                default:
                    terminate();
                    break;
            }
            break;
        }

        caught = (CatchInfo *)(iterator.currentFp + ((EHActiveCatchBlock *)iterator.info.actionPointer)->catchInfoOffset);
        context->throwType = (char *)caught->typeInfo;
        context->location = caught->location;
        context->dtor = 0;
        context->catchInfo = caught;
    } else {
        context->catchInfo = 0;
    }

    iterator.info = info;
    iterator.currentSp = context->sp;
    iterator.currentFp = context->fp;
    iterator.currentR31 = context->gpr[31];

    for (action = CurrentAction(&iterator);; action = ExPPC_NextAction(&iterator)) {
        switch (action) {
            case 0:
            case EHA_DESTROY_LOCAL:
            case EHA_DESTROY_LOCAL_COND:
            case EHA_DESTROY_LOCAL_POINTER:
            case EHA_DESTROY_LOCAL_ARRAY:
            case EHA_DESTROY_BASE:
            case EHA_DESTROY_MEMBER:
            case EHA_DESTROY_MEMBER_COND:
            case EHA_DESTROY_MEMBER_ARRAY:
            case EHA_DELETE_POINTER:
            case EHA_DELETE_POINTER_COND:
            case EHA_ACTIVE_CATCH_BLOCK:
                continue;
            case EHA_CATCH_BLOCK_32:
                if (__throw_catch_compare(context->throwType, ((EHCatchBlock32 *)iterator.info.actionPointer)->catchType, &offset)) {
                    break;
                }
                continue;
            case EHA_CATCH_BLOCK:
                if (__throw_catch_compare(context->throwType, ((EHCatchBlock *)iterator.info.actionPointer)->catchType, &offset)) {
                    break;
                }
                continue;
            case EHA_SPECIFICATION:
                if (!IsInSpecification(context->throwType, (EHSpecification *)iterator.info.actionPointer)) {
                    HandleUnexpected(context, &info, (EHSpecification *)iterator.info.actionPointer);
                }
                continue;
            default:
                terminate();
                break;
        }
        break;
    }

    if (action == EHA_CATCH_BLOCK_32) {
        EHCatchBlock32 *block = (EHCatchBlock32 *)iterator.info.actionPointer;

        ExPPC_UnwindStack(context, &info, block);
        caught = (CatchInfo *)(context->fp + block->catchInfoOffset);
        caught->location = context->location;
        caught->typeInfo = context->throwType;
        caught->dtor = context->dtor;
        if (*context->throwType == '*') {
            caught->sublocation = &caught->pointerCopy;
            caught->pointerCopy = *(s32 *)context->location + offset;
        } else {
            caught->sublocation = (char *)context->location + offset;
        }
        ExPPC_LongJump(context, info.toc, info.currentFunction + block->catchPcOffset);
    } else {
        EHCatchBlock *block = (EHCatchBlock *)iterator.info.actionPointer;

        ExPPC_UnwindStack(context, &info, block);
        caught = (CatchInfo *)(context->fp + block->catchInfoOffset);
        caught->location = context->location;
        caught->typeInfo = context->throwType;
        caught->dtor = context->dtor;
        if (*context->throwType == '*') {
            caught->sublocation = &caught->pointerCopy;
            caught->pointerCopy = *(s32 *)context->location + offset;
        } else {
            caught->sublocation = (char *)context->location + offset;
        }
        ExPPC_LongJump(context, info.toc, info.currentFunction + block->catchPcOffset);
    }
}

}
#pragma cplusplus reset
