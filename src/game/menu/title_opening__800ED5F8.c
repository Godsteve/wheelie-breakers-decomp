/* game/menu/title_opening__800ED5F8.c: COpening_LoadFiles. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800ED5F8 size 0x484 proven: /OpDemo/Cut%02d.brres and character files */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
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

/* the three files of one effect */
typedef struct EffectFiles {
    /* 0x0 */ void *bph;
    /* 0x4 */ void *bpc;
    /* 0x8 */ void *tpl;
} EffectFiles;

typedef struct Opening {
    /* 0x0000 */ s32 state;
    /* 0x0004 */ void *archive;
    /* 0x0008 */ void *movieText;
    /* 0x000C */ void **modelFiles;
    /* 0x0010 */ void **cutFiles;
    /* 0x0014 */ EffectFiles *effectFiles;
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
extern void *g_sceneManager;
extern void *gSoundManager;
extern void *gGameData;

typedef struct SystemState {
    /* 0x00 */ u8 unk0[0x11];
    /* 0x11 */ u8 unk11;  /* set while the opening runs */
} SystemState;
extern SystemState *g_system;
int sprintf(char *dst, const char *format, ...);
s32 strcmp(const char *a, const char *b);
void *File_ctorPriority(void *self, const char *path, s32 heap, s32 priority);
extern const char lbl_80259000[]; /* the texts of the opening files */

static inline s32 FindName(const char **names, s32 count, const char *name) {
    s32 found = -1;

    for (s32 i = 0; i < count; i++) {
        if (strcmp(names[i], name) == 0) {
            found = i;
            break;
        }
    }
    return found;
}

static inline void *File_New(const char *path, s32 heap) {
    void *file = operator_new(0x10C, 1);

    if (file != NULL) {
        file = File_ctorPriority(file, path, heap, 1);
    }
    return file;
}

/* Starts loading all files that the cuts of the opening demo name: one scene file for each cut, every model and
 * sky file once, and three files for every effect. Each cut gets the numbers of its files. */
void COpening_LoadFiles(Opening *self) {
    void *file;
    OpeningCut *data;
    const char *names[100];
    char cutPath[256];
    char modelPath[256];
    char effectPath[256];

    /* one scene file for each cut */
    self->cutFiles = (void **)operator_new_array(self->cutCount * sizeof(void *), 1);
    for (s32 i = 0; i < self->cutCount; i++) {
        sprintf(cutPath, lbl_80259000 + 0xCD, i);
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, cutPath, 1, 1);
        }
        self->cutFiles[i] = file;
    }
    /* give every model file a number */
    s32 count = 0;
    for (s32 cut = 0; cut < self->cutCount; cut++) {
        for (s32 i = 0; i < 100; i++) {
            OpeningCut *data = &self->cuts[cut];
            const char *name = data->modelNames[i];

            if (name != NULL && name[0] != '\0') {
                s32 found = -1;

                for (s32 j = 0; j < count; j++) {
                    /* the same model can be used in several cuts; look whether it already has a number */
                    if (strcmp(names[j], name) == 0) {
                        found = j;
                        break;
                    }
                }
                if (found >= 0) {
                    data->modelFileNo[i] = found;
                } else {
                    data->modelFileNo[i] = count;
                    /* new file: next free number */
                    names[count++] = name;
                }
            }
        }
        data = &self->cuts[cut];
        /* the sky files are numbered together with the models */
        const char *name = data->skyName;
        if (name != NULL && name[0] != '\0') {
            s32 found = -1;

            for (s32 j = 0; j < count; j++) {
                if (strcmp(names[j], name) == 0) {
                    found = j;
                    break;
                }
            }
            if (found >= 0) {
                data->skyFileNo = found;
            } else {
                data->skyFileNo = count;
                names[count++] = name;
            }
        }
    }
    self->modelFileCount = count;
    self->modelFiles = (void **)operator_new_array(count * sizeof(void *), 1);
    for (s32 i = 0; i < self->modelFileCount; i++) {
        s32 heap = 1;

        /* the first model file goes to the other memory area */
        if (i == 0) {
            heap = 0;
        }
        sprintf(modelPath, lbl_80259000 + 0xE3, names[i]);
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, modelPath, heap, 1);
        }
        self->modelFiles[i] = file;
    }
    /* the same for the effects */
    count = 0;
    for (s32 cut = 0; cut < self->cutCount; cut++) {
        for (s32 i = 0; i < 100; i++) {
            /* -1 = no effect at this place */
            self->cuts[cut].effectFileNo[i] = -1;
            OpeningCut *data = &self->cuts[cut];
            const char *name = data->effectNames[i];
            if (name != NULL && name[0] != '\0') {
                s32 found = -1;

                for (s32 j = 0; j < count; j++) {
                    if (strcmp(names[j], name) == 0) {
                        found = j;
                        break;
                    }
                }
                if (found >= 0) {
                    data->effectFileNo[i] = found;
                } else {
                    data->effectFileNo[i] = count;
                    names[count++] = name;
                }
            }
        }
    }
    self->effectFileCount = count;
    if (count > 0) {
        self->effectFiles = (EffectFiles *)operator_new_array(count * 3 * sizeof(void *), 1);
        for (s32 i = 0; i < self->effectFileCount; i++) {
            /* an effect has three files: .bph, .bpc and the texture (.tpl) */
            sprintf(effectPath, lbl_80259000 + 0xF4, names[i], names[i]);
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctorPriority(file, effectPath, 1, 1);
            }
            self->effectFiles[i].bph = file;
            sprintf(effectPath, lbl_80259000 + 0x107, names[i], names[i]);
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctorPriority(file, effectPath, 1, 1);
            }
            self->effectFiles[i].bpc = file;
            sprintf(effectPath, lbl_80259000 + 0x11A, names[i], names[i]);
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctorPriority(file, effectPath, 1, 1);
            }
            self->effectFiles[i].tpl = file;
        }
    }
}
}
#pragma cplusplus reset
