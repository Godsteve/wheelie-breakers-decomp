/* game/story/menu_optionview_part3.c  0x800ADB50-0x800ADE4C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void OptionSoundView_ctor(void);
void *OptionSoundView_dtor(void *self, s32 flag);
void __dl__FPv(s32 arg0);

/* 800ADB50 size 0x194 tested: switches button anim by state; class name invented | live: off: button colour does not change */
typedef struct Anm Anm;
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);

typedef struct OptionTopViewButtons {
    void *models[14]; /* 0x00 the first ones are the buttons */
    Anm *anims[54]; /* 0x38 six per button: two each for selected, idle and decided */
    s32 buttonState[9]; /* 0x110 */
} OptionTopViewButtons;

/* attaches the two animations that belong to the state and starts them */
void OptionTopView_SetButtonState(OptionTopViewButtons *self, s32 button, s32 state) {
    Anm **anm;

    switch (state) {
    case 0:
        self->buttonState[button] = 0;
        anm = &self->anims[button * 6];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        anm = &self->anims[button * 6 + 1];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        break;
    case 1:
        anm = &self->anims[button * 6 + 2];
        self->buttonState[button] = 1;
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        anm = &self->anims[button * 6 + 3];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        break;
    case 2:
        anm = &self->anims[button * 6 + 4];
        self->buttonState[button] = 2;
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        anm = &self->anims[button * 6 + 5];
        Anm_Restart(*anm);
        Model_SetAnim(self->models[button], Anm_GetObj(*anm));
        break;
    }
}

/* 800ADCE4 size 0x4 likely: called right after new; class name invented | live: ran only where expected */
void OptionSoundView_ctor(void) {

}

/* 800ADCE8 size 0x164 tested: frees models, anims and resource file; class name invented | live: deleted once with its owner, same address */
/* Destructor of the sound page. Frees everything the object owns; the memory of the object itself is freed only
 * when the flag is above 0. */
void *OptionSoundView_dtor(void *self, s32 flag) {
    void *animSlot2;
    void *animSlot;
    void *modelSlot2;
    void *modelSlot;
    void *anim2;
    void *anim;
    void *layoutModel2;
    void *model2;
    void *layoutModel;
    void *model;
    s32 n;
    s32 k;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 6 models at +0 and models that only gave the layout at +18. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x18);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x18) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 6);
        /* Free 3 models at +C0 and models that only gave the layout at +CC. */
        modelSlot2 = self;
        j = 0;
        do {
            model2 = M2C_FIELD(modelSlot2, void **, 0xC0);
            if (model2 != NULL) {
                Model_dtor(model2, 1);
                M2C_FIELD(modelSlot2, void **, 0xC0) = NULL;
            }
            layoutModel2 = M2C_FIELD(modelSlot2, void **, 0xCC);
            if (layoutModel2 != NULL) {
                Model_dtor(layoutModel2, 1);
                M2C_FIELD(modelSlot2, void **, 0xCC) = NULL;
            }
            j += 1;
            modelSlot2 += 4;
        } while (j < 3);
        /* Free 18 animations at +78. */
        animSlot = self;
        k = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x78);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x78) = NULL;
            }
            k += 1;
            animSlot += 4;
        } while (k < 0x12);
        /* Free 3 animations at +FC. */
        animSlot2 = self;
        n = 0;
        do {
            anim2 = M2C_FIELD(animSlot2, void **, 0xFC);
            if (anim2 != NULL) {
                Anm_dtor(anim2, 1);
                M2C_FIELD(animSlot2, void **, 0xFC) = NULL;
            }
            n += 1;
            animSlot2 += 4;
        } while (n < 3);
        /* Then the layout file at +108. */
        resource = M2C_FIELD(self, s32 **, 0x108);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x108) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
