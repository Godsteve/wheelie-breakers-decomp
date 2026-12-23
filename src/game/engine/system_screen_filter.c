/* game/engine/system_screen_filter.c  0x80022140-0x800222E8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 80022140 size 0x1A8 proven: creates copy textures */
typedef struct OutlineTexture { u16 width; u16 height; void *data; s32 enabled; ColorRGBA color; } OutlineTexture;
typedef struct CaptureTexture { u16 width; u16 height; void *data; void *texObj; s32 format; } CaptureTexture;
typedef struct ScreenFilterT { OutlineTexture *outline; CaptureTexture *capture; u32 captureSize; } ScreenFilterT;
extern CLwGraphics *g_graphics;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 maxLod);
void *memset(void *dst, s32 value, u32 size);
void GXInitTexObj(void *obj, void *data, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap);
void GXInitTexObjLOD(void *obj, s32 minFilter, s32 magFilter, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 edgeLod, s32 anisotropy);

/* Creates the two screen-sized textures of the screen filter: one for the black outline and one that holds a
 * picture of the screen. */
void ScreenFilter_Init(ScreenFilterT *self) {
    u32 size;

    /* Outline texture: format 0x27 keeps only the alpha value of each dot. The outline starts enabled and black. */
    self->outline = operator_new(0x10, 0);
    self->outline->width = g_graphics->width;
    self->outline->height = g_graphics->height;
    self->outline->data = operator_new_array(GXGetTexBufferSize(self->outline->width, self->outline->height, 0x27, 0, 0), 0);
    self->outline->enabled = 1;
    self->outline->color.r = 0;
    self->outline->color.g = 0;
    self->outline->color.b = 0;
    self->outline->color.a = 0xFF;
    self->capture = NULL;
    /* Texture for the captured screen, format 4 = RGB565. */
    self->capture = operator_new(0x10, 1);
    self->capture->width = g_graphics->width;
    self->capture->height = g_graphics->height;
    self->capture->format = 4;
    size = GXGetTexBufferSize(self->capture->width, self->capture->height, self->capture->format, 0, 0);
    self->captureSize = size;
    self->capture->data = operator_new_array(size, 0);
    /* Starts out black. */
    memset(self->capture->data, 0, size);
    self->capture->texObj = operator_new(0x20, 0);
    GXInitTexObj(self->capture->texObj, self->capture->data, self->capture->width, self->capture->height, self->capture->format, 0, 0, 0);
    GXInitTexObjLOD(self->capture->texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}
