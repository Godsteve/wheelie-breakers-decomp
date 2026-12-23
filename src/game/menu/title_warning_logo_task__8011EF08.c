/* game/menu/title_warning_logo_task__8011EF08.c: CWarningLogoFile_Load. Belongs to game/menu/title_warning_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011EF08 size 0xA8 proven: /Error/E/controller4_3_E.brres or 16_9 */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *File_ctor(void *self, const char *path, s8 type);
void *File_ctorPriority(void *self, const char *path, u8 type, s8 priority);
extern u8 *g_graphics;
extern char lbl_8025E488[][0x40]; /* file names, one per language */
extern char lbl_8025E508[][0x40]; /* the same for wide screen */

typedef struct CWarningLogoFile {
    s32 loading;
    void *file;
} CWarningLogoFile;

/* Starts loading the picture that says that an extension controller is required; there is one file for normal screens and one for
 * widescreen. */
void CWarningLogoFile_Load(CWarningLogoFile *self) {
    void *file;

    if (self->file == NULL) {
        if (g_graphics[0x18] == 0) {
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctor(file, lbl_8025E488[1], 1);
            }
            self->file = file;
        } else {
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctor(file, lbl_8025E508[1], 1);
            }
            self->file = file;
        }
        self->loading = 1;
    }
}
