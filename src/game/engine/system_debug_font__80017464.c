/* game/engine/system_debug_font__80017464.c: DebugFont_Printf. Belongs to game/engine/system_debug_font.c, kept apart because its declarations differ from its neighbours'. */
/* 80017464 size 0x198 proven: vsnprintf into a 0x100 byte entry of the 512 entry queue */
#include "wb/engine.h"

#include "wb/sdk.h"
typedef struct DebugLine { /* 0x114 */ f32 x; f32 y; f32 z; f32 scale; u32 color; char text[0x100]; } DebugLine;
typedef struct DebugFontData {
    /* 0x00000 */ s32 lineCount;
    /* 0x00004 */ DebugLine lines[512];
    /* 0x22804 */ u8 ready;
    /* 0x22805 */ u8 unk22805[0xF];
    /* 0x22814 */ u8 enabled;
} DebugFontData;
typedef struct { char gpr; char fpr; char reserved[2]; char *input_arg_area; char *reg_save_area; } VaList[1];
extern OSMutex g_debugFontMutex;
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
int vsprintf(char *dst, const char *format, VaList args);
void *memcpy(void *dst, const void *src, u32 size);

/* Adds one formatted line of debug text at position x, y. It is only stored here (at most 512 lines) and drawn
 * later. */
void DebugFont_Printf(DebugFontData *self, u32 color, f32 x, f32 y, const char *format, ...) {
    char text[0x100];
    VaList args;

    if (self->ready && self->enabled && self->lineCount < 512) {
        /* The list is locked, so other threads can print too. */
        OSLockMutex(&g_debugFontMutex);
        __builtin_va_info(&args);
        vsprintf(text, format, args);
        self->lines[self->lineCount].x = x;
        self->lines[self->lineCount].y = y;
        self->lines[self->lineCount].z = 0.0f;
        self->lines[self->lineCount].scale = 1.0f;
        self->lines[self->lineCount].color = color;
        memcpy(self->lines[self->lineCount].text, text, 0x100);
        self->lineCount++;
        OSUnlockMutex(&g_debugFontMutex);
    }
}
