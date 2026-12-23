/* game/race2/story_script_bg__8009E6DC.c: CScriptBgSolid_OnInit. Belongs to game/race2/story_script_bg.c, kept apart because its declarations differ from its neighbours'. */
/* 8009E6DC size 0xC4 proven: CScriptBgSolid vtable+08; two evbg_v anims */
#include "wb/race2.h"

void *operator_new(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
typedef struct AnmNames { const char *name[2]; } AnmNames;
extern const AnmNames lbl_803B35C8; /* "evbg_v" twice */
Anm *Anm_ctorName(Anm *self, void *res, void *model, s32 kind, const char *name, s32 loop);

/* Called once after the hologram background was created. Loads its two animations: texture movement (kind 4)
 * and colours (kind 2). */
s32 CScriptBgSolid_OnInit(CScriptBgSolid *self) {
    s32 i;

    self->anm = NULL;
    self->hasAnm = 1;
    memset(self->anmV, 0, sizeof(self->anmV));
    {
        s32 kinds[2] = {4, 2};
        AnmNames names = lbl_803B35C8;
        for (i = 0; i < 2; i++) {
            Anm *anm = operator_new(sizeof(Anm), 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model, kinds[i], names.name[i], 1);
            }
            self->anmV[i] = anm;
        }
    }
    return 1;
}
