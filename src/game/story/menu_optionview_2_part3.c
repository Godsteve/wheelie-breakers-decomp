/* game/story/menu_optionview_2_part3.c  0x800B3D18-0x800B3FA0. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
s32 GameData_GetActiveSlot(void *arg0);
M2C_UNK MenuData_SetHelpText(s32, s32, void *);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *MenuDialogYesNo_dtor(void *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
s32 OptionDataView_ctor(void *arg0);
void *OptionDataView_dtor(void *self, s32 flag);
void OptionDestinyDrawView_LoadFromProfile(void *arg0);
void OptionDestinyDrawView_SetButtonState(s32 arg0, s32 arg1, s32 arg2);
void OptionDestinyDrawView_SetCursorState(void *self, s32 state);
void OptionDestinyDrawView_SetGuideVisible(void *arg0, s8 arg1);
void OptionDestinyDrawView_ShowHelp(void *arg0);
void OptionDestinyDrawView_StoreToProfile(void *arg0);
void __dl__FPv(s32 arg0);
extern void *gGameData;
extern s32 gMenuData;

/* 800B3D18 size 0xA8 tested: cursor from profile +916 | live: off/on on the options screen */
void OptionDestinyDrawView_LoadFromProfile(void *arg0) {
    if ((s32) M2C_FIELD(GameData_GetActiveSlot(gGameData), u8 *, 0x916) != 0) {
        M2C_FIELD(arg0, s32 *, 0xA8) = 0;
        OptionDestinyDrawView_SetButtonState((s32) arg0, 0, 2);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) != 1) {
            OptionDestinyDrawView_SetButtonState((s32) arg0, 1, 1);
        }
    } else {
        M2C_FIELD(arg0, s32 *, 0xA8) = 1;
        OptionDestinyDrawView_SetButtonState((s32) arg0, 1, 2);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) != 1) {
            OptionDestinyDrawView_SetButtonState((s32) arg0, 0, 1);
        }
    }
}

/* 800B3DC0 size 0x50 tested: writes profile +916 | live: off/on on the options screen */
void OptionDestinyDrawView_StoreToProfile(void *arg0) {
    s32 temp_r3;

    temp_r3 = GameData_GetActiveSlot(gGameData);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA8) == 0) {
        M2C_FIELD(temp_r3, s8 *, 0x916) = 1;
        return;
    }
    M2C_FIELD(temp_r3, s8 *, 0x916) = 0;
}

/* 800B3E10 size 0x40 tested: tail call to SetButtonState | live: off/on on the options screen */
#define OptionDestinyDrawView_SetButtonState ((void (*)(void *self, s32 button, s32 state))OptionDestinyDrawView_SetButtonState)
/* Shows the row under the cursor (+A8) as selected (0), idle (1) or pressed (2). Other values do nothing. */
void OptionDestinyDrawView_SetCursorState(void *self, s32 state) {
    if (state == 0) {
        OptionDestinyDrawView_SetButtonState(self, M2C_FIELD(self, s32 *, 0xA8), 0);
    } else if (state == 1) {
        OptionDestinyDrawView_SetButtonState(self, M2C_FIELD(self, s32 *, 0xA8), 1);
    } else if (state == 2) {
        OptionDestinyDrawView_SetButtonState(self, M2C_FIELD(self, s32 *, 0xA8), 2);
    }
}
#undef OptionDestinyDrawView_SetButtonState

/* 800B3E50 size 0x8 tested: live test: Code: the byte +164 is read only in Draw, where it decides whether the button guide models 3 and 4 are drawn. OptionSoundView, OptionEditView (SetActive) and OptionSummonCameraView (SetButt */
void OptionDestinyDrawView_SetGuideVisible(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x164) = arg1;
}

/* 800B3E58 size 0x20 tested: sets base help text for the cursor | live: off/on on the options screen */
void OptionDestinyDrawView_ShowHelp(void *arg0) {
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0xA8) + 3) * 4)), s32 *, 0x150), arg0);
}

/* 800B3E78 size 0xC tested: called right after new; texts Data Management, Save, Load, Auto Save; loaded but never drawn; class name invented | live: created once per screen, fields set in fresh memory */
s32 OptionDataView_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x2E4) = 0;
    return (s32) arg0;
}

/* 800B3E84 size 0x11C tested: frees models, anims and resource file; texts Data Management, Save, Load, Auto Save; loaded but never drawn; class name invented | live: deleted once with its owner, same address */
/* Destructor of the data page of the options. Frees everything the object owns; the memory of the object itself
 * is freed only when the flag is above 0. */
void *OptionDataView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *yesNoDialog;
    void *okDialog;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 8 models at +0 and models that only gave the layout at +20. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x20);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x20) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 8);
        /* Free 10 animations at +A0. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0xA0);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0xA0) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0xA);
        /* Then the layout file at +C8, the one-button dialog at +FC, the yes/no dialog at +100. */
        resource = M2C_FIELD(self, s32 **, 0xC8);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xC8) = NULL;
        }
        okDialog = M2C_FIELD(self, void **, 0xFC);
        if (okDialog != NULL) {
            MenuDialogOk_dtor(okDialog, 1);
            M2C_FIELD(self, void **, 0xFC) = NULL;
        }
        yesNoDialog = M2C_FIELD(self, void **, 0x100);
        if (yesNoDialog != NULL) {
            MenuDialogYesNo_dtor(yesNoDialog, 1);
            M2C_FIELD(self, void **, 0x100) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
