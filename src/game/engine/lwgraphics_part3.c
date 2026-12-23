/* game/engine/lwgraphics_part3.c  0x800172D4-0x80017330. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CLwGraphics_SetHalfRate(CLwGraphics *self, s32 arg1);
void CLwGraphics_SetThirdRate(CLwGraphics *self, s32 arg1);
void fn_8001732C(void);

/* 800172D4 size 0x2C proven: flag +2C, swap then waits two retraces */
void CLwGraphics_SetHalfRate(CLwGraphics *self, s32 arg1) {
    if (arg1 != 0) {
        self->halfRate = 1;
        self->thirdRate = 0;
        return;
    }
    self->halfRate = 0;
    self->thirdRate = 0;
}

/* 80017300 size 0x2C proven: flag +2D, swap then waits three retraces */
void CLwGraphics_SetThirdRate(CLwGraphics *self, s32 arg1) {
    if (arg1 != 0) {
        self->halfRate = 0;
        self->thirdRate = 1;
        return;
    }
    self->halfRate = 0;
    self->thirdRate = 0;
}

/* 8001732C size 0x4 none:  | live: ran only where expected */
void fn_8001732C(void) {

}
