/* lib/sdk/trk_debuggerdriver__80166204.c: DBInitInterrupts. Belongs to lib/sdk/trk_debuggerdriver.c, kept apart because its declarations differ from its neighbours'. */
/* 80166204 size 0x54 proven: installs the debug interrupt handler */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a3 */
/* wb-flags: -ipa file -inline auto,level=3 */

typedef void (*InterruptHandler)(s16 interrupt, OSContext *context);

extern InterruptHandler __DBDbgCallback;

u32 __OSMaskInterrupts(u32 mask);
u32 __OSUnmaskInterrupts(u32 mask);
InterruptHandler __OSSetInterruptHandler(s16 interrupt, InterruptHandler handler);
void __DBMtrHandler(s16 interrupt, OSContext *context);
void __DBIntrHandler(s16 interrupt, OSContext *context);

/* turns on the interrupt with which the debugger in the PC reports data (0x19 = PI debug, bit 0x40) */
void DBInitInterrupts(void) {
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    __DBDbgCallback = __DBMtrHandler;
    __OSSetInterruptHandler(0x19, __DBIntrHandler);
    __OSUnmaskInterrupts(0x40);
}
