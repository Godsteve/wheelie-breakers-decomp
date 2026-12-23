/* lib/libs/nw4r_db_db_assert.c  0x8021BD24-0x8021BD3C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void WarningAlarmFunc___Q24nw4r2dbFP7OSAlarmP9OSContext(void);
extern void *nw4r_db_sConsoleHandle;

/* 8021BD24 size 0x18 none:  */
void WarningAlarmFunc___Q24nw4r2dbFP7OSAlarmP9OSContext(void) {
    if ((void *) nw4r_db_sConsoleHandle != NULL) {
        M2C_FIELD(nw4r_db_sConsoleHandle, s8 *, 0x22) = 0;
    }
}
