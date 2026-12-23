/* lib/sdk/rvl_os_osreset__8012D618.c: __OSHotResetForError. Belongs to lib/sdk/rvl_os_osreset.c, kept apart because its declarations differ from its neighbours'. */
/* 8012D618 size 0x58 likely: __OSInitSTM if needed and __OSHotReset */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSReset.c (branch VERSION == RMGK01) */
void OSReport(const char *format, ...);
void OSPanic(const char *file, int line, const char *format, ...);
extern s32 __OSInNandBoot;
extern s32 __OSInReboot;

s32 __OSInitSTM(void);
void __OSHotReset(void);

/* Resets the console after an error. After a start from NAND or a restart the STM part of the
 * firmware is opened first. */
void __OSHotResetForError(void) {
    if (__OSInNandBoot || __OSInReboot) {
        __OSInitSTM();
    }

    __OSHotReset();
    OSPanic("OSReset.c", 0x3D3, "__OSHotReset(): Falied to reset system.\n");
}
