/* lib/sdk/runtime_gecko_exceptionppc_part2.c  0x80150830-0x80150868. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void __end__catch(void *arg0);

/* 80150830 size 0x2C proven: destroys the exception object */
void __end__catch(void *arg0) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r0 != 0) {
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 8);
        if (temp_r12 != NULL) {
            temp_r12(temp_r0, -1);
        }
    }
}

/* 8015085C size 0xC proven: returns the string bad_exception */
static s32 lbl_80293DD4[3] = { 0x6261645F, 0x65786365, 0x7074696F }; /* extra bytes: 1 */

s32 *bad_exception_what(void) {
    return "bad_exception";
}
