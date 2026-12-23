/* game/menu/title_opening_part2.c  0x800EB57C-0x800EB690. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800EB57C size 0x114 proven: /OpDemo/OpDemo_LZ.bin, camera setup */
extern void *gGameData;
extern void *gSoundManager;
extern void *g_sceneManager;
extern const char lbl_80259000[]; /* opening script file name */
void *operator_new(u32 size, s32 heap);
void *File_ctorEx(void *self, const char *path, u8 useMEM2, u8 compressed, s8 priority);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void *SceneManager_GetLayer(void *self, s32 index);
void SceneLayer_SetFar(void *self, f32 distance);
void SoundManager_LoadGroup(void *self, s32 group);
void CNowLoadingTask_Show(CNowLoadingTask *self);

typedef struct Opening {
    /* 0x0 */ s32 state;
    /* 0x4 */ void *scriptFile;
    /* 0x8 */ u8 unk8_[0x1C];
    /* 0x24 */ s32 cut;
    /* 0x28 */ u8 unk28_[0x4];
    /* 0x2C */ s32 frame;
    /* 0x30 */ u8 unk30_[0x1C30];
    /* 0x1C60 */ s8 unk1C60;
    /* 0x1C64 */ s32 unk1C64;
    /* 0x1C68 */ s8 unk1C68;
} Opening;

/* Starts loading the opening demo: opens its first file, lets the picture layers see very far, loads sound
 * group 0 and shows the loading picture. */
void COpening_Load(Opening *self) {
    void *file;

    self->state = 0;
    file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorEx(file, lbl_80259000, 1, 1, 1);
    }
    self->scriptFile = file;
    self->cut = 0;
    self->frame = 0;
    SceneManager_SetOutlineEnabled(g_sceneManager, 1);
    {
        void *const layerA = SceneManager_GetLayer(g_sceneManager, 0xA);
        void *const layer6 = SceneManager_GetLayer(g_sceneManager, 6);
        void *const layer14 = SceneManager_GetLayer(g_sceneManager, 0x14);
        void *const layer2 = SceneManager_GetLayer(g_sceneManager, 2);

        /* far limit of the camera for the four layers of the demo */
        SceneLayer_SetFar(layerA, 1000000.0f);
        SceneLayer_SetFar(layer6, 1000000.0f);
        SceneLayer_SetFar(layer14, 1000000.0f);
        SceneLayer_SetFar(layer2, 1000000.0f);
    }
    SoundManager_LoadGroup(gSoundManager, 0);
    /* loading picture; the pointer to its task is at 0x7B30 of the game data */
    CNowLoadingTask_Show(M2C_FIELD(gGameData, CNowLoadingTask **, 0x7B30));
    self->unk1C60 = 0;
    self->unk1C64 = 0;
    self->unk1C68 = 0;
}
