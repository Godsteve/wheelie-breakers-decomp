/* game/engine/system_scene_manager_part2.c  0x8001D13C-0x8001D2E4. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void SceneLayer_Calc(SceneLayer *layer);
void SceneLayer_RebuildList(SceneLayer *layer);
void SceneManager_CalcLate(SceneManager *self);
void SceneManager_CalcMain(SceneManager *self);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
void SceneManager_SetFadeColor(SceneManager *self, s8 arg1, s8 arg2, s8 arg3, s8 arg4);
void SceneManager_SetFadeEnabled(SceneManager *self, s8 arg1);
void SceneManager_SetOutlineEnabled(SceneManager *self, s8 arg1);
void SceneManager_SkipOutline(SceneManager *self);
void UpdateFrame__Q34nw4r3g3d7ScnRootFv(void *scnRoot);

/* 8001D13C size 0x28 proven: layers + index * 0x110, 201 callers */
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 0x1C)) {
        return 0;
    }
    return *arg0 + (arg1 * 0x110);
}

/* 8001D164 size 0x8 tested: writes byte 2C | live: 0: the black outlines vanish, 1: they return */
void SceneManager_SetOutlineEnabled(SceneManager *self, s8 arg1) {
    self->unk2C = (u8) arg1;
}

/* 8001D16C size 0xC guess: writes 1 to byte 2D while the Home menu is open | live: ran only where expected */
void SceneManager_SkipOutline(SceneManager *self) {
    self->homeOpen = 1;
}

/* 8001D178 size 0x8 proven: byte 32, gate of DrawFade */
void SceneManager_SetFadeEnabled(SceneManager *self, s8 arg1) {
    self->fadeEnabled = (u8) arg1;
}

/* 8001D180 size 0x14 proven: bytes 2E-31, used by DrawFade */
void SceneManager_SetFadeColor(SceneManager *self, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    self->fadeR = (u8) arg1;
    self->fadeG = (u8) arg2;
    self->fadeB = (u8) arg3;
    self->fadeA = (u8) arg4;
}

/* 8001D194 size 0xB4 proven: calculates the main layers */
/* Calculates layers 0 to 19 for this frame and moves the animations of their scene roots on. The other layers
 * follow later in SceneManager_CalcLate. */
void SceneManager_CalcMain(SceneManager *self) {
    s32 i;

    for (i = 0; i < 28; i++) {
        if (i >= 20) {
            break;
        }
        SceneLayer_RebuildList(&self->layers[i]);
        SceneLayer_Calc(&self->layers[i]);
    }
    /* Animations stand still while calcEnabled is 0. */
    if (self->calcEnabled) {
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[0]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[3]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[4]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[2]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[1]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[6]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[8]);
    }
}

/* 8001D248 size 0x9C proven: calculates the remaining layers */
/* Calculates the late layers (20 and 24 to 27) and moves their scene roots on. The main loop does this only
 * when the game is not paused. */
void SceneManager_CalcLate(SceneManager *self) {
    s32 i;

    SceneLayer_RebuildList(&self->layers[20]);
    SceneLayer_Calc(&self->layers[20]);
    for (i = 24; i <= 27; i++) {
        SceneLayer_RebuildList(&self->layers[i]);
        SceneLayer_Calc(&self->layers[i]);
    }
    if (self->calcEnabled) {
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[5]);
        UpdateFrame__Q34nw4r3g3d7ScnRootFv(self->scnRoots[7]);
    }
}
