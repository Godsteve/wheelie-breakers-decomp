/* game/menu/race_race_hud_cutin.c  0x80120E98-0x8012107C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
s32 RaceCutinHud_ctor(void *arg0);
void *RaceCutinHud_dtor(void *self, s32 mode);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);

/* 80120E98 size 0x64 proven: clears */
s32 RaceCutinHud_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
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
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return (s32) arg0;
}

/* 80120EFC size 0x180 proven: frees models, anims */
/* Frees the cut-in pictures of the race screen with their models, animations and files. The object itself is
 * freed only when mode is above 0. Returns the object. */
void *RaceCutinHud_dtor(void *self, s32 mode) {
    void *characterAnimEntry;
    void *mcAnimEntry;
    void *side;
    void *entry;
    void *characterAnim;
    void *mcAnim;
    void *model;
    void *mcModel;
    s32 characterAnimIndex;
    s32 mcAnimIndex;
    s32 sideIndex;
    s32 i;
    s32 characterFile;
    s32 mcFile;
    s32 *textureResource;
    s32 *animResource;

    if (self != NULL) {
        /* the announcer (mc): own copy of the file at +0 and the model at +0x10 */
        mcFile = M2C_FIELD(self, s32 *, 0);
        if (mcFile != 0) {
            operator_delete_array(mcFile);
            M2C_FIELD(self, s32 *, 0) = 0;
        }
        mcModel = M2C_FIELD(self, void **, 0x10);
        if (mcModel != NULL) {
            Model_dtor(mcModel, 1);
            M2C_FIELD(self, void **, 0x10) = NULL;
        }
        /* own copy of the character file at +4 */
        characterFile = M2C_FIELD(self, s32 *, 4);
        if (characterFile != 0) {
            operator_delete_array(characterFile);
            M2C_FIELD(self, s32 *, 4) = 0;
        }
        /* two character models for each of the two sides, from +0x14 */
        side = self;
        sideIndex = 0;
        do {
            entry = side;
            i = 0;
loop_9:
            model = M2C_FIELD(entry, void **, 0x14);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(entry, void **, 0x14) = NULL;
            }
            i += 1;
            entry += 4;
            if (i < 2) {
                goto loop_9;
            }
            sideIndex += 1;
            side += 8;
        } while (sideIndex < 2);
        /* 4 animations of the announcer at +0x2C */
        mcAnimEntry = self;
        mcAnimIndex = 0;
        do {
            mcAnim = M2C_FIELD(mcAnimEntry, void **, 0x2C);
            if (mcAnim != NULL) {
                Anm_dtor(mcAnim, 1);
                M2C_FIELD(mcAnimEntry, void **, 0x2C) = NULL;
            }
            mcAnimIndex += 1;
            mcAnimEntry += 4;
        } while (mcAnimIndex < 4);
        /* 10 character animations at +0x3C, five for each side */
        characterAnimEntry = self;
        characterAnimIndex = 0;
        do {
            characterAnim = M2C_FIELD(characterAnimEntry, void **, 0x3C);
            if (characterAnim != NULL) {
                Anm_dtor(characterAnim, 1);
                M2C_FIELD(characterAnimEntry, void **, 0x3C) = NULL;
            }
            characterAnimIndex += 1;
            characterAnimEntry += 4;
        } while (characterAnimIndex < 0xA);
        /* the files with the animations (+8) and the textures (+0xC) */
        animResource = M2C_FIELD(self, s32 **, 8);
        if (animResource != NULL) {
            G3dResource_dtor(animResource, 1);
            M2C_FIELD(self, s32 **, 8) = NULL;
        }
        textureResource = M2C_FIELD(self, s32 **, 0xC);
        if (textureResource != NULL) {
            G3dResource_dtor(textureResource, 1);
            M2C_FIELD(self, s32 **, 0xC) = NULL;
        }
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
