/* game/race2/story_script_bg_part3.c  0x8009E634-0x8009E64C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void Anm_Restart(Anm *self);
void CScriptBg_RestartAnm(CScriptBg *self);

/* 8009E634 size 0x18 proven: tail-calls Anm_Restart when +1B set */
void CScriptBg_RestartAnm(CScriptBg *self) {
    if ((s32) self->hasAnm != 0) {
        Anm_Restart(self->anm);
    }
}
