/* game/menu/matchup_match_up_entry__80110CE4.c: CMatchUpEntry_Release. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80110CE4 size 0x280 proven: frees models, dialog */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
void *Anm_dtor(void *self, s32 mode);
void *Model_dtor(void *self, s32 mode);
void *G3dResource_dtor(void *self, s32 mode);
void operator_delete_array(void *array);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 mode);
void __destroy_new_array(void *array, void *(*dtor)(CTextPaneSet *, s32));

void *CButtonGuide_dtor(CButtonGuide *self, s32 mode);
void *MenuDialogOk_dtor(void *self, s32 mode);

typedef struct EntryPicture {
    void *model;
    s32 visible;
    void **anims;
    s32 animCount;
} EntryPicture;

typedef struct EntryFrame {
    void *model;
    s32 visible;
} EntryFrame;

typedef struct EntryList {
    void **names;
    s32 count;
} EntryList;

typedef struct EntryRecord {
    u8 unk0[0x14];
    EntryList lists[3];
} EntryRecord;

typedef struct CMatchUpEntry {
    u8 unk0[8];
    EntryFrame frames[4];           /* 0x08 */
    EntryPicture pictures[17];      /* 0x28: four per player and one more */
    EntryPicture message;           /* 0x138 */
    EntryFrame back;                /* 0x148 */
    CTextPaneSet *textPanes;        /* 0x150 */
    u8 unk154[0x114];
    void *res;                      /* 0x268 */
    CButtonGuide *guides[4];        /* 0x26C */
    CButtonGuide *guides2[4];       /* 0x27C */
    Vec3f scale;
    EntryRecord records[4];         /* 0x298 */
    void *dialog;                   /* 0x348 */
} CMatchUpEntry;

/* Frees everything the match-up entry screen created: frames, pictures, the message picture, data lists, text
 * panes, dialog, button help and resource. The screen object itself stays. */
void CMatchUpEntry_Release(CMatchUpEntry *self) {

    /* one frame per player, and the background */
    for (s32 i = 0; i < 4; i++) {
        EntryFrame *frame = &self->frames[i];
        if (frame->model != NULL) {
            Model_dtor(frame->model, 1);
            frame->model = NULL;
        }
    }
    if ((s32)self->back.model != 0) {
        Model_dtor(self->back.model, 1);
        self->back.model = NULL;
    }
    /* pictures; each has its own list of animations */
    for (s32 i = 0; i < 17; i++) {
        EntryPicture *picture = &self->pictures[i];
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
    /* controller number that is shown with a message */
    if ((s32)self->message.model != 0) {
        Model_dtor(self->message.model, 1);
        self->message.model = NULL;
    }
    for (s32 j = 0; j < self->message.animCount; j++) {
        if ((s32)self->message.anims[j] != 0) {
            Anm_dtor(self->message.anims[j], 1);
            self->message.anims[j] = NULL;
        }
    }
    if ((s32)self->message.anims != 0) {
        operator_delete_array(self->message.anims);
        self->message.anims = NULL;
    }
    for (s32 i = 0; i < 4; i++) {
        /* three lists of data names per player */
        EntryRecord *record = &self->records[i];
        for (s32 j = 0; j < 3; j++) {
            EntryList *list = &record->lists[j];
            if (list->names != NULL) {
                operator_delete_array(list->names);
                list->names = NULL;
            }
        }
    }
    /* text panes and message window */
    if (self->textPanes != NULL) {
        __destroy_new_array(self->textPanes, CTextPaneSet_dtor);
        self->textPanes = NULL;
    }
    if (self->dialog != NULL) {
        MenuDialogOk_dtor(self->dialog, 1);
        self->dialog = NULL;
    }
    for (s32 i = 0; i < 4; i++) {
        /* button help of each player */
        if ((s32)self->guides2[i] != 0) {
            CButtonGuide_dtor(self->guides2[i], 1);
            self->guides2[i] = NULL;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if ((s32)self->guides[i] != 0) {
            CButtonGuide_dtor(self->guides[i], 1);
            self->guides[i] = NULL;
        }
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}
}
#pragma cplusplus reset
