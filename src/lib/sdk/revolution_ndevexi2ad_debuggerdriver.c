/* lib/sdk/revolution_ndevexi2ad_debuggerdriver.c  0x80166160-0x80166184. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

extern M2C_UNK(*__DBMtrCallback)(M2C_UNK);
extern s8 __DBEXIInputFlag;
void __DBMtrHandler(void);

/* 80166160 size 0x24 exact match: sets the input flag and calls the callback */
void __DBMtrHandler(void) {
    __DBEXIInputFlag = 1;
    if (((M2C_UNK (*)(M2C_UNK)) __DBMtrCallback) != NULL) {
        __DBMtrCallback(0);
    }
}
