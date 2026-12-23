/* game/menu/tune_dwhell_tune_cng_main__800DDB60.c: CDwhellTuneCngView_Release. Belongs to game/menu/tune_dwhell_tune_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DDB60 size 0x144 proven: frees models, anims, bike preview */
#include "wb/menu.h"

typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct CngViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims;
    /* 0xC */ s32 animCount;
} CngViewPart; /* size 0x10 */

typedef struct DwhellTuneCngView {
    /* 0x00 */ void *menuData;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *frameModel;
    /* 0x0C */ Vec3f *framePos;
    /* 0x10 */ CngViewPart parts[4]; /* arrows, then one gauge per parameter */
    /* 0x50 */ CTextPaneSet *panes;
    /* 0x54 */ const char *paramNames[3];
    /* 0x60 */ u8 unk60[8];
    /* 0x68 */ const char *bikeNames[18];
    /* 0xB0 */ const char *bikeName;
    /* 0xB4 */ u8 unkB4[0xC];
    /* 0xC0 */ Vec3f scale;
    /* 0xCC */ void *preview;
    /* 0xD0 */ void *res;
    /* 0xD4 */ CButtonGuide *buttonGuide;
} DwhellTuneCngView; /* size 0xD8 */

typedef struct BikeParam {
    /* 0x0 */ s16 speed;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 cardCount;
    /* 0xA */ s16 unkA;
} BikeParam;
void G3dResource_dtor(void *self, s32 flag);
void *CRidePreview_dtor(void *self, s32 flag);
void *CButtonGuide_dtor(CButtonGuide *self, s32 flag);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void operator_delete_array(void *ptr);
void __destroy_new_array(void *array, void *dtor);

/* Frees all parts of the "change Duel Runner" view: frame, arrows and value bars with their animations, text
 * panes, 3D preview, archive and button guide. */
void CDwhellTuneCngView_Release(DwhellTuneCngView *self) {
    CngViewPart *part;
    s32 i;
    s32 j;

    /* the loop is written for several frames, but there is only one */
    for (i = 0; i < 1; i++) {
        void **model = &(&self->frameModel)[i];

        if (*model != NULL) {
            Model_dtor(*model, 1);
            *model = NULL;
        }
    }
    /* arrows and three value bars */
    for (i = 0; i < 4; i++) {
        part = &self->parts[i];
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
        /* then the list of the animations */
        if (part->anims != NULL) {
            operator_delete_array(part->anims);
            part->anims = NULL;
        }
    }
    if (self->panes != NULL) {
        __destroy_new_array(self->panes, CTextPaneSet_dtor);
        self->panes = NULL;
    }
    if (self->preview != NULL) {
        CRidePreview_dtor(self->preview, 1);
        self->preview = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
}
