/* game/engine/lwgraphics_part2.c  0x80016DEC-0x80016FF8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CLwGraphics_CalcLate(void);
void CLwGraphics_CalcMain(void);
void CLwGraphics_CopyDisp(CLwGraphics *self);
void CLwGraphics_Draw(CLwGraphics *self);
void CLwGraphics_GetClearColor(CLwGraphics *self, u8 *arg1, u8 *arg2, u8 *arg3);
void CLwGraphics_SetClearColor(CLwGraphics *self, u8 r, u8 g, u8 b);
void DebugFont_Draw(DebugFont *self, u32 arg1, u32 arg2);
void FontMgr_Flush(void *arg0, u32 arg1, u32 arg2);
void GXCopyDisp(u32 arg0, s32 arg1);
void GXSetColorUpdate(s32 arg0);
void GXSetCopyClear(ColorRGBA color, u32 depth);
void GXSetZMode(s32 arg0, s32 arg1, s32 arg2);
void SceneManager_CalcLate(SceneManager *self);
void SceneManager_CalcMain(SceneManager *self);
void SceneManager_Draw(SceneManager *self);
void SceneManager_DrawFade(SceneManager *self);
extern void *gFontMgr;
extern DebugFont *g_debugFont;
extern SceneManager *g_sceneManager;

/* 80016DEC size 0x8 tested: tail call to SceneManager_CalcMain | live: off: the riders are no longer drawn at the right place/vanish, on again they return */
void CLwGraphics_CalcMain(void) {
    SceneManager_CalcMain(g_sceneManager);
}

/* 80016DF4 size 0x8 likely: tail call to SceneManager_CalcLate | live: ran only where expected */
void CLwGraphics_CalcLate(void) {
    SceneManager_CalcLate(g_sceneManager);
}

/* 80016DFC size 0x58 proven: draws scenes, debug text and fade */
void CLwGraphics_Draw(CLwGraphics *self) {
    SceneManager_Draw(g_sceneManager);
    DebugFont_Draw(g_debugFont, (u32) self->width, (u32) self->height);
    FontMgr_Flush(gFontMgr, (u32) self->width, (u32) self->height);
    SceneManager_DrawFade(g_sceneManager);
}

/* 80016E54 size 0x54 proven: GXCopyDisp to the current frame buffer */
void CLwGraphics_CopyDisp(CLwGraphics *self) {
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXCopyDisp((u32) self->xfb[1], 1);
    self->clearChanged = 0;
}

/* 80016EA8 size 0xCC proven: waits for retraces and swaps the frame buffer */
void GXDrawDone(void);
void VISetNextFrameBuffer(void *xfb);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32 level);
void VIWaitForRetrace(void);
u32 VIGetRetraceCount(void);
void VIFlush(void);
typedef struct GraphicsXfb { void *xfbA; void *xfbB; void *xfbNow; } GraphicsXfb;

/* Waits until the drawing is done and the next picture may be shown, then swaps the two frame buffers. */
void CLwGraphics_WaitAndSwap(CLwGraphics *self) {
    GXDrawDone();
    VISetNextFrameBuffer(self->xfb[1]);
    /* 30 or 20 frames per second: wait until 1 or 2 more TV frames have gone by since the last swap. */
    if (self->halfRate || self->thirdRate) {
        s32 level = OSDisableInterrupts();
        u32 frames = 1;

        if (self->thirdRate) {
            frames = 2;
        }
        while (VIGetRetraceCount() < self->lastRetrace + frames) {
            VIWaitForRetrace();
        }
        OSRestoreInterrupts(level);
    }
    VIFlush();
    VIWaitForRetrace();
    self->lastRetrace = VIGetRetraceCount();
    /* Draw into the other buffer from now on. */
    if (((GraphicsXfb *)self)->xfbNow == ((GraphicsXfb *)self)->xfbA) {
        ((GraphicsXfb *)self)->xfbNow = ((GraphicsXfb *)self)->xfbB;
    } else {
        ((GraphicsXfb *)self)->xfbNow = ((GraphicsXfb *)self)->xfbA;
    }
}

/* 80016F74 size 0x68 proven: stores RGBA and marks changed */
/* Sets the colour the screen is cleared with and notes that it was changed. */
void CLwGraphics_SetClearColor(CLwGraphics *self, u8 r, u8 g, u8 b) {
    self->clearColor.r = r;
    self->clearColor.g = g;
    self->clearColor.b = b;
    GXSetCopyClear(self->clearColor, 0xFFFFFF);
    self->clearChanged = 1;
}

/* 80016FDC size 0x1C proven: returns stored RGBA */
void CLwGraphics_GetClearColor(CLwGraphics *self, u8 *arg1, u8 *arg2, u8 *arg3) {
    *arg1 = self->clearColor.r;
    *arg2 = self->clearColor.g;
    *arg3 = self->clearColor.b;
}
