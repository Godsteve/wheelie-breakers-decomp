/* game/race2/menu_main_menu_task.c  0x8008A8C8-0x8008AA98. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *Anm_dtor(Anm *self, s32 arg1);
s32 *CButtonGuide_dtor(s32 *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void MainMenuDisp_ctor(void);
void *MainMenuDisp_dtor(void *self, s32 freeMemory);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8008A8C8 size 0x4 likely: empty constructor | live: ran only where expected */
void MainMenuDisp_ctor(void) {

}

/* 8008A8CC size 0x1CC proven: frees models/anims */
/* Destructor of the main menu picture. Deletes all models and animations, the resource and the button help;
 * with freeMemory above 0 the object itself too. */
void *MainMenuDisp_dtor(void *self, s32 freeMemory) {
    void *helpAnmSlot;
    void *helpSlot;
    void *hintSlot;
    void *anmSlot;
    void *buttonSlot;
    void *helpPosModel;
    void *helpModel;
    void *hintPosModel;
    void *hintModel;
    void *buttonPosModel;
    void *buttonModel;
    s32 helpAnmNo;
    s32 helpNo;
    s32 hintNo;
    s32 anmNo;
    s32 buttonNo;
    s32 *resource;
    s32 *buttonGuide;
    Anm *helpAnm;
    Anm *buttonAnm;

    if (self != NULL) {
        /* The 5 menu buttons: model and model that holds the position. The pointer moves on by 4 bytes each round. */
        buttonSlot = self;
        buttonNo = 0;
        do {
            buttonModel = M2C_FIELD(buttonSlot, void **, 0);
            if (buttonModel != NULL) {
                Model_dtor(buttonModel, 1);
                M2C_FIELD(buttonSlot, void **, 0) = NULL;
            }
            buttonPosModel = M2C_FIELD(buttonSlot, void **, 0x14);
            if (buttonPosModel != NULL) {
                Model_dtor(buttonPosModel, 1);
                M2C_FIELD(buttonSlot, void **, 0x14) = NULL;
            }
            buttonNo += 1;
            buttonSlot += 4;
        } while (buttonNo < 5);
        /* 30 button animations, 6 for each button. */
        anmSlot = self;
        anmNo = 0;
        do {
            buttonAnm = M2C_FIELD(anmSlot, Anm **, 0x28);
            if (buttonAnm != NULL) {
                Anm_dtor(buttonAnm, 1);
                M2C_FIELD(anmSlot, Anm **, 0x28) = NULL;
            }
            anmNo += 1;
            anmSlot += 4;
        } while (anmNo < 0x1E);
        /* 2 button help pictures. */
        hintSlot = self;
        hintNo = 0;
        do {
            hintModel = M2C_FIELD(hintSlot, void **, 0xA0);
            if (hintModel != NULL) {
                Model_dtor(hintModel, 1);
                M2C_FIELD(hintSlot, void **, 0xA0) = NULL;
            }
            hintPosModel = M2C_FIELD(hintSlot, void **, 0xA8);
            if (hintPosModel != NULL) {
                Model_dtor(hintPosModel, 1);
                M2C_FIELD(hintSlot, void **, 0xA8) = NULL;
            }
            hintNo += 1;
            hintSlot += 4;
        } while (hintNo < 2);
        /* 6 help pictures. */
        helpSlot = self;
        helpNo = 0;
        do {
            helpModel = M2C_FIELD(helpSlot, void **, 0xB0);
            if (helpModel != NULL) {
                Model_dtor(helpModel, 1);
                M2C_FIELD(helpSlot, void **, 0xB0) = NULL;
            }
            helpPosModel = M2C_FIELD(helpSlot, void **, 0xC8);
            if (helpPosModel != NULL) {
                Model_dtor(helpPosModel, 1);
                M2C_FIELD(helpSlot, void **, 0xC8) = NULL;
            }
            helpNo += 1;
            helpSlot += 4;
        } while (helpNo < 6);
        /* 12 animations of the help pictures, 2 each. */
        helpAnmSlot = self;
        helpAnmNo = 0;
        do {
            helpAnm = M2C_FIELD(helpAnmSlot, Anm **, 0xE0);
            if (helpAnm != NULL) {
                Anm_dtor(helpAnm, 1);
                M2C_FIELD(helpAnmSlot, Anm **, 0xE0) = NULL;
            }
            helpAnmNo += 1;
            helpAnmSlot += 4;
        } while (helpAnmNo < 0xC);
        /* Resource file and button help. */
        resource = M2C_FIELD(self, s32 **, 0x110);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x110) = NULL;
        }
        buttonGuide = M2C_FIELD(self, s32 **, 0x2AC);
        if (buttonGuide != NULL) {
            CButtonGuide_dtor(buttonGuide, 1);
            M2C_FIELD(self, s32 **, 0x2AC) = NULL;
        }
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
