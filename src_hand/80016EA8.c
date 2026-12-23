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
