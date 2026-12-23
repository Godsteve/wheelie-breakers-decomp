/* game/engine/lwgraphics.c  0x80016950-0x80016988. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CLwGraphics_Create(void);
extern s32 g_graphics;
s32 operator_new(s32 arg0, s32 arg1);

/* 80016950 size 0x38 proven: allocates singleton 803B1E98 (file name LwGraphics.cpp in panic call) */
void CLwGraphics_Create(void) {
    if ((s32) g_graphics == 0) {
        g_graphics = operator_new(0x38, 0);
    }
}
