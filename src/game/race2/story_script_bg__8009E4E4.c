/* game/race2/story_script_bg__8009E4E4.c: CScriptBg_OnInit. Belongs to game/race2/story_script_bg.c, kept apart because its declarations differ from its neighbours'. */
/* 8009E4E4 size 0x78 proven: CScriptBg vtable+08; loads evbg14 vis anim when flag set */
#include "wb/race2.h"

#pragma pool_strings on
Anm *Anm_ctorName(Anm *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void *operator_new(u32 size, s32 heap);

/* Called once after the background was created. Loads the animation "evbg14" if the background has one (kind 4
 * = texture movement). */
s32 CScriptBg_OnInit(CScriptBg *self) {
    self->hasAnm = 0;
    self->anm = NULL;
    if (self->useVisAnm != 0) {
        Anm *anm = operator_new(sizeof(Anm), 1);
        if (anm != NULL) {
            anm = Anm_ctorName(anm, self->res, self->model, 4, "evbg14", 1);
        }
        self->anm = anm;
    }
    return 1;
}
