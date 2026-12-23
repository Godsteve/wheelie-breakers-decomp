/* lib/sdk/runtime_new_handlers__8014E340.c: unexpected. Belongs to lib/sdk/runtime_new_handlers.c, kept apart because its declarations differ from its neighbours'. */
/* 8014E340 size 0xC proven: calls the unexpected handler pointer */
#include "wb/sdk.h"

extern M2C_UNK (*unexpected_handler)();

void unexpected(void) {
    unexpected_handler();
}
