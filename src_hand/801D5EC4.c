struct Pane;
typedef struct PaneColor {
    /* 0x00 */ u32 value;                      /* RGBA; returned in memory */
} PaneColor;

/* a plain pane has no vertex colours: white */
void nw4hbm_lyt_Pane_GetVtxColor(PaneColor *result, const struct Pane *self, u32 corner) {
    result->value = 0xFFFFFFFF;
}
