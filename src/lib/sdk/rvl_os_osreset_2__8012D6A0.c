/* lib/sdk/rvl_os_osreset_2__8012D6A0.c: OSResetSystem. Belongs to lib/sdk/rvl_os_osreset_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8012D6A0 size 0x1C proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSReset.c (branch VERSION == RMGK01) */
void OSReport(const char *format, ...);
void OSPanic(const char *file, int line, const char *format, ...);

/* Old way to reset the console. It is no longer supported and only stops with an error. */
void OSResetSystem(int reset, u32 resetCode, int alwaysToMenu) {
    OSPanic("OSReset.c", 1130, "OSResetSystem() is obsoleted. It doesn't work any longer.\n");
}
