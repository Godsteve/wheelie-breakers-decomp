/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_2.c  0x801D5EC4-0x801D5ED4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

extern struct Pane;
extern struct PaneColor;
void nw4hbm_lyt_Pane_SetVtxColor(struct Pane *self, u32 corner, const struct PaneColor *color);

/* 801D5EC4 size 0xC likely: position in the library object order, behaviour and call structure */
struct Pane;
typedef struct PaneColor {
    /* 0x00 */ u32 value;                      /* RGBA; returned in memory */
} PaneColor;

/* a plain pane has no vertex colours: white */
void nw4hbm_lyt_Pane_GetVtxColor(PaneColor *result, const struct Pane *self, u32 corner) {
    result->value = 0xFFFFFFFF;
}

/* 801D5ED0 size 0x4 likely: position in the library object order, behaviour and call structure */
/* a plain pane has no vertex colours */
void nw4hbm_lyt_Pane_SetVtxColor(struct Pane *self, u32 corner, const struct PaneColor *color) {
}
