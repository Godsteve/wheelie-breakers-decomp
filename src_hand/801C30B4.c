#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

typedef union WGPipe {
    u8 u8;
    f32 f32;
} WGPipe;
#define WGPIPE (*(volatile WGPipe *) 0xCC008000)

void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXBegin(s32 type, s32 format, u16 count);

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    WGPIPE.f32 = x;
    WGPIPE.f32 = y;
    WGPIPE.f32 = z;
}
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    WGPIPE.u8 = r;
    WGPIPE.u8 = g;
    WGPIPE.u8 = b;
    WGPIPE.u8 = a;
}
static inline void GXTexCoord2f32(f32 s, f32 t) {
    WGPIPE.f32 = s;
    WGPIPE.f32 = t;
}

/* Sends a quad of four vertices to the graphics chip as a triangle strip. With light every vertex has a normal
 * too. Always returns BPC_OK. */
s32 BpcDevice_DrawQuad(BpcViewSlot *view, BpcQuadVertex *vertices, s32 light) {
    s32 i;

    GXClearVtxDesc();
    if (light) {
        /* values sent directly: 9 position, 10 normal, 11 colour, 13 texture coordinate */
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(10, 1);
        GXSetVtxDesc(11, 1);
        GXSetVtxDesc(13, 1);
        /* 0x98 = triangle strip */
        GXBegin(0x98, view->vertexFormat, 4);
        for (i = 0; i < 4; i++) {
            GXPosition3f32(vertices[i].position.x, vertices[i].position.y, vertices[i].position.z);
            /* the normal also is three floats */
            GXPosition3f32(vertices[i].normal.x, vertices[i].normal.y, vertices[i].normal.z);
            GXColor4u8(vertices[i].colour.r, vertices[i].colour.g, vertices[i].colour.b, vertices[i].colour.a);
            GXTexCoord2f32(vertices[i].uv.x, vertices[i].uv.y);
        }
    /* the same without the normal */
    } else {
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(11, 1);
        GXSetVtxDesc(13, 1);
        GXBegin(0x98, view->vertexFormat, 4);
        for (i = 0; i < 4; i++) {
            GXPosition3f32(vertices[i].position.x, vertices[i].position.y, vertices[i].position.z);
            GXColor4u8(vertices[i].colour.r, vertices[i].colour.g, vertices[i].colour.b, vertices[i].colour.a);
            GXTexCoord2f32(vertices[i].uv.x, vertices[i].uv.y);
        }
    }
    return BPC_OK;
}
