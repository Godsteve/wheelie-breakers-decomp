/* game/menu/race_race_pause_menu.c  0x800E8188-0x800E85EC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CRacePauseMenu_ctor(void *arg0);

/* 800E8188 size 0x150 tested: clears members | live: one call from RaceHud_Init per race load; the object is the one that Create, Update, Draw and the dtor get later */
s32 CRacePauseMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x200) = 0;
    M2C_FIELD(arg0, s32 *, 0x1B4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA8) = 0;
    M2C_FIELD(arg0, s32 *, 0xAC) = 0;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x194) = 0;
    M2C_FIELD(arg0, s32 *, 0x198) = 0;
    M2C_FIELD(arg0, s32 *, 0x19C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x204) = 0;
    M2C_FIELD(arg0, s32 *, 0x208) = 0;
    return (s32) arg0;
}

/* 800E82D8 size 0x314 tested: frees models, anims, panes | live: one call from RaceHud_dtor when the race is left with Exit, on the object that Update and Draw got each frame, with delete flag 1; never at any other time */
#pragma use_lmw_stmw on
void operator_delete_array(void *array);
void __dl__FPv(void *p);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void *G3dResource_dtor(void *self, s32 destroy);

typedef struct RacePauseMenu {
    /* 0x000 */ void *fileData[5];
    /* 0x014 */ void *itemData[4];
    /* 0x024 */ void *res;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ void *models[11];
    /* 0x05C */ void *itemModels[4];
    /* 0x06C */ void *frameAnms[1];
    /* 0x070 */ void *anms[24];
    /* 0x0D0 */ u8 unkD0[0x11C];
    /* 0x1EC */ CTextPaneSet *titlePanes;
    /* 0x1F0 */ CTextPaneSet *helpPanes;
    /* 0x1F4 */ CTextPaneSet *itemPanes[4];
    /* 0x204 */ CTextPaneSet *messagePanes;
} RacePauseMenu;

#define DELETE_MODEL(no)                    \
    if (self->models[no] != NULL) {         \
        Model_dtor(self->models[no], 1);    \
        self->models[no] = NULL;            \
    }

#define DELETE_DATA(no)                         \
    if (self->fileData[no] != NULL) {           \
        operator_delete_array(self->fileData[no]); \
        self->fileData[no] = NULL;              \
    }

/* Destructor of the race pause menu: frees 11 models, five data blocks, four menu entries, all animations, the
 * archive and the text panes. destroy > 0 also frees the object itself. */
void *CRacePauseMenu_dtor(RacePauseMenu *self, s16 destroy) {
    s32 i;

    if (self != NULL) {
        DELETE_MODEL(0)
        DELETE_MODEL(1)
        DELETE_MODEL(2)
        DELETE_MODEL(3)
        DELETE_MODEL(4)
        DELETE_MODEL(5)
        DELETE_MODEL(6)
        DELETE_MODEL(7)
        DELETE_MODEL(8)
        DELETE_MODEL(9)
        DELETE_MODEL(10)
        DELETE_DATA(0)
        DELETE_DATA(1)
        DELETE_DATA(2)
        DELETE_DATA(3)
        DELETE_DATA(4)
        /* menu entries: model, copy of the model file and text panes */
        for (i = 0; i < 4; i++) {
            if (self->itemModels[i] != NULL) {
                Model_dtor(self->itemModels[i], 1);
                self->itemModels[i] = NULL;
            }
            if (self->itemData[i] != NULL) {
                operator_delete_array(self->itemData[i]);
                self->itemData[i] = NULL;
            }
            if (self->itemPanes[i] != NULL) {
                CTextPaneSet_dtor(self->itemPanes[i], 1);
                self->itemPanes[i] = NULL;
            }
        }
        /* a list with only one animation */
        for (i = 0; i < 1; i++) {
            if (self->frameAnms[i] != NULL) {
                Anm_dtor(self->frameAnms[i], 1);
                self->frameAnms[i] = NULL;
            }
        }
        /* six animations for each of the four entries */
        for (i = 0; i < 24; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* text panes for title, help and message */
        if (self->titlePanes != NULL) {
            CTextPaneSet_dtor(self->titlePanes, 1);
            self->titlePanes = NULL;
        }
        if (self->helpPanes != NULL) {
            CTextPaneSet_dtor(self->helpPanes, 1);
            self->helpPanes = NULL;
        }
        if (self->messagePanes != NULL) {
            CTextPaneSet_dtor(self->messagePanes, 1);
            self->messagePanes = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
