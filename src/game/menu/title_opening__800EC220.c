/* game/menu/title_opening__800EC220.c: COpening_ParseMovieText. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EC220 size 0x590 proven: array of cut records (0x1920 each, 40) filled from text keys */
#include "wb/menu.h"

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
void *COpeningCut_ctor(void *self);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *memset(void *dst, s32 value, u32 size);
char *COpening_ParseLine(char *line, char *key, char *value);
s32 atoi(const char *text);
int sscanf(const char *text, const char *format, ...);
s32 strcmp(const char *a, const char *b);
s32 stricmp(const char *a, const char *b);
s32 strncasecmp(const char *a, const char *b, u32 count);
extern const char lbl_80259000[]; /* the texts of the opening files */

/* Reads the movie text of the opening demo. Each line is "key: value"; the lines after a CutNo line describe
 * that cut: camera, models, animations, effects, sky and cross-fade. Many keys end with a number, which is the
 * place in the list. */
void COpening_ParseMovieText(Opening *self) {
    char key[256];
    char value[256];
    char *text;
    char *end;
    char *line;
    s32 cutNo;
    s32 i;

    /* room for 40 cuts; -1 = no capture and no cross-fade */
    self->cuts = __construct_new_array(operator_new_array(40 * sizeof(OpeningCut) + 0x10, 1), COpeningCut_ctor, NULL,
                                       sizeof(OpeningCut), 40);
    memset(self->cuts, 0, 40 * sizeof(OpeningCut));
    for (i = 0; i < 40; i++) {
        self->cuts[i].captureFrame = -1;
        self->cuts[i].crossFadeEnd = -1;
    }
    text = File_GetData(self->movieText);
    end = text + File_GetSize(self->movieText);
    /* go through the text letter by letter; line is the start of the current line */
    line = text;
    self->cutCount = 0;
    cutNo = 0;
    while (text < end) {
        /* end of a line: split it into key and value */
        if (*text == '\n' || *text == '\r' || *text == '\0') {
            s32 isLast = 0;
            char *name;

            /* end of the text: handle this line, then stop */
            if (*text == '\0') {
                isLast = 1;
            }
            *text = '\0';
            /* name points to the value inside the text itself, so it stays valid */
            name = COpening_ParseLine(line, key, value);
            line = text;
            line++;
            /* compare with all known keys */
            if (stricmp(key, lbl_80259000 + 0x3B) == 0) { /* CutNo */
                cutNo = atoi(value);
                self->cuts[cutNo].cutNo = cutNo;
                self->cutCount++;
            } else if (stricmp(key, lbl_80259000 + 0x41) == 0) { /* CutEnd */
                self->cuts[cutNo].lastFrame = atoi(value);
            } else if (stricmp(key, lbl_80259000 + 0x48) == 0) { /* UseCam */
                self->cuts[cutNo].cameraName = name;
            } else if (strncasecmp(key, lbl_80259000 + 0x4F, 8) == 0) { /* UseModel<n> */
                s32 index = atoi(&key[8]);

                self->cuts[cutNo].modelNames[index] = name;
            } else if (strncasecmp(key, lbl_80259000 + 0x58, 7) == 0) { /* UseAnim<n> */
                s32 index = atoi(&key[7]);

                self->cuts[cutNo].animNames[index] = name;
            } else if (strncasecmp(key, lbl_80259000 + 0x60, 10) == 0) { /* UseEffData<n> */
                s32 index = atoi(&key[10]);

                self->cuts[cutNo].effectNames[index] = name;
            } else if (strncasecmp(key, lbl_80259000 + 0x6B, 8) == 0) { /* SetModel<n> */
                s32 index = atoi(&key[8]);

                self->cuts[cutNo].effectModels[index] = name;
            } else if (strncasecmp(key, lbl_80259000 + 0x74, 6) == 0) { /* RefPos<n> */
                s32 index = atoi(&key[6]);

                self->cuts[cutNo].effectNodes[index] = name;
            } else if (strncasecmp(key, lbl_80259000 + 0x7B, 6) == 0) { /* OffSet<n>: (x, y, z) */
                Vec3f offset;
                s32 index = atoi(&key[6]);
                Vec3f *out = &self->cuts[cutNo].effectOffset[index];

                sscanf(value, lbl_80259000 + 0x82, &offset.x, &offset.y, &offset.z);
                out->x = offset.x;
                out->y = offset.y;
                out->z = offset.z;
            } else if (strncasecmp(key, lbl_80259000 + 0x8F, 6) == 0) { /* Rotate<n>: (x, y, z) */
                Vec3f rotate;
                s32 index = atoi(&key[6]);
                Vec3f *out = &self->cuts[cutNo].effectRotate[index];

                sscanf(value, lbl_80259000 + 0x82, &rotate.x, &rotate.y, &rotate.z);
                out->x = rotate.x;
                out->y = rotate.y;
                out->z = rotate.z;
            } else if (strncasecmp(key, lbl_80259000 + 0x96, 6) == 0) { /* StartF<n> */
                s32 index = atoi(&key[6]);

                self->cuts[cutNo].effectStart[index] = atoi(value);
            } else if (stricmp(key, lbl_80259000 + 0x9D) == 0) { /* CaptureF */
                self->cuts[cutNo].captureFrame = atoi(value);
            } else if (stricmp(key, lbl_80259000 + 0xA6) == 0) { /* CrossFadeF: (start, end) */
                s32 last;
                s32 start;

                sscanf(value, lbl_80259000 + 0xB1, &start, &last);
                self->cuts[cutNo].crossFadeStart = start;
                self->cuts[cutNo].crossFadeEnd = last;
            } else if (strcmp(key, lbl_80259000 + 0xBA) == 0) { /* UseSky */
                self->cuts[cutNo].skyName = name;
            } else if (stricmp(key, lbl_80259000 + 0xC1) == 0) { /* EndData */
                break;
            }
            if (isLast) {
                break;
            }
        }
        text++;
    }
}
#pragma use_lmw_stmw on
