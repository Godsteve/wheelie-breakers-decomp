/* game/race2/story_script_chr__8009EC84.c: CScriptChr_UpdateMove. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009EC84 size 0xF8 proven: counts frames, interpolates position */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct ScriptChrMove {
    u8 unk0[0x18];
    u8 isMoving; /* 0x18 */
    u8 unk19[3];
    VEC3 distance; /* 0x1C */
    VEC3 from; /* 0x28 */
    u8 frames; /* 0x34 */
    u8 frame; /* 0x35 */
    u8 unk36[2];
    f32 ratio; /* 0x38 */
};
void CScriptObjBase_SetPos(void *self, const VEC3 *pos);
/* Moves the character one frame along the straight line set by CScriptChr_StartMove. */
void CScriptChr_UpdateMove(ScriptChrMove *self) {
    switch (self->isMoving) {
    case 1: {
        VEC3 pos;
        self->frame++;
        /* Arrived: this is the last step. */
        if (self->frame >= self->frames) {
            self->frame = self->frames;
            self->isMoving = 0;
        }
        /* Part of the way done, 0 to 1. */
        f32 ratio = (f32)self->frame / (f32)self->frames;
        self->ratio = ratio;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        pos = self->distance * ratio;
        pos += self->from;
        CScriptObjBase_SetPos(self, &pos);
        break;
    }
    case 0:
        break;
    }
}
}
#pragma cplusplus reset
