/* game/engine/lwgraphics__80016988.c: CLwGraphics_Init. Belongs to game/engine/lwgraphics.c, kept apart because its declarations differ from its neighbours'. */
/* 80016988 size 0x464 proven: VI/GX setup, frame buffers, panic string LwGraphics.cpp */
#include "wb/engine.h"

typedef struct GXColor { u8 r; u8 g; u8 b; u8 a; } GXColor;
typedef struct Graphics {
    /* 0x00 */ u16 *frameBuffer[2];
    /* 0x08 */ u32 *drawBuffer;
    /* 0x0C */ void *fifo;
    /* 0x10 */ s32 tvFormat;
    /* 0x14 */ u32 frameBufferSize;
    /* 0x18 */ u8 wide;
    /* 0x1A */ u16 fbWidth;
    /* 0x1C */ u16 xfbHeight;
    /* 0x1E */ u16 viWidth;
    /* 0x20 */ u16 viHeight;
    /* 0x22 */ GXColor clearColor;
    /* 0x26 */ u8 unk26;
    /* 0x28 */ u32 retraceCount;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
} Graphics;
typedef struct RenderMode {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
    /* 0x0A */ u16 viXOrigin;
    /* 0x0C */ u16 viYOrigin;
    /* 0x0E */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ s32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
} RenderMode;
extern RenderMode GXNtsc480IntDf, GXPal528IntDf, GXEurgb60Hz480IntDf, GXMpal480IntDf, g_rmodeNtsc480p, lbl_802938D8, lbl_80293824;
extern char lbl_802434C0[];
void VIInit(void);
s32 VIGetTvFormat(void);
void OSPanic(const char *file, int line, const char *msg, ...);
u32 VIGetDTVStatus(void);
u8 SCGetProgressiveMode(void);
u8 SCGetAspectRatio(void);
void *operator_new_array(u32 size, s32 useMEM2);
void *GXInit(void *base, u32 size);
void GXSetViewport(f32 x, f32 y, f32 w, f32 h, f32 pixel, f32 f);
void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
f32 GXGetYScaleFactor(u16 efb, u16 xfb);
u32 GXSetDispCopyYScale(f32 scale);
void GXSetDispCopySrc(u16 x, u16 y, u16 w, u16 h);
void GXSetDispCopyDst(u16 w, u16 h);
void GXSetCopyFilter(u8 aa, const u8 pattern[12][2], u8 vf, const u8 *filter);
void GXSetDispCopyGamma(s32 gamma);
void GXSetPixelFmt(s32 fmt, s32 zfmt);
u32 VIGetScanMode(void);
void VIConfigure(const RenderMode *mode);
void VISetBlack(s32 black);
void VISetNextFrameBuffer(void *fb);
void VIFlush(void);
void VIWaitForRetrace(void);
void GXSetCopyClear(GXColor color, u32 z);
void GXSetAlphaUpdate(u8 on);
void GXSetColorUpdate(u8 on);
void G3dInit__Q24nw4r3g3dFb(u8 on);
void Enable__Q34nw4r2ut2LCFv(void);
void GXSetCullMode(s32 mode);
u32 VIGetRetraceCount(void);
void GXSetMisc(s32 token, u32 val);
void SetTMemLayout__Q34nw4r3g3d4tmemFQ44nw4r3g3d4tmem10TMemLayout(s32 layout);
void GXCopyDisp(void *dst, u8 clear);
void GXDrawDone(void);

/* Starts the video output and the graphics chip: picks the TV mode, makes the FIFO and two frame buffers, sets
 * the first drawing state and starts the g3d library. */
void CLwGraphics_Init(Graphics *self) {
    RenderMode *mode;
    s32 progressive;
    u16 width;
    u16 height;
    s32 wait;
    s32 i;
    u16 *pixels;
    u32 pixel;
    s32 frame;

    VIInit();
    self->tvFormat = VIGetTvFormat();
    /* Interlaced mode for the TV format: 0 NTSC, 1 PAL 50 Hz, 5 PAL 60 Hz, 2 MPAL. */
    switch (self->tvFormat) {
    case 0:
        mode = &GXNtsc480IntDf;
        break;
    case 1:
        mode = &GXPal528IntDf;
        break;
    case 5:
        mode = &GXEurgb60Hz480IntDf;
        break;
    case 2:
        mode = &GXMpal480IntDf;
        break;
    default:
        OSPanic(lbl_802434C0, 0x61, lbl_802434C0 + 0xF);
        break;
    }
    mode->aa = 0;
    progressive = 0;
    /* Component cable and progressive scan chosen in the Wii settings: use the 480p mode. PAL 50 Hz has none and stays interlaced. */
    if (VIGetDTVStatus() == 1 && SCGetProgressiveMode() == 1) {
        progressive = 1;
        switch (self->tvFormat) {
        case 0:
            mode = &g_rmodeNtsc480p;
            break;
        case 1:
            mode = &GXPal528IntDf;
            progressive = 0;
            break;
        case 5:
            mode = &lbl_802938D8;
            break;
        case 2:
            mode = &lbl_80293824;
            break;
        }
    }
    self->wide = 0;
    /* 1 = the console is set to 16:9. */
    if (SCGetAspectRatio() == 1) {
        self->wide = 1;
    }
    /* Picture width 700, centred in the 720 dots of a TV line. */
    mode->viWidth = 700;
    mode->viXOrigin = (720 - mode->viWidth) / 2;
    /* Buffer for the graphics commands. */
    self->fifo = operator_new_array(0x60000, 0);
    GXInit(self->fifo, 0x60000);
    width = mode->fbWidth;
    if (width > 640) {
        width = 640;
    }
    height = mode->xfbHeight;
    if (height > 528) {
        height = mode->efbHeight;
    }
    GXSetViewport(0.0f, 0.0f, width, mode->efbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, width, mode->efbHeight);
    GXSetDispCopyYScale(GXGetYScaleFactor(mode->efbHeight, height));
    GXSetDispCopySrc(0, 0, width, mode->efbHeight);
    GXSetDispCopyDst(mode->fbWidth, mode->xfbHeight);
    GXSetCopyFilter(mode->aa, mode->sample_pattern, 1, mode->vfilter);
    GXSetDispCopyGamma(0);
    if (mode->aa) {
        GXSetPixelFmt(2, 0);
    } else {
        GXSetPixelFmt(1, 0);
    }
    /* Two frame buffers with 2 bytes per dot; the width is rounded up to 16. */
    self->frameBufferSize = (u16)((mode->fbWidth + 15) & ~15) * mode->xfbHeight * 2;
    self->frameBuffer[0] = operator_new_array(self->frameBufferSize, 0);
    self->frameBuffer[1] = operator_new_array(self->frameBufferSize, 0);
    self->drawBuffer = self->frameBuffer[0];
    for (i = 0; i < 2; i++) {
        pixels = self->frameBuffer[i];
        for (pixel = 0; pixel < self->frameBufferSize / 2; pixel++) {
            *pixels++ = 0x1080; /* black in YUV */
        }
    }
    wait = 0;
    /* When the TV has to change to progressive, wait 100 frames below so that it can settle. */
    if (progressive && VIGetScanMode() != 2) {
        wait = 100;
    }
    VIConfigure(mode);
    VISetBlack(1);
    /* Show each buffer once while the screen is black. */
    VISetNextFrameBuffer(self->frameBuffer[0]);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    VISetNextFrameBuffer(self->frameBuffer[1]);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    /* Each frame starts out black. */
    self->clearColor.r = 0;
    self->clearColor.g = 0;
    self->clearColor.b = 0;
    self->clearColor.a = 255;
    GXSetCopyClear(self->clearColor, 0xFFFFFF);
    GXSetAlphaUpdate(1);
    GXSetColorUpdate(1);
    self->fbWidth = mode->fbWidth;
    self->xfbHeight = mode->xfbHeight;
    self->viWidth = mode->viWidth;
    self->viHeight = mode->viHeight;
    G3dInit__Q24nw4r3g3dFb(1);
    Enable__Q34nw4r2ut2LCFv();
    GXSetCullMode(1);
    if (wait) {
        for (frame = 0; frame < wait; frame++) {
            VIWaitForRetrace();
        }
    }
    self->retraceCount = VIGetRetraceCount();
    self->unk2C = 0;
    self->unk2D = 0;
    self->unk26 = 0;
    GXSetMisc(1, 8);
    SetTMemLayout__Q34nw4r3g3d4tmemFQ44nw4r3g3d4tmem10TMemLayout(1);
    /* Copy and clear twice, so no old picture is left in the drawing buffer when the screen is switched on. */
    GXCopyDisp(self->drawBuffer, 1);
    GXDrawDone();
    VIFlush();
    VIWaitForRetrace();
    GXCopyDisp(self->drawBuffer, 1);
    GXDrawDone();
    VIFlush();
    VIWaitForRetrace();
    VISetBlack(0);
}
