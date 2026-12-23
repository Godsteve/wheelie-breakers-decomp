/* lib/sdk/rvl_os_osreset__8012D478.c: OSReturnToDataManager. Belongs to lib/sdk/rvl_os_osreset.c, kept apart because its declarations differ from its neighbours'. */
/* 8012D478 size 0x40 proven: string OSReturnToDataManager(): Falied to boot system menu */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSReset.c (branch VERSION == RMGK01) */
void OSReport(const char *format, ...);
void OSPanic(const char *file, int line, const char *format, ...);
void __OSReturnToMenu(u8 menuMode);

/* Goes back to the Wii Menu and opens its data manager. The error line is only reached when that failed. */
void OSReturnToDataManager(void) {
    __OSReturnToMenu(1);
    OSPanic("OSReset.c", 858, "OSReturnToDataManager(): Falied to boot system menu.\n");
}
