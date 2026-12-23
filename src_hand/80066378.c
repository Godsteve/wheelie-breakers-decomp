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
