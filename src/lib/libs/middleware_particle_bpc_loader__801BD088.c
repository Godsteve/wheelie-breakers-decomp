/* lib/libs/middleware_particle_bpc_loader__801BD088.c: Bph_Parse. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BD088 size 0x2F0 likely: texture and pattern list */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"
extern const char lbl_802624F8[]; /* strings of this file */
s32 Bph_CheckVersion(const char *line); /* 0 version, 1 curves, 2 texture, 3 z buffer, 4 frame rate, 5 empty line */

#define BPH_FORMAT_FPS (lbl_802624F8 + 0x66) /* "FPS = %d" */
#define BPH_FORMAT_Z_BUFFER (lbl_802624F8 + 0x55) /* "PUSH_Z_BUFF = %d" */
#define BPH_FORMAT_TEX (lbl_802624F8 + 0x4C) /* "TEX = %s" */
#define BPH_TEXT_SPACE (lbl_802624F8 + 0x4A) /* " " */
#define BPH_FORMAT_BPC (lbl_802624F8 + 0x41) /* "BPC = %s" */
#define BPH_TEXT_VERSION (lbl_802624F8 + 0x3C) /* "Ver." */
#define BPH_FORMAT_VERSION (lbl_802624F8 + 0x2A) /* "bph [%s %d.%d.%d]" */

s32 sscanf(const char *text, const char *format, ...);
char *strncpy(char *dest, const char *src, u32 size);
char *strcpy(char *dest, const char *src);
char *strstr(const char *text, const char *part);
s32 strcmp(const char *a, const char *b);
void *memset(void *dest, s32 value, u32 size);

/* what Bph_Parse reads from the .bph text file */
typedef struct BphContext {
    char path[0x200]; /* 0x0000 */
    char textureNames[64][0x200]; /* 0x0200 */
    s32 textureCount; /* 0x8200 */
    s32 zBuffer; /* 0x8204, PUSH_Z_BUFF */
    s32 rootCurveFormat; /* 0x8208 */
    s32 ticksPerFrame; /* 0x820C */
} BphContext;

/* Reads a .bph text file, which names the effect file, its textures and some settings, and stores the result in
 * context. Returns 1 for success, 0 when a line is not valid. text is the file, size its length. */
s32 Bph_Parse(const char *text, u32 size, BphContext *context) {
    char line[0x200] = {0};
    const char *start;
    u32 lineStart;
    u32 length;
    s32 ok;
    u32 i;

    /* start values; 200 ticks are one frame at 30 frames per second */
    context->textureCount = 0;
    context->ticksPerFrame = 200;
    ok = 1;
    start = text;
    lineStart = 0;
    for (i = 0; i < size; i++) {
        text++;
        /* a whole line has been found */
        if (*text == '\n') {
            length = i - lineStart;
            strncpy(line, start, length);
            switch (Bph_CheckVersion(line)) {
            case 0: {
                s32 version[3] = {0, 0, 0};
                char name[0x200] = {0};

                /* version line: the word must be "Ver.", the three numbers are not checked */
                sscanf(line, BPH_FORMAT_VERSION, name, &version[0], &version[1], &version[2]);
                ok = strcmp(name, BPH_TEXT_VERSION) == 0;
                break;
            }
            case 1: {
                char name[0x200] = {0};

                /* name of the effect file; spaces are not allowed */
                sscanf(line, BPH_FORMAT_BPC, name);
                if (strstr(name, BPH_TEXT_SPACE) != NULL) {
                    ok = 0;
                } else {
                    strcpy(context->path, name);
                    ok = 1;
                }
                break;
            }
            case 2: {
                char name[0x200] = {0};

                /* name of the next texture; spaces are not allowed */
                sscanf(line, BPH_FORMAT_TEX, name);
                if (strstr(name, BPH_TEXT_SPACE) != NULL) {
                    ok = 0;
                } else {
                    strcpy(context->textureNames[context->textureCount], name);
                    context->textureCount++;
                    ok = 1;
                }
                break;
            }
            case 3: {
                s32 zBuffer = 0;

                sscanf(line, BPH_FORMAT_Z_BUFFER, &zBuffer);
                context->zBuffer = zBuffer;
                ok = 1;
                break;
            }
            case 4: {
                s32 framesPerSecond = 0;

                sscanf(line, BPH_FORMAT_FPS, &framesPerSecond);
                /* a second has 6000 ticks, divided by the frame rate; other rates count as 30 */
                context->ticksPerFrame = framesPerSecond;
                switch (context->ticksPerFrame) {
                case 30:
                    context->ticksPerFrame = 200;
                    break;
                case 60:
                    context->ticksPerFrame = 100;
                    break;
                case 25:
                    context->ticksPerFrame = 240;
                    break;
                case 50:
                    context->ticksPerFrame = 120;
                    break;
                default:
                    context->ticksPerFrame = 200;
                    break;
                }
                ok = 1;
                break;
            }
            case 5:
                break;
            }
            if (!ok) {
                return 0;
            }
            /* go on with the next line */
            memset(line, 0, length);
            lineStart = i + 1;
            start = text + 1;
        }
    }
    return 1;
}
