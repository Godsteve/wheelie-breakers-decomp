/* lib/sdk/runtime_new_handlers.c  0x8014E32C-0x8014E340. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

extern M2C_UNK(*terminate_handler)();
void abort(void);
void dthandler(void);
void duhandler(void);
void terminate(void);

/* 8014E32C size 0x4 likely: default terminate handler, calls abort */
void dthandler(void) {
    abort();
}

/* 8014E330 size 0x4 likely: default unexpected handler, calls terminate */
void duhandler(void) {
    terminate();
}

/* 8014E334 size 0xC proven: calls the terminate handler pointer */
void terminate(void) {
    terminate_handler();
}
