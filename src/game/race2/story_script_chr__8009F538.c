/* game/race2/story_script_chr__8009F538.c: CScriptChr_StartMove. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009F538 size 0xB4 proven: from, to, frames, slot */
#include "wb/race2.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#define WB_VEC3_REVERSED
#pragma inline_depth(8)

#include "wb/vec_r3e.h"
extern "C" {
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
struct ScriptChrMove {
    u8 unk0[0x18];
    u8 isMoving; /* 0x18 */
    u8 unk19[3];
    VEC3 distance; /* 0x1C */
    VEC3 from; /* 0x28 */
    u8 frames; /* 0x34 */
    u8 unk35[7];
    u8 slot; /* 0x3C */
};
void CScriptObjBase_SetPos(void *self, VEC3 *pos);
/* Starts to move the character from one point to another in the given number of frames. slot is the place where
 * it will then stand. */
void CScriptChr_StartMove(ScriptChrMove *self, VEC3 *from, VEC3 *to, u8 frames, u8 slot) {
    self->isMoving = 1;
    memset(&self->distance, 0, 0x20);
    self->frames = frames;
    self->distance = *to - *from;
    memcpy(&self->from, from, sizeof(VEC3));
    CScriptObjBase_SetPos(self, from);
    self->slot = slot;
}
}
#pragma cplusplus reset
