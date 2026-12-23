/* game/race1/race_debug_camera_part2.c  0x80066284-0x800665F8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void DebugCameraMove_Update(f32 *arg0);
s32 DebugCameraMove_dtor(s32 arg0, s32 arg1);
s32 DebugMenu_Update(void *arg0);
s32 DebugMenu_UpdateMenu(void *arg0);
void *DebugMenu_dtor(void *arg0, s32 arg1);
s32 Pad_IsTrigRaw(s32 arg0, s32 arg1, u16 arg2);
void __dl__FPv(s32 arg0);
extern s32 g_padManager;

/* 80066284 size 0x6C proven: object that draws the strings DEBUG_MENU / DEBUG_CAMERA */
void *DebugMenu_dtor(void *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        if (temp_r3 != 0) {
            DebugCameraMove_dtor(temp_r3, 1);
            M2C_FIELD(arg0, s32 *, 0xC) = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800662F0 size 0x88 proven: selects camera or menu mode */
s32 DebugMenu_Update(void *arg0) {
    s32 temp_r0;
    s32 var_r31;

    var_r31 = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 0:
        var_r31 = DebugMenu_UpdateMenu(arg0);
        break;
    case 1:
        DebugCameraMove_Update(M2C_FIELD(arg0, f32 **, 0xC));
        if (Pad_IsTrigRaw(g_padManager, 0, 0x10U) != 0) {
            M2C_FIELD(arg0, s32 *, 0) = 0;
        }
        break;
    }
    return var_r31;
}

/* 80066378 size 0x280 proven: prints Continue, DebugCamera, Replay, FOV, CAM_Y ... table 80268350 */
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on

typedef struct DebugFont DebugFont;
typedef struct SceneManager SceneManager;
typedef struct SceneLayer SceneLayer;
typedef struct DebugMenuRace {
    u8 unk0[0x30];
    void *camera; /* 0x30 RaceCamera */
} DebugMenuRace;
typedef struct DebugMenu {
    s32 page; /* 0x0 0 menu */
    s32 cursor; /* 0x4 */
    u8 unk8[0x8];
    DebugMenuRace *race; /* 0x10 RaceManager */
    u8 areaInfo; /* 0x14 */
    u8 unk15[0x3];
    s32 outputMem; /* 0x18 */
} DebugMenu;

extern DebugFont *g_debugFont;
extern SceneManager *g_sceneManager;
extern const char *sDebugMenuTitles[];
extern char *sDebugMenuLabels[];

void DebugFont_Printf(DebugFont *font, u32 color, f32 x, f32 y, const char *format, ...);
s32 sprintf(char *out, const char *format, ...);
char *strcpy(char *out, const char *text);
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
f32 SceneLayer_GetFovy(SceneLayer *self);
f32 RaceCamera_GetBehindHeight(void *self);
f32 RaceCamera_GetBehindDistance(void *self);
f32 RaceCamera_GetBehindPitch(void *self);

#define GetLabel(line) sDebugMenuLabels[line]

/* the lines of the debug menu, the chosen one in green */
void DebugMenu_Draw(DebugMenu *self) {
    char text[256];
    s32 i;

    if (self->page != 0) {
        return;
    }
    DebugFont_Printf(g_debugFont, 0xFFFFFFFF, 0.0f, 2.0f, sDebugMenuTitles[self->page]);
    if (self->page != 0) {
        return;
    }
    for (i = 0; *(s32 *)&sDebugMenuLabels[i] != 0; i++) {
        switch (i) {
        case 3:
            sprintf(text, GetLabel(i), (s32)SceneLayer_GetFovy(SceneManager_GetLayer(g_sceneManager, 10)));
            break;
        case 4:
            sprintf(text, GetLabel(i), RaceCamera_GetBehindHeight(self->race->camera));
            break;
        case 5:
            sprintf(text, GetLabel(i), RaceCamera_GetBehindDistance(self->race->camera));
            break;
        case 6:
            sprintf(text, GetLabel(i), 180.0f * RaceCamera_GetBehindPitch(self->race->camera) / 3.1415927f);
            break;
        case 7:
            if (self->areaInfo) {
                sprintf(text, GetLabel(i), "On");
            } else {
                sprintf(text, GetLabel(i), "Off");
            }
            break;
        case 8:
            sprintf(text, GetLabel(i), self->outputMem + 1);
            break;
        default:
            strcpy(text, GetLabel(i));
            break;
        }
        if (i == self->cursor) {
            f32 y = i + 4;
            DebugFont_Printf(g_debugFont, 0xFF00FF, 2.0f, y, text);
        } else {
            f32 y = i + 4;
            DebugFont_Printf(g_debugFont, 0xFFFFFFFF, 2.0f, y, text);
        }
    }
}
#pragma pop
