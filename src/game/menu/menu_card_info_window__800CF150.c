/* game/menu/menu_card_info_window__800CF150.c: CCardInfoWindow_dtor. Belongs to game/menu/menu_card_info_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800CF150 size 0x208 tested: deletes models, 126 thumbs, panes | live: off: object not taken apart */
#include "wb/menu.h"

void *CTextPaneSet_dtor(void *self, s32 flag);
void __destroy_new_array(void *array, void *dtor);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);
void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(void *self, s32 flag);
void *CNewMark_dtor(void *self, s32 flag);
void *CCardThumb_dtor(CCardThumb *self, s32 flag);
void CTextPaneSet_Clear(CTextPaneSet *self);

typedef struct WindowModel {
    void *model;
    u8 unk4[0x10];
} WindowModel; /* size 0x14 */
typedef struct WindowPart {
    void *model;                /* 0x00 */
    u8 unk4[0x10];
    void **anims;               /* 0x14 */
    s32 animCount;              /* 0x18 */
} WindowPart; /* size 0x1C */
typedef struct InfoWindow {
    WindowModel models[3];      /* 0x000 */
    CCardThumb *thumbs[126];    /* 0x03C one picture per card */
    u8 unk234[0x14];
    CTextPaneSet *panes;        /* 0x248 */
    WindowPart parts[3];        /* 0x24C */
    CTextPaneSet *textPane;     /* 0x2A0 */
    u8 unk2A4[0x1C];
    void *buttonGuide;          /* 0x2C0 */
    CTextPaneSet *guidePane;    /* 0x2C4 */
    void *newMark;              /* 0x2C8 */
    u8 unk2CC[4];
    void *res;                  /* 0x2D0 */
} InfoWindow;

/* Destructor of the Card Details page: frees the models, all 126 card pictures, text panes, button guide,
 * window parts, NEW mark and the layout archive. flag > 0 also frees the object itself. */
InfoWindow *CCardInfoWindow_dtor(InfoWindow *self, s32 flag) {
    s32 k;
    s32 i;
    s32 j;

    if (self != NULL) {
        for (k = 0; k < 3; k++) {
            if (self->models[k].model != NULL) {
                Model_dtor(self->models[k].model, 1);
                self->models[k].model = NULL;
            }
        }
        /* one card picture for each card in the game */
        for (k = 0; k < 126; k++) {
            if (self->thumbs[k] != NULL) {
                CCardThumb_dtor(self->thumbs[k], 1);
                self->thumbs[k] = NULL;
            }
        }
        for (k = 0; k < 4; k++) {
            CTextPaneSet_Clear(&self->panes[k]);
        }
        if (self->buttonGuide != NULL) {
            CButtonGuide_dtor(self->buttonGuide, 1);
            self->buttonGuide = NULL;
        }
        /* the three icon parts, each with its own list of animations */
        for (i = 0; i < 3; i++) {
            WindowPart *part = &self->parts[i];

            if (part->model != NULL) {
                Model_dtor(part->model, 1);
                part->model = NULL;
            }
            for (j = 0; j < part->animCount; j++) {
                if (part->anims[j] != NULL) {
                    Anm_dtor(part->anims[j], 1);
                    part->anims[j] = NULL;
                }
            }
            /* then the list itself */
            if (part->anims != NULL) {
                operator_delete_array(part->anims);
                part->anims = NULL;
            }
        }
        /* NEW mark and the text panes */
        if (self->newMark != NULL) {
            CNewMark_dtor(self->newMark, 1);
            self->newMark = NULL;
        }
        if (self->textPane != NULL) {
            CTextPaneSet_dtor(self->textPane, 1);
            self->textPane = NULL;
        }
        if (self->guidePane != NULL) {
            CTextPaneSet_dtor(self->guidePane, 1);
            self->guidePane = NULL;
        }
        if (self->panes != NULL) {
            __destroy_new_array(self->panes, (void *)CTextPaneSet_dtor);
            self->panes = NULL;
        }
        /* the layout archive goes last, the models above were made from it */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
