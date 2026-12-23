/* game/race2/race_hud_race_card_hud.c  0x8007E368-0x8007EB48. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 8007E368 size 0x338 proven: clears 0x834 object */
/* RaceCardHud with the animation tables at 0x3F0 to 0x45B and the one-element notice arrays */
typedef struct CardHud {
    void *file0[6]; /* 0x0 */
    void *file18[3]; /* 0x18 */
    void *file24[1]; /* 0x24 */
    void *file28[3]; /* 0x28 */
    void *file34[3]; /* 0x34 */
    void *file40[3]; /* 0x40 */
    void *file4C[6]; /* 0x4C */
    void *file64[3]; /* 0x64 */
    void *file70; /* 0x70 */
    void *res74; /* 0x74 */
    void *res78; /* 0x78 */
    void *handModel[6]; /* 0x7C */
    void *setModel[3]; /* 0x94 */
    void *noticeModel[1]; /* 0xA0 */
    void *modelA4[3]; /* 0xA4 */
    void *modelB0[3]; /* 0xB0 */
    void *modelBC[3]; /* 0xBC */
    void *modelC8[6]; /* 0xC8 */
    void *modelE0[3]; /* 0xE0 */
    void *handOverlayModel[6]; /* 0xEC */
    void *model104[3]; /* 0x104 */
    void *model110; /* 0x110 */
    void *model114; /* 0x114 */
    Anm *handAnm[6][25]; /* 0x118 */
    Anm *setAnm[3][7]; /* 0x370 */
    Anm *noticeAnm[5]; /* 0x3C4 */
    Anm *anm3D8[3][2]; /* 0x3D8 */
    Anm *anm3F0[3][2]; /* 0x3F0 for modelB0 */
    Anm *anm408[3]; /* 0x408 for modelBC */
    Anm *anm414[6][2]; /* 0x414 for modelC8 */
    Anm *anm444[3][2]; /* 0x444 for modelE0 */
    AnmBlend *handBlend[6]; /* 0x45C */
    s32 layoutKind; /* 0x474 0 1P, 1 2P, 2 3-4P */
    s32 visible; /* 0x478 */
    s32 handState[6]; /* 0x47C */
    s32 setState[3]; /* 0x494 */
    s32 noticeState[1]; /* 0x4A0 0 none, 1 in, 2 out */
    s32 handAnmIndex[6]; /* 0x4A4 */
    u8 unk4BC[0x30];
    s32 handTimer[6]; /* 0x4EC */
    s32 handOverlayOn[6]; /* 0x504 */
    s32 unk51C[3]; /* 0x51C */
    Vec3f handPos[6]; /* 0x528 */
    Vec3f handBasePos[6]; /* 0x570 */
    Vec3f setPos[3]; /* 0x5B8 */
    Vec3f noticePos[1]; /* 0x5DC */
    Vec3f scale; /* 0x5E8 */
    Vec3f unk5F4; /* 0x5F4 */
    s32 textState; /* 0x600 */
    s32 textCard; /* 0x604 */
    s32 unk608; /* 0x608 */
    s32 unk60C; /* 0x60C */
    f32 textWait; /* 0x610 */
    f32 unk614; /* 0x614 */
    f32 textScroll; /* 0x618 */
    s32 unk61C; /* 0x61C */
    void *nameText; /* 0x620 */
    void *noticeName; /* 0x624 */
    u8 textBuf[0x200]; /* 0x628 description text built here */
    void *layout828; /* 0x828 */
    void *layout82C; /* 0x82C */
    void *layout830; /* 0x830 */
} CardHud; /* size 0x834 */

/* Constructor of the card part of the race display. Sets every pointer to empty; the models are made later. */
CardHud *RaceCardHud_ctor(CardHud *self) {
    s32 i;

    /* Models and files of the 6 hand cards. */
    for (i = 0; i < 6; i++) {
        self->handModel[i] = NULL;
        self->modelC8[i] = NULL;
        self->handOverlayModel[i] = NULL;
        self->file0[i] = NULL;
        self->file4C[i] = NULL;
        self->handBlend[i] = NULL;
    }
    /* Models and files of the 3 set cards. */
    for (i = 0; i < 3; i++) {
        self->setModel[i] = NULL;
        self->modelA4[i] = NULL;
        self->modelB0[i] = NULL;
        self->modelBC[i] = NULL;
        self->modelE0[i] = NULL;
        self->model104[i] = NULL;
        self->file18[i] = NULL;
        self->file28[i] = NULL;
        self->file34[i] = NULL;
        self->file40[i] = NULL;
        self->file64[i] = NULL;
    }
    /* The one card shown as a notice. */
    for (i = 0; i < 1; i++) {
        self->noticeModel[i] = NULL;
        self->file24[i] = NULL;
    }
    self->model110 = NULL;
    self->model114 = NULL;
    self->file70 = NULL;
    /* 150 = 6 hand cards with 25 animations each. */
    for (i = 0; i < 150; i++) {
        self->handAnm[0][i] = NULL;
    }
    /* 21 = 3 set cards with 7 animations each. */
    for (i = 0; i < 21; i++) {
        self->setAnm[0][i] = NULL;
    }
    for (i = 0; i < 5; i++) {
        self->noticeAnm[i] = NULL;
    }
    for (i = 0; i < 6; i++) {
        self->anm3D8[0][i] = NULL;
    }
    for (i = 0; i < 6; i++) {
        self->anm3F0[0][i] = NULL;
    }
    for (i = 0; i < 3; i++) {
        self->anm408[i] = NULL;
    }
    for (i = 0; i < 12; i++) {
        self->anm414[0][i] = NULL;
    }
    for (i = 0; i < 6; i++) {
        self->anm444[0][i] = NULL;
    }
    /* Shared resources and text panes. */
    self->res74 = NULL;
    self->res78 = NULL;
    self->nameText = NULL;
    self->noticeName = NULL;
    self->layout828 = NULL;
    self->layout82C = NULL;
    self->layout830 = NULL;
    return self;
}

/* 8007E6A0 size 0x4A8 proven: frees all models/anims/layouts of the object */
/* animation part of RaceCardHud: 0x3F0 to 0x45B are plain animation arrays */
typedef struct RaceCardHudAnms {
    u8 unk0[0x3F0];
    Anm *anm3F0[6]; /* 0x3F0 */
    Anm *anm408[3]; /* 0x408 */
    Anm *anm414[12]; /* 0x414 */
    Anm *anm444[6]; /* 0x444 */
} RaceCardHudAnms;
void Model_dtor(void *model, s16 inCharge);
void Anm_dtor(Anm *anm, s16 inCharge);
void G3dResource_dtor(void *res, s16 inCharge);
void operator_delete_array(void *p);
void __dl__FPv(void *p);
void AnmBlend_dtor(AnmBlend *blend, s16 inCharge);
void *CTextPaneSet_dtor(void *panes, s32 inCharge);

#define SAFE_DELETE(dtor, p) if ((p) != NULL) { dtor((p), 1); (p) = NULL; }
#define SAFE_DELETE_ARRAY(p) if ((p) != NULL) { operator_delete_array(p); (p) = NULL; }

/* Destructor of the card part of the race display. Deletes all models, files, animations and texts; with
 * inCharge above 0 the object itself too. */
void *RaceCardHud_dtor(RaceCardHud *self, s16 inCharge) {
    s32 i;

    if (self != NULL) {
        /* Models and files of the 6 hand cards. */
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Model_dtor, self->handModel[i]);
            SAFE_DELETE(Model_dtor, self->modelC8[i]);
            SAFE_DELETE(Model_dtor, self->handOverlayModel[i]);
            SAFE_DELETE_ARRAY(self->file0[i]);
            SAFE_DELETE_ARRAY(self->file4C[i]);
            SAFE_DELETE(AnmBlend_dtor, self->handBlend[i]);
        }
        /* Models and files of the 3 set cards. */
        for (i = 0; i < 3; i++) {
            SAFE_DELETE(Model_dtor, self->setModel[i]);
            SAFE_DELETE(Model_dtor, self->modelA4[i]);
            SAFE_DELETE(Model_dtor, self->modelB0[i]);
            SAFE_DELETE(Model_dtor, self->modelBC[i]);
            SAFE_DELETE(Model_dtor, self->modelE0[i]);
            SAFE_DELETE(Model_dtor, self->model104[i]);
            SAFE_DELETE_ARRAY(self->file18[i]);
            SAFE_DELETE_ARRAY(self->file28[i]);
            SAFE_DELETE_ARRAY(self->file34[i]);
            SAFE_DELETE_ARRAY(self->file40[i]);
            SAFE_DELETE_ARRAY(self->file64[i]);
        }
        /* The one card shown as a notice. */
        for (i = 0; i < 1; i++) {
            SAFE_DELETE(Model_dtor, (&self->noticeModel)[i]);
            SAFE_DELETE_ARRAY((&self->file24)[i]);
        }
        SAFE_DELETE(Model_dtor, self->model110);
        SAFE_DELETE(Model_dtor, self->model114);
        SAFE_DELETE_ARRAY(self->file70);
        /* 150 = 6 hand cards with 25 animations each. */
        for (i = 0; i < 150; i++) {
            SAFE_DELETE(Anm_dtor, self->handAnm[0][i]);
        }
        /* 21 = 3 set cards with 7 animations each. */
        for (i = 0; i < 21; i++) {
            SAFE_DELETE(Anm_dtor, self->setAnm[0][i]);
        }
        for (i = 0; i < 5; i++) {
            SAFE_DELETE(Anm_dtor, self->noticeAnm[i]);
        }
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Anm_dtor, self->anm3D8[0][i]);
        }
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm3F0[i]);
        }
        for (i = 0; i < 3; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm408[i]);
        }
        for (i = 0; i < 12; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm414[i]);
        }
        for (i = 0; i < 6; i++) {
            SAFE_DELETE(Anm_dtor, ((RaceCardHudAnms *) self)->anm444[i]);
        }
        /* Shared resources and text panes. */
        SAFE_DELETE(G3dResource_dtor, self->res74);
        SAFE_DELETE(G3dResource_dtor, self->res78);
        SAFE_DELETE(CTextPaneSet_dtor, self->layout828);
        SAFE_DELETE(CTextPaneSet_dtor, self->layout82C);
        SAFE_DELETE(CTextPaneSet_dtor, self->layout830);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
