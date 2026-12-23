/* lib/sdk/rvl_os_osreset__8012D438.c: OSReturnToMenu. Belongs to lib/sdk/rvl_os_osreset.c, kept apart because its declarations differ from its neighbours'. */
/* 8012D438 size 0x40 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSReset.c (branch VERSION == RMGK01) */
void OSReport(const char *format, ...);
void OSPanic(const char *file, int line, const char *format, ...);
void __OSReturnToMenu(u8 menuMode);

/* Goes back to the Wii Menu. The error line is only reached when the menu could not be started. */
void OSReturnToMenu(void) {
    __OSReturnToMenu(0);
    OSPanic("OSReset.c", 0x348, "OSReturnToMenu(): Falied to boot system menu.\n");
}
