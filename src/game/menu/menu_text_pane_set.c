/* game/menu/menu_text_pane_set.c  0x800D3984-0x800D3AF8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CTextPaneSet_Clear(CTextPaneSet *self);
void CTextPaneSet_Init(CTextPaneSet *self);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
CTextPaneSet *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void __dl__FPv(void *ptr);
void *memset(void *dst, s32 value, u32 size);
void operator_delete_array(void *ptr);

/* 800D3984 size 0x44 proven: clears pos, array +c, count +10 */
/* Constructor of a set of text panes: position 0 and no panes. */
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self) {
    memset(&self->pos, 0, sizeof(Vec3f));
    self->panes = NULL;
    self->count = 0;
    return self;
}

/* 800D39C8 size 0x8C proven: deletes array and clears */
/* Destructor of a set of text panes. flag > 0 also frees the object itself. */
CTextPaneSet *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag) {
    if (self != NULL) {
        if (self->panes != NULL) {
            if (self->panes != NULL) {
                /* the memory block starts 0x10 bytes before the first pane (header of the array) */
                operator_delete_array((u8 *)self->panes - 0x10);
            }
            self->panes = NULL;
        }
        memset(&self->pos, 0, sizeof(Vec3f));
        self->panes = NULL;
        self->count = 0;
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800D3A54 size 0x40 proven: clears members without freeing */
/* Sets the text pane set to empty without freeing anything. */
void CTextPaneSet_Init(CTextPaneSet *self) {
    memset(&self->pos, 0, sizeof(Vec3f));
    self->panes = NULL;
    self->count = 0;
}

/* 800D3A94 size 0x64 proven: frees array then clears */
/* Frees the text panes and sets the set to empty, so it can be filled again. */
void CTextPaneSet_Clear(CTextPaneSet *self) {
    if (self->panes != NULL) {
        if (self->panes != NULL) {
            /* the memory block starts 0x10 bytes before the first pane (header of the array) */
            operator_delete_array((u8 *)self->panes - 0x10);
        }
        self->panes = NULL;
    }
    memset(&self->pos, 0, sizeof(Vec3f));
    self->panes = NULL;
    self->count = 0;
}
