/* lib/libs/rvl_sdk_wud_wud__801851C8.c: _WUDGetLinkNumber. Belongs to lib/libs/rvl_sdk_wud_wud.c, kept apart because its declarations differ from its neighbours'. */
/* 801851C8 size 0x3C guess: returns byte 0x6E5 of wcb (linked count) */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);

typedef struct WUDWork {
    /* 0x000 */ u8 unk000[0x6E5];
    /* 0x6E5 */ u8 linkCount;       /* devices that are connected right now */
} WUDWork;
extern WUDWork _wcb;

/* Returns how many wireless devices are connected. The Bluetooth callbacks change the number
   at any time, so interrupts stay off while it is read. */
u8 _WUDGetLinkNumber(void) {
    s32 enabled = OSDisableInterrupts();
    u8 count = _wcb.linkCount;

    OSRestoreInterrupts(enabled);
    return count;
}
