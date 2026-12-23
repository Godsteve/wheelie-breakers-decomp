/* wb-cc: GC/2.7 */
/* wb-flags: -inline on,deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

typedef struct CommandReply {
    u32 length;                 /* 0x00 always 0x40 */
    u8 commandID;               /* 0x04 */
    union {
        u8 b;
        u32 r;
    } replyError;               /* 0x08 */
    u32 sequence;               /* 0x0C */
    u8 data[0x30];              /* 0x10 */
} CommandReply;                 /* size 0x40 */

typedef struct TRKExceptionStatus {
    u32 PC;                     /* 0x0 */
    u32 PCInstruction;          /* 0x4 */
    u16 exceptionID;            /* 0x8 */
    u16 pad;                    /* 0xA */
    u8 inTRK;                   /* 0xC */
    u8 exceptionDetected;       /* 0xD */
} TRKExceptionStatus;
extern TRKExceptionStatus gTRKExceptionStatus;

void *TRK_memset(void *dst, int value, u32 size);
int TRKTargetReadInstruction(void *data, u32 start);
int TRKAppendBuffer_ui8(TRKBuffer *buffer, const u8 *data, int count);

/* Adds a report about an exception inside the debugger to the message for the PC: address, instruction and
 * number of the exception. */
void TRKTargetAddExceptionInfo(TRKBuffer *buffer) {
    u32 instruction;
    CommandReply reply;

    TRK_memset(&reply, 0, sizeof(CommandReply));
    reply.length = sizeof(CommandReply);
    /* 0x91 is the report about an exception */
    reply.commandID = 0x91;
    reply.replyError.r = gTRKExceptionStatus.PC;
    TRKTargetReadInstruction(&instruction, gTRKExceptionStatus.PC);
    /* the instruction at that place; the field name comes from another message */
    reply.sequence = instruction;
    *(u32 *)reply.data = gTRKExceptionStatus.exceptionID;
    TRKAppendBuffer_ui8(buffer, (u8 *)&reply, sizeof(CommandReply));
}
