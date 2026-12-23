/* game/menu/title_opening__800EB690.c: COpening_Exec. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EB690 size 0x2A0 tested: states: archive, _Movie_Text.txt, files, play | live: off: NowLoading stays for ever; on: the opening movie loads and plays */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
/* one cut of the opening, read from _Movie_Text.txt; the names point into that text */
typedef struct OpeningCut {
    /* 0x0000 */ s32 cutNo;
    /* 0x0004 */ s32 lastFrame;
    /* 0x0008 */ char *cameraName;
    /* 0x000C */ char *modelNames[100];
    /* 0x019C */ char *animNames[100];
    /* 0x032C */ s32 modelFileNo[100];
    /* 0x04BC */ char *skyName;
    /* 0x04C0 */ s32 skyFileNo;
    /* 0x04C4 */ char *effectNames[100];
    /* 0x0654 */ char *effectModels[100];
    /* 0x07E4 */ char *effectNodes[100];
    /* 0x0974 */ Vec3f effectOffset[100];
    /* 0x0E24 */ Vec3f effectRotate[100];
    /* 0x12D4 */ s32 effectStart[100];
    /* 0x1464 */ s32 effectFileNo[100];
    /* 0x15F4 */ u8 unk15F4[0x320];
    /* 0x1914 */ s32 captureFrame;
    /* 0x1918 */ s32 crossFadeStart;
    /* 0x191C */ s32 crossFadeEnd;
} OpeningCut; /* size 0x1920 */


typedef struct Opening {
    /* 0x0000 */ s32 state;
    /* 0x0004 */ void *archive;
    /* 0x0008 */ void *movieText;
    /* 0x000C */ void **modelFiles;
    /* 0x0010 */ void **cutFiles;
    /* 0x0014 */ void **effectFiles; /* three files for each effect: bph, bpc, tpl */
    /* 0x0018 */ s32 modelFileCount;
    /* 0x001C */ s32 effectFileCount;
    /* 0x0020 */ OpeningCut *cuts;
    /* 0x0024 */ s32 cutIndex;
    /* 0x0028 */ s32 cutCount;
    /* 0x002C */ s32 frame;
    /* 0x0030 */ void *sceneRes;
    /* 0x0034 */ u8 unk34[0x1A94];
    /* 0x1AC8 */ void **effectHandles;
    /* 0x1ACC */ void *effects[100];
    /* 0x1C5C */ s32 bgmHandle;
    /* 0x1C60 */ u8 isSkipping;
    /* 0x1C64 */ s32 skipTimer;
    /* 0x1C68 */ u8 fadeAlpha;
} Opening;

void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *File_GetData(void *self);
u32 File_GetSize(void *self);
extern void *gSoundManager;
extern void *gGameData;

typedef struct SystemState {
    /* 0x00 */ u8 unk0[0x11];
    /* 0x11 */ u8 unk11;  /* set while the opening runs */
} SystemState;
extern SystemState *g_system;
s32 File_IsLoaded(void *self);
s32 File_GetStatus(void *self);
void *File_ctor(void *self, const char *path, s8 priority);
s32 FileManager_AddArchive(void *self, void *data);
void COpening_ParseMovieText(Opening *self);
void COpening_LoadFiles(Opening *self);
s32 COpening_IsLoading(Opening *self);
void COpening_SetupCut(Opening *self, s32 cutIndex);
void COpening_SetupScene(Opening *self, s32 cutIndex);
void COpening_UpdateCut(Opening *self);
void SoundManager_Prepare(void *self, u32 soundId, s32 *handle, s32 a, s32 b);
s32 SoundManager_GetStatus(void *self, s32 *handle);
void SoundManager_StartPrepared(void *self, s32 *handle, f32 volume, f32 pitch);
void *EffectManager_LoadFile(void *self, void *bph, u32 bphSize, void *bpc, u32 bpcSize, void *tpl);
void CNowLoadingTask_Hide(void *self);
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);
extern void *g_fileManager;
extern void *g_effectManager;
extern void *g_graphics;
extern const f32 lbl_803B2FA8; /* 1.0f, the default volume */
extern const char lbl_80259000[]; /* "/OpDemo/OpDemo_LZ.bin", then at 0x16 "/OpDemo/_Movie_Text.txt" */

static inline s32 IsTextLoading(Opening *self) {
    s32 isLoading = 0;

    if (self->movieText != NULL && File_GetStatus(self->movieText)) {
        isLoading = 1;
    }
    return isLoading;
}

static inline void LoadEffectFiles(Opening *self) {
    void *bpc;
    void *bph;
    s32 i;
    u32 bphSize;
    u32 bpcSize;
    if (self->effectFileCount != 0) {
        self->effectHandles = (void **)operator_new_array(self->effectFileCount * sizeof(void *), 1);
        for (i = 0; i < self->effectFileCount; i++) {
            if (self->effectFiles[i * 3] != NULL) {
                bph = File_GetData(self->effectFiles[i * 3]);
                bphSize = File_GetSize(self->effectFiles[i * 3]);
                bpc = File_GetData(self->effectFiles[i * 3 + 1]);
                bpcSize = File_GetSize(self->effectFiles[i * 3 + 1]);
                void *tpl = File_GetData(self->effectFiles[i * 3 + 2]);

                self->effectHandles[i] = EffectManager_LoadFile(g_effectManager, bph, bphSize, bpc, bpcSize, tpl);
            }
        }
    }
}

/* Runs one frame of the opening demo. state: 0 wait for the archive, 1 wait for the movie text, 2 wait for
 * models and scenes, 3 wait for the music, 4 playing, 5 finished. */
void COpening_Exec(Opening *self) {
    if (self->state == 0) {
        s32 isReady = 1;

        /* files are then taken from this archive */
        if (self->archive != NULL) {
            if (File_IsLoaded(self->archive)) {
                FileManager_AddArchive(g_fileManager, File_GetData(self->archive));
            } else {
                isReady = 0;
            }
        }
        if (isReady) {
            void *file;
            file = operator_new(0x10C, 1);

            if (file != NULL) {
                /* the movie text describes all cuts of the demo */
                file = File_ctor(file, lbl_80259000 + 0x16, 1);
            }
            self->movieText = file;
            self->state = 1;
        }
    } else if (self->state == 1) {
        if (!IsTextLoading(self)) {
            /* read the cuts, then load the files they name */
            COpening_ParseMovieText(self);
            COpening_LoadFiles(self);
            self->state = 2;
        }
    } else if (self->state == 2) {
        if (!COpening_IsLoading(self)) {
            /* get the music ready, so that it can start together with the picture */
            SoundManager_Prepare(gSoundManager, 0, &self->bgmHandle, 0, 0);
            LoadEffectFiles(self);
            self->state = 3;
        }
    } else if (self->state == 3) {
        s32 status = SoundManager_GetStatus(gSoundManager, &self->bgmHandle);

        /* 2 = music is ready, 0 = there is no music */
        if (status == 2 || status == 0) {
            /* hide the loading picture and begin with the first cut */
            CNowLoadingTask_Hide(*(void **)((u8 *)gGameData + 0x7B30));
            COpening_SetupCut(self, 0);
            COpening_SetupScene(self, 0);
            self->state = 4;
            if (status == 2) {
                SoundManager_StartPrepared(gSoundManager, &self->bgmHandle, lbl_803B2FA8, 1.0f);
            }
            /* white background */
            CLwGraphics_SetClearColor(g_graphics, 255, 255, 255);
            g_system->unk11 = 1;
            COpening_UpdateCut(self);
        }
    } else {
        COpening_UpdateCut(self);
    }
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw on
