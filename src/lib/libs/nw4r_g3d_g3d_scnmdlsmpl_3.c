/* lib/libs/nw4r_g3d_g3d_scnmdlsmpl_3.c  0x8023D6CC-0x8023D700. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8023D6CC size 0x34 likely: vtable 802A41F0, object order */
/* three copies of the view matrices can exist, one for each frame that the graphics processor still draws */
typedef struct ScnMdlSimple {
    /* 0x000 */ u8 unk000[0xF4];
    /* 0x0F4 */ u8 *viewPosMtxArray;
    /* 0x0F8 */ u8 *viewNrmMtxArray;           /* NULL = not used */
    /* 0x0FC */ u8 *viewTexMtxArray;           /* NULL = not used */
    /* 0x100 */ u8 numView;
    /* 0x101 */ u8 currentView;
    /* 0x102 */ u16 numViewMtx;
} ScnMdlSimple;

#define ROUND_UP_32(size) (((size) + 0x1F) & ~0x1F)

/* Returns the view matrices for normals that belong to the current frame, or NULL when the model has none. */
void *nw4r_g3d_ScnMdlSimple_GetViewNrmMtxArray(ScnMdlSimple *self) {
    if (self->viewNrmMtxArray != NULL) {
        return self->viewNrmMtxArray + self->currentView * ROUND_UP_32(self->numViewMtx * sizeof(f32[3][3]));
    }
    return NULL;
}
