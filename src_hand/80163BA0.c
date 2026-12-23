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

/* registers of the debugged program */
typedef struct ProcessorState_PPC {
    u32 GPR[32];                        /* 0x000 */
    u32 PC;                             /* 0x080 */
    u8 floatAndExtended[0x2F8 - 0x84];  /* 0x084 floating point and special registers */
    u32 exceptionID;                    /* 0x2F8 */
    u8 graphicsAndPaired[0x430 - 0x2FC];/* 0x2FC */
} ProcessorState_PPC;                   /* size 0x430 */
extern ProcessorState_PPC gTRKCPUState;

void *TRK_memset(void *dst, int value, u32 size);
int TRKTargetReadInstruction(void *data, u32 start);
int TRKAppendBuffer_ui8(TRKBuffer *buffer, const u8 *data, int count);

/* Adds a report about the stopped program to the message for the PC: address, instruction and number of the
 * exception. Returns the error of adding it. */
int TRKTargetAddStopInfo(TRKBuffer *buffer) {
    int error;
    CommandReply reply;
    u32 instruction;

    TRK_memset(&reply, 0, sizeof(CommandReply));
    reply.length = sizeof(CommandReply);
    /* 0x90 is the report "program has stopped" */
    reply.commandID = 0x90;
    reply.replyError.r = gTRKCPUState.PC;
    TRKTargetReadInstruction(&instruction, gTRKCPUState.PC);
    /* the instruction at that place; the field name comes from another message */
    reply.sequence = instruction;
    *(u32 *)reply.data = gTRKCPUState.exceptionID & 0xFFFF;
    error = TRKAppendBuffer_ui8(buffer, (u8 *)&reply, sizeof(CommandReply));
    return error;
}
