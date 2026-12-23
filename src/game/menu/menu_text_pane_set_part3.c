/* game/menu/menu_text_pane_set_part3.c  0x800D40FC-0x800D4298. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
f32 FontMgr_AddText(void *self, f32 x, f32 y, f32 z, f32 width, s32 wrap, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, f32 left, f32 y, f32 z, f32 right, f32 width, s32 wrap, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintRightZ(void *self, f32 x, f32 y, f32 z, f32 width, s32 wrap, u32 color, s32 fontKind, const char *text);
extern void *gFontMgr;

/* 800D40FC size 0x24 proven: bounds check, array + i*0x64 */
s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1) {
    if (arg1 >= (u32) self->count) {
        return 0;
    }
    return (s32) &self->panes[arg1];
}

/* 800D4120 size 0xA8 tested: compares name string at pane+20 | live: =0: texts drawn by pane name (recipe names) are gone */
/* Looks for a text pane by name and returns it, or NULL. Only the length of the pane's own name is compared, so
 * a longer search name with the same beginning also fits. */
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name) {
    s32 same;
    CTextPane *pane;
    u32 i;
    s32 j;

    if (name == NULL) {
        return NULL;
    }
    for (i = 0; i < self->count; i++) {

        pane = &self->panes[i];
        same = 0;
        /* count the letters that are the same */
        for (j = 0; j < pane->nameLength; j++) {
            if (pane->name[j] == name[j]) {
                same++;
            }
        }
        if (pane->nameLength == same) {
            return pane;
        }
    }
    return NULL;
}

/* 800D41C8 size 0xD0 proven: switch on align +18 to three font draw functions */
/* Prints a text at the position of a text pane, with the font size and alignment that the pane got from the
 * layout. Returns the value of the font function, 0 if nothing was printed. */
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color) {
    f32 result = 0.0f;
    f32 x;
    f32 depth;
    f32 width;
    void *fontMgr;
    s32 fontSize;

    if (text != NULL && self != NULL) {
        fontMgr = gFontMgr;
        fontSize = self->fontSize;
        /* the y value of the layout is the drawing depth */
        depth = (self->pos.y - 20.0f) / 50.0f;
        /* 0 left, 1 right, 2 centred */
        switch (self->align) {
        case 0:
            result = FontMgr_AddText(fontMgr, self->pos.x, self->pos.z, depth, self->scale.x, wrap, color, fontSize, text);
            break;
        case 1:
            result = FontMgr_PrintRightZ(fontMgr, self->pos.x, self->pos.z, depth, self->scale.x, wrap, color, fontSize, text);
            break;
        case 2:
            width = self->scale.x;
            /* centred: the pane position is the middle of the text */
            x = self->pos.x - width / 2.0f;
            result = FontMgr_PrintAlignedZ(fontMgr, x, self->pos.z, depth, x + width, width, wrap, color, fontSize, text);
            break;
        }
    }
    return result;
}
