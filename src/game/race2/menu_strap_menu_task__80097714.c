/* game/race2/menu_strap_menu_task__80097714.c: StrapFiles_Load. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80097714 size 0x148 proven: paths from 80253EA8 by language and aspect */
#include "wb/race2.h"

void *operator_new(u32 size, s32 heap);
extern void *g_graphics;
/* one path per language: English, French, Spanish */
static const char sStrapPaths[3][0x40] = {"/Menu/StrapA.brres", "/Menu/StrapA_FRE.brres", "/Menu/StrapA_SPA.brres"};
static const char sStrapPaths2[3][0x40] = {"/Menu/StrapB.brres", "/Menu/StrapB_FRE.brres", "/Menu/StrapB_SPA.brres"};
static const char sStrapWidePaths[3][0x40] = {"/Menu/StrapA16.brres", "/Menu/StrapA16_FRE.brres", "/Menu/StrapA16_SPA.brres"};
static const char sStrapWidePaths2[3][0x40] = {"/Menu/StrapB16.brres", "/Menu/StrapB16_FRE.brres", "/Menu/StrapB16_SPA.brres"};
u8 SCGetLanguage(void);
void *File_ctor(void *self, const char *path, s8 heap);

/* Starts loading the two pictures of the wrist strap screen in the language of the console. Does nothing if
 * that has already been done. */
void StrapFiles_Load(StrapFiles *self) {
    if (self->file[0] == NULL) {
        s32 language = 0;
        void *file;

        /* System language 4 = Spanish, 3 = French; everything else gets English. */
        switch (SCGetLanguage()) {
        case 4:
            language = 2;
            break;
        case 3:
            language = 1;
            break;
        }
        /* There are separate pictures for the normal (0) and the wide screen. */
        if (M2C_FIELD(g_graphics, u8 *, 0x18) == 0) {
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctor(file, sStrapPaths[language], 1);
            }
            self->file[0] = file;
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctor(file, sStrapPaths2[language], 1);
            }
            self->file[1] = file;
        } else {
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctor(file, sStrapWidePaths[language], 1);
            }
            self->file[0] = file;
            file = operator_new(0x10C, 1);
            if (file != NULL) {
                file = File_ctor(file, sStrapWidePaths2[language], 1);
            }
            self->file[1] = file;
        }
        self->state = 1;
    }
}
