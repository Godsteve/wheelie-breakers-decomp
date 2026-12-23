/* game/menu/menu_card_detail_panel__8010E190.c: CCardDetailPanel_Release. Belongs to game/menu/menu_card_detail_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 8010E190 size 0x13C proven: frees models, NEW mark, thumb */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
void *Anm_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void *G3dResource_dtor(void *self, s32 mode);
void operator_delete_array(void *array);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void __destroy_new_array(void *array, void *(*dtor)(CTextPaneSet *, s32));

void *CNewMark_dtor(CNewMark *self, s32 mode);
void *CCardThumb_dtor(CCardThumb *self, s32 mode);

typedef struct PanelPicture {
    void *model;
    u8 unk4[0xC];
    void **anims;               /* 0x10 */
    s32 animCount;
    s32 unk18;
} PanelPicture;

typedef struct PanelFrame {
    void *model;
    Vec3f pos;
} PanelFrame;

typedef struct CardDetailPanel {
    s32 isReady;
    void *res;
    PanelFrame frames[2];       /* 0x08 */
    PanelPicture pictures[3];   /* 0x28 */
    CNewMark *newMark;          /* 0x7C */
    CCardThumb *thumb;          /* 0x80 */
} CardDetailPanel;

/* Frees everything the small card box created: two frames, three icons with their animations, NEW mark, card
 * picture and resource. The box object itself stays. */
void CCardDetailPanel_Release(CardDetailPanel *self) {

    self->isReady = 0;
    /* frames */
    for (s32 i = 0; i < 2; i++) {
        PanelFrame *frame = &self->frames[i];
        if (frame->model != NULL) {
            Model_dtor(frame->model, 1);
            frame->model = NULL;
        }
    }
    /* icons; each has its own list of animations */
    for (s32 i = 0; i < 3; i++) {
        PanelPicture *picture = &self->pictures[i];
        if (picture->model != NULL) {
            Model_dtor(picture->model, 1);
            picture->model = NULL;
        }
        for (s32 j = 0; j < picture->animCount; j++) {
            if ((s32)picture->anims[j] != 0) {
                Anm_dtor(picture->anims[j], 1);
                picture->anims[j] = NULL;
            }
        }
        if (picture->anims != NULL) {
            operator_delete_array(picture->anims);
            picture->anims = NULL;
        }
    }
    /* NEW mark, card picture and resource */
    if (self->newMark != NULL) {
        CNewMark_dtor(self->newMark, 1);
        self->newMark = NULL;
    }
    if (self->thumb != NULL) {
        CCardThumb_dtor(self->thumb, 1);
        self->thumb = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}
}
#pragma cplusplus reset
