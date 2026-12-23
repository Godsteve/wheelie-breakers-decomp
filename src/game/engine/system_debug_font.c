/* game/engine/system_debug_font.c  0x80017330-0x80017464. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void DebugFont_Create(void);
void DebugFont_Init(DebugFont *self);
File *File_ctor(File *self, char *path, s8 priority);
void OSInitMutex(void *mutex);
extern s32 g_debugFont;
extern u8 g_debugFontMutex[];
extern char lbl_802434F8[];
void *memset(void *dst, s32 value, u32 size);
void *nw4r_ut_ResFont_ctor(void *self);
void *nw4r_ut_TextWriterBase_ctor(void *self);
s32 operator_new(s32 arg0, s32 arg1);

/* 80017330 size 0x58 proven: allocates singleton 803B1EA0, 0x2281C bytes */
void DebugFont_Create(void) {
    s32 temp_r3;

    if ((s32) g_debugFont == 0) {
        temp_r3 = operator_new(0x2281C, 0);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s8 *, 0x22804) = 1;
            M2C_FIELD(temp_r3, s32 *, 0) = 0;
        }
        g_debugFont = temp_r3;
    }
}

/* 80017388 size 0xDC proven: loads /DebugFont/font.brfnt */
#define operator_new ((void * (*)(u32 size, s32 heap))operator_new)
/* Sets up the debug text: empties the line list, asks for the font file and creates the font and the text
 * writer. The font can be used only after ready is set, once the file has been loaded. */
void DebugFont_Init(DebugFont *self) {
    void *object;

    self->count = 0;
    memset(self->entries, 0, sizeof(self->entries));
    object = operator_new(sizeof(File), 0);
    if (object != NULL) {
        object = File_ctor(object, lbl_802434F8, 1);
    }
    self->file = object;
    object = operator_new(0x1C, 0);
    if (object != NULL) {
        object = nw4r_ut_ResFont_ctor(object);
    }
    self->font = object;
    object = operator_new(0x64, 0);
    if (object != NULL) {
        object = nw4r_ut_TextWriterBase_ctor(object);
    }
    self->textWriter = object;
    self->ready = 0;
    OSInitMutex(g_debugFontMutex);
}
#undef operator_new
