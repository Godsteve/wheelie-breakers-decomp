/* game/menu/title_opening__800EB2C0.c: COpening_dtor. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EB2C0 size 0x2BC proven: frees files, scenes */
#include "wb/menu.h"

typedef struct Opening {
    /* 0x0 */ s32 state;
    /* 0x4 */ void *archiveFile;
    /* 0x8 */ void *movieTextFile;
    /* 0xC */ void **modelFiles;
    /* 0x10 */ void **cutFiles;
    /* 0x14 */ void **effectFiles;  /* 3 for each effect */
    /* 0x18 */ s32 modelFileCount;
    /* 0x1C */ s32 effectCount;
    /* 0x20 */ u8 *cuts;  /* new[] array, count stored 0x10 bytes in front */
    /* 0x24 */ s32 cut;
    /* 0x28 */ s32 cutCount;
    /* 0x2C */ u8 unk2C_[0x7D8];
    /* 0x804 */ u8 modelMtx[100][0x30];
    /* 0x1AC4 */ void *skyModel;
    /* 0x1AC8 */ s32 *effectIds;
} Opening;

extern void *g_sceneManager;
extern void *g_fileManager;
extern void *g_effectManager;
extern f32 lbl_803B4920;
void COpening_ReleaseCut(Opening *self);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void SceneManager_SetCaptureDraw(void *self, s32 draw, u8 alpha);
void *SceneManager_GetLayer(void *self, s32 index);
void SceneLayer_SetTwist(void *layer, f32 twist);
void FileManager_ClearArchives(void *self);
void *File_dtor(void *self, s32 destroy);
void EffectManager_UnloadFile(void *self, s32 effect);
void operator_delete_array(void *p);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void *Mtx34_dtor(void *self, s32 destroy);
void __dl__FPv(void *p);

/* Destructor of the opening demo: frees the running cut, all files, the list of cuts and the effects, and sets
 * the picture layers back to normal. destroy > 0 also frees the object itself. */
void *COpening_dtor(Opening *self, s16 destroy) {
    s32 i;
    s32 j;

    if (self != NULL) {
        /* models and effects of the current cut */
        COpening_ReleaseCut(self);
        SceneManager_SetOutlineEnabled(g_sceneManager, 0);
        SceneManager_SetCaptureDraw(g_sceneManager, NULL, 0);
        /* forget the archive of the demo, then free the files */
        FileManager_ClearArchives(g_fileManager);
        if (self->archiveFile != NULL) {
            File_dtor(self->archiveFile, 1);
            self->archiveFile = NULL;
        }
        if (self->movieTextFile != NULL) {
            File_dtor(self->movieTextFile, 1);
            self->movieTextFile = NULL;
        }
        /* one scene file for each cut */
        for (i = 0; i < self->cutCount; i++) {
            if (self->cutFiles[i] != NULL) {
                File_dtor(self->cutFiles[i], 1);
                self->cutFiles[i] = NULL;
            }
        }
        if (self->cutFiles != NULL) {
            operator_delete_array(self->cutFiles);
            self->cutFiles = NULL;
        }
        /* model files */
        for (i = 0; i < self->modelFileCount; i++) {
            if (self->modelFiles[i] != NULL) {
                File_dtor(self->modelFiles[i], 1);
                self->modelFiles[i] = NULL;
            }
        }
        if (self->modelFiles != NULL) {
            operator_delete_array(self->modelFiles);
            self->modelFiles = NULL;
        }
        /* three files for each effect */
        for (i = 0; i < self->effectCount * 3; i++) {
            if (self->effectFiles[i] != NULL) {
                File_dtor(self->effectFiles[i], 1);
                self->effectFiles[i] = NULL;
            }
        }
        if (self->effectFiles != NULL) {
            operator_delete_array(self->effectFiles);
            self->effectFiles = NULL;
        }
        if (self->cuts != NULL) {
            if (self->cuts != NULL) {
                /* the memory block starts 0x10 bytes before the first cut */
                operator_delete_array(self->cuts - 0x10);
            }
            self->cuts = NULL;
        }
        for (j = 0; j < self->effectCount; j++) {
            /* remove the effects from the effect system */
            EffectManager_UnloadFile(g_effectManager, self->effectIds[j]);
        }
        if (self->effectIds != NULL) {
            operator_delete_array(self->effectIds);
            self->effectIds = NULL;
        }
        {
            const s32 layerA = SceneManager_GetLayer(g_sceneManager, 0xA);
            const s32 layer6 = SceneManager_GetLayer(g_sceneManager, 6);
            const s32 layer14 = SceneManager_GetLayer(g_sceneManager, 0x14);
            const s32 layer2 = SceneManager_GetLayer(g_sceneManager, 2);

            /* the camera of the demo may have been tilted */
            SceneLayer_SetTwist(layerA, 0.0f);
            SceneLayer_SetTwist(layer6, 0.0f);
            SceneLayer_SetTwist(layer14, 0.0f);
            SceneLayer_SetTwist(layer2, 0.0f);
        }
        __destroy_arr(self->modelMtx, Mtx34_dtor, 0x30, 100);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
