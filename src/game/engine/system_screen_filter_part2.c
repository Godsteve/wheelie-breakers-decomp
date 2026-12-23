/* game/engine/system_screen_filter_part2.c  0x80022C50-0x80022CC8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void GXCopyTex(u32 arg0, s32 arg1);
void GXInvalidateTexAll(void);
void GXPixModeSync(void);
void GXSetTexCopyDst(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GXSetTexCopySrc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void ScreenFilter_Capture(ScreenFilter *self);

/* 80022C50 size 0x78 proven: copies the screen to the colour texture */
void ScreenFilter_Capture(ScreenFilter *self) {
    void *temp_r4;
    void *temp_r5;

    temp_r4 = self->captureTexture;
    if (temp_r4 != NULL) {
        GXSetTexCopySrc(0, 0, (s32) M2C_FIELD(temp_r4, u16 *, 0), (s32) M2C_FIELD(temp_r4, u16 *, 2));
        temp_r5 = self->captureTexture;
        GXSetTexCopyDst((s32) M2C_FIELD(temp_r5, u16 *, 0), (s32) M2C_FIELD(temp_r5, u16 *, 2), M2C_FIELD(temp_r5, s32 *, 0xC), 0);
        GXCopyTex(M2C_FIELD(self->captureTexture, u32 *, 4), 0);
        GXPixModeSync();
        GXInvalidateTexAll();
    }
}
