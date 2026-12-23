/* lib/sdk/runtime_gecko_exceptionppc__8014FAE4.c: ExPPC_UnwindStack. Belongs to lib/sdk/runtime_gecko_exceptionppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014FAE4 size 0x50C likely: runs destructors down to the catch frame */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -inline auto,level=8 -fp_contract off -Cpp_exceptions on -str reuse,pool,readonly */
/* Metrowerks C++ runtime: exception handling for PowerPC (Gecko_ExceptionPPC.cp) */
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

#define DESTROY(dtor, object, mode) ((Destructor)(dtor))((object), (mode))

char *ExPPC_PopStackFrame(ThrowContext *context, MWExceptionInfo *info);
void ExPPC_FindExceptionRecord(char *returnAddress, MWExceptionInfo *info);
void terminate(void);

/* runs the actions of all stack frames up to the catch block that takes the exception */
void ExPPC_UnwindStack(ThrowContext *context, MWExceptionInfo *info, void *catcher) {
    u8 *action;
    u8 type;
    char *pointer;
    s32 elements;
    s32 elementSize;

    for (;;) {
        if (info->actionPointer == 0) {
            char *returnAddress = ExPPC_PopStackFrame(context, info);

            ExPPC_FindExceptionRecord(returnAddress, info);
            if (info->exceptionRecord == 0) {
                terminate();
            }
            context->fp = EH_HAS_FRAME_POINTER(info->exceptionRecord) ? (char *)context->gpr[31] : context->sp;
            continue;
        }

        action = info->actionPointer;
        type = *action;
        switch (type & EHA_TYPE_MASK) {
            case EHA_BRANCH:
                info->actionPointer = (u8 *)info->exceptionRecord + ((EHBranch *)action)->target;
                break;
            case EHA_DESTROY_LOCAL: {
                EHDestroyLocal *object = (EHDestroyLocal *)action;

                DESTROY(object->dtor, context->fp + object->local, -1);
                info->actionPointer += sizeof(EHDestroyLocal);
                break;
            }
            case EHA_DESTROY_LOCAL_COND: {
                EHDestroyLocalCond *object = (EHDestroyLocalCond *)action;
                s8 cond;

                if (object->flags >> 7) {
                    cond = (s8)context->gpr[object->cond];
                } else {
                    cond = *(s8 *)(context->fp + object->cond);
                }
                if (cond) {
                    DESTROY(object->dtor, context->fp + object->local, -1);
                }
                info->actionPointer += sizeof(EHDestroyLocalCond);
                break;
            }
            case EHA_DESTROY_LOCAL_POINTER: {
                EHDestroyLocalPointer *object = (EHDestroyLocalPointer *)action;

                pointer = (char *)((object->flags >> 7) ? (s32)context->gpr[object->pointer] : *(s32 *)(context->fp + object->pointer));
                DESTROY(object->dtor, pointer, -1);
                info->actionPointer += sizeof(EHDestroyLocalPointer);
                break;
            }
            case EHA_DESTROY_LOCAL_ARRAY: {
                EHDestroyLocalArray *object = (EHDestroyLocalArray *)action;

                pointer = context->fp + object->localArray;
                elements = object->elements;
                elementSize = object->elementSize;
                for (pointer += elementSize * elements; elements > 0; --elements) {
                    pointer -= elementSize;
                    DESTROY(object->dtor, pointer, -1);
                }
                info->actionPointer += sizeof(EHDestroyLocalArray);
                break;
            }
            case EHA_DESTROY_BASE: {
                EHDestroyMember *object = (EHDestroyMember *)action;

                pointer = (char *)((object->flags >> 7) ? (s32)context->gpr[object->objectPointer] : *(s32 *)(context->fp + object->objectPointer));
                DESTROY(object->dtor, pointer + object->offset, 0);
                info->actionPointer += sizeof(EHDestroyMember);
                break;
            }
            case EHA_DESTROY_MEMBER: {
                EHDestroyMember *object = (EHDestroyMember *)action;

                pointer = (char *)((object->flags >> 7) ? (s32)context->gpr[object->objectPointer] : *(s32 *)(context->fp + object->objectPointer));
                DESTROY(object->dtor, pointer + object->offset, -1);
                info->actionPointer += sizeof(EHDestroyMember);
                break;
            }
            case EHA_DESTROY_MEMBER_COND: {
                EHDestroyMemberCond *object = (EHDestroyMemberCond *)action;
                s16 cond;

                pointer = (char *)(((object->flags >> 6) & 1) ? context->gpr[object->objectPointer] : *(s32 *)(context->fp + object->objectPointer));
                if ((object->flags >> 7) & 1) {
                    cond = (s16)context->gpr[object->cond];
                } else {
                    cond = *(s16 *)(context->fp + object->cond);
                }
                if (cond) {
                    DESTROY(object->dtor, pointer + object->offset, 0);
                }
                info->actionPointer += sizeof(EHDestroyMemberCond);
                break;
            }
            case EHA_DESTROY_MEMBER_ARRAY: {
                EHDestroyMemberArray *object = (EHDestroyMemberArray *)action;

                pointer = (char *)((object->flags >> 7) ? (s32)context->gpr[object->objectPointer] : *(s32 *)(context->fp + object->objectPointer));
                elements = object->elements;
                elementSize = object->elementSize;
                pointer += object->offset;
                for (pointer += elementSize * elements; elements > 0; --elements) {
                    pointer -= elementSize;
                    DESTROY(object->dtor, pointer, -1);
                }
                info->actionPointer += sizeof(EHDestroyMemberArray);
                break;
            }
            case EHA_DELETE_POINTER: {
                EHDeletePointer *object = (EHDeletePointer *)action;

                pointer = (char *)((object->flags >> 7) ? (s32)context->gpr[object->objectPointer] : *(s32 *)(context->fp + object->objectPointer));
                ((DeleteFunction)object->deleteFunction)(pointer);
                info->actionPointer += sizeof(EHDeletePointer);
                break;
            }
            case EHA_DELETE_POINTER_COND: {
                EHDeletePointerCond *object = (EHDeletePointerCond *)action;
                s8 cond;

                pointer = (char *)(((object->flags >> 6) & 1) ? context->gpr[object->objectPointer] : *(s32 *)(context->fp + object->objectPointer));
                if ((object->flags >> 7) & 1) {
                    cond = (s8)context->gpr[object->cond];
                } else {
                    cond = *(s8 *)(context->fp + object->cond);
                }
                if (cond) {
                    ((DeleteFunction)object->deleteFunction)(pointer);
                }
                info->actionPointer += sizeof(EHDeletePointerCond);
                break;
            }
            case EHA_CATCH_BLOCK:
                if (catcher == action) {
                    return;
                }
                info->actionPointer = action + sizeof(EHCatchBlock);
                break;
            case EHA_CATCH_BLOCK_32:
                if (catcher == action) {
                    return;
                }
                info->actionPointer = action + sizeof(EHCatchBlock32);
                break;
            case EHA_ACTIVE_CATCH_BLOCK: {
                CatchInfo *caught = (CatchInfo *)(context->fp + ((EHActiveCatchBlock *)action)->catchInfoOffset);

                if (caught->dtor) {
                    if (context->location == caught->location) {
                        context->dtor = caught->dtor; /* thrown again: the exception lives on */
                    } else {
                        DESTROY(caught->dtor, caught->location, -1);
                    }
                }
                info->actionPointer += sizeof(EHActiveCatchBlock);
                break;
            }
            case EHA_SPECIFICATION:
                if (catcher == action) {
                    return;
                }
                info->actionPointer = (((EHSpecification *)action)->specs * sizeof(char *) + 12) + action;
                break;
            default:
                terminate();
                break;
        }

        if (type & EHA_END_BIT) {
            info->actionPointer = 0;
        }
    }
}
