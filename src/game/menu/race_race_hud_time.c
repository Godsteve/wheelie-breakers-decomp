/* game/menu/race_race_hud_time.c  0x800FB060-0x800FB18C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 RaceTimeHud_ctor(void *arg0);

/* 800FB060 size 0x44 proven: clears members */
s32 RaceTimeHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xFC) = 0;
    M2C_FIELD(arg0, s32 *, 0x100) = 0;
    M2C_FIELD(arg0, s32 *, 0x104) = 0;
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
    M2C_FIELD(arg0, s32 *, 0x10C) = 0;
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s32 *, 0x114) = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = 0;
    M2C_FIELD(arg0, s32 *, 0x12C) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    return (s32) arg0;
}

/* 800FB0A4 size 0xE8 proven: frees models, anims, panes */
typedef struct RaceTimeHud {
    /* 0x0 */ s32 buffer;
    /* 0x4 */ s32 *res;
    /* 0x8 */ void *model;
    /* 0xC */ void *anms[2];
    /* 0x14 */ u8 unk14_[0x118];
    /* 0x12C */ CTextPaneSet *panes;
} RaceTimeHud;

/* Destructor of the lap time display: frees the copy of the model file, the model, two animations, the text
 * panes and the resource. Frees the object too if destroy is above 0. */
void *RaceTimeHud_dtor(RaceTimeHud *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        /* own copy of the model file */
        if (self->buffer != 0) {
            operator_delete_array(self->buffer);
            self->buffer = 0;
        }
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        /* animations */
        for (i = 0; i < 2; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        /* text panes and resource */
        if (self->panes != NULL) {
            CTextPaneSet_dtor(self->panes, 1);
            self->panes = NULL;
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
