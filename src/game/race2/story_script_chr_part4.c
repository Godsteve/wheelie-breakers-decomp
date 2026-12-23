/* game/race2/story_script_chr_part4.c  0x8009F5EC-0x8009F618. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

f32 CScriptChr_GetMoveRatio(CScriptChr *self);
void CScriptChr_SetPlace(CScriptChr *self, s32 arg1, s8 arg2);
void CScriptObjBase_SetPos(s32 arg0);

/* 8009F5EC size 0x1C proven: +38 while moving, else 0 */
f32 CScriptChr_GetMoveRatio(CScriptChr *self) {
    if ((u8) self->moving == 1) {
        return self->moveRatio;
    }
    return 0.0f;
}

/* 8009F608 size 0x10 proven: sets position at once and slot +3C */
void CScriptChr_SetPlace(CScriptChr *self, s32 arg1, s8 arg2) {
    self->place = (u8) arg2;
    self->moving = 0;
    CScriptObjBase_SetPos((s32) self);
}
