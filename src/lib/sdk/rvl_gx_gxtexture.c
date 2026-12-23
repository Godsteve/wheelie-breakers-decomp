/* lib/sdk/rvl_gx_gxtexture.c  0x8014B778-0x8014B7A0. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8014B778 size 0x28 proven: mode0 bits 4-7 */
extern u8 GX2HWFiltConv[6];

/* first word of a texture object, laid out as the texture unit reads it */
typedef struct TexMode0 {
    u32 other     : 24;
    u32 minFilter : 3;
    u32 magLinear : 1;
    u32 wrap      : 4;
} TexMode0;

/* Chooses how the texture is smoothed when it is drawn smaller (minFilter) and larger
   (magFilter) than it is. The library numbers the small filters differently from the hardware,
   GX2HWFiltConv translates them; for the large one a single bit says "linear" (1). */
void GXInitTexObjFilter(GXTexObj *obj, s32 minFilter, s32 magFilter) {
    TexMode0 *mode = (TexMode0 *)&obj->mode0;

    mode->magLinear = magFilter == 1;
    mode->minFilter = GX2HWFiltConv[minFilter];
}
