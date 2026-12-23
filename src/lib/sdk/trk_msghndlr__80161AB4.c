/* lib/sdk/trk_msghndlr__80161AB4.c: TRKDoSetOption. Belongs to lib/sdk/trk_msghndlr.c, kept apart because its declarations differ from its neighbours'. */
/* 80161AB4 size 0xCC proven: string MetroTRK Option : SerialIO */
#include "wb/sdk.h"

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

extern u32 g_CurrentSequence;

void *TRK_memset(void *dst, int value, u32 size);
int TRKWriteUARTN(const void *bytes, u32 length);
void usr_puts_serial(const char *text);
void SetUseSerialIO(u8 enable);

/* sends an answer without data */
static int TRKStandardACK(TRKBuffer *buffer, u8 commandID, u8 replyError) {
    CommandReply reply;

    TRK_memset(&reply, 0, sizeof(CommandReply));
    reply.commandID = commandID;
    reply.sequence = g_CurrentSequence++;
    reply.length = sizeof(CommandReply);
    reply.replyError.b = replyError;
    reply.sequence = g_CurrentSequence++;
    TRKWriteUARTN(&reply, sizeof(CommandReply));
    return 0;
}

/* Debugger command that changes an option. Option 1 switches the output over the serial line on or off. Every
 * option is answered with "done". */
int TRKDoSetOption(TRKBuffer *message) {
    u8 enable = message->data[0xC];

    if (message->data[8] == 1) {
        usr_puts_serial("\nMetroTRK Option : SerialIO - ");
        if (enable) {
            usr_puts_serial("Enable\n");
        } else {
            usr_puts_serial("Disable\n");
        }
        SetUseSerialIO(enable);
    }
    TRKStandardACK(message, 0x80, 0);
    return 0;
}
