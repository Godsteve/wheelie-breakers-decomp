/* lib/libs/middleware_particle_bpc_effect_part2.c  0x801C23B8-0x801C2600. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801C23B8 size 0x248 likely: sorts by depth when flag 0x40000 set */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

s32 BpcDevice_GetMatrix(BpcViewSlot *view, s32 which, BpcMtx44 out);
u32 PSMTXInverse(const BpcMtx34 src, BpcMtx34 inverse);
void PSVECSubtract(const BpcVec3 *a, const BpcVec3 *b, BpcVec3 *out);
f32 PSVECSquareMag(const BpcVec3 *v);

typedef void (*BpcDrawFunc)(BpcViewSlot *view, BpcNode *self, BpcTexture **textures, u32 slot, const BpcVec4 *scale);
extern const BpcDrawFunc lbl_803B5EB8[2]; /* by node type */

#define HAS_ALPHA(def) (((def)->flags & BPC_DEF_ALPHA) != 0)

static inline f32 BpcNode_GetDepth(const BpcNode *self) {
    return self->u.particle.depth;
}

/* at the same depth the opaque ones come first */
static inline s32 BpcNode_IsNearer(const BpcNode *a, const BpcNode *b) {
    const BpcNodeDef *defA = a->def;
    const BpcNodeDef *defB = b->def;

    return a->u.particle.depth == BpcNode_GetDepth(b) ? HAS_ALPHA(defA) < HAS_ALPHA(defB) : a->u.particle.depth <= BpcNode_GetDepth(b);
}

static inline s32 BpcNode_IsLater(const BpcNode *a, const BpcNode *b) {
    const BpcNodeDef *defA = a->def;
    const BpcNodeDef *defB = b->def;

    if (defA->priority == defB->priority) {
        return HAS_ALPHA(defA) < HAS_ALPHA(defB);
    }
    return defA->priority >= defB->priority;
}

static inline void BpcNode_Swap(BpcNode **a, BpcNode **b) {
    BpcNode *node = *a;

    *a = *b;
    *b = node;
}

/* insertion sort, the farthest particle first */
static inline void BpcEffect_SortByDepth(BpcNode *self, s32 count) {
    s32 i;
    s32 j;

    for (i = 1; i < count; i++) {
        for (j = i - 1; j >= 0; j--) {
            if (!BpcNode_IsNearer(self->u.group.drawList[j], self->u.group.drawList[j + 1])) {
                break;
            }
            BpcNode_Swap(&self->u.group.drawList[j], &self->u.group.drawList[j + 1]);
        }
    }
}

static inline void BpcEffect_SortByPriority(BpcNode *self, s32 count) {
    s32 i;
    s32 j;

    for (i = 1; i < count; i++) {
        for (j = i - 1; j >= 0; j--) {
            if (!BpcNode_IsLater(self->u.group.drawList[j], self->u.group.drawList[j + 1])) {
                break;
            }
            BpcNode_Swap(&self->u.group.drawList[j], &self->u.group.drawList[j + 1]);
        }
    }
}

/* the depth is the squared distance to the camera */
static inline void BpcEffect_MeasureDepth(BpcViewSlot *view, BpcNode *self, u32 count) {
    BpcMtx44 cameraMtx;
    BpcVec3 way;
    u32 i;

    BpcDevice_GetMatrix(view, 1, cameraMtx);
    PSMTXInverse(*(BpcMtx34 *) &cameraMtx, *(BpcMtx34 *) &cameraMtx);
    for (i = 0; i < count; i++) {
        PSVECSubtract((BpcVec3 *) &cameraMtx[3], (BpcVec3 *) &self->u.group.drawList[i]->worldMtx[3], &way);
        self->u.group.drawList[i]->u.particle.depth = PSVECSquareMag(&way);
    }
    BpcEffect_SortByDepth(self, count);
}

/* Draws all particles of an effect that the last update collected. They are first sorted by distance to the
 * camera, by their priority, or not at all, as the flags of the effect say. */
void BpcEffect_Draw(BpcViewSlot *view, BpcNode *self, BpcTexture **textures, u32 slot) {
    u32 flags = self->def->flags;
    u32 count;
    u32 i;

    if (flags & BPC_DEF_SORT_DEPTH) {
        BpcEffect_MeasureDepth(view, self, self->u.group.drawCount);
    } else if (!(flags & BPC_DEF_NO_SORT)) {
        BpcEffect_SortByPriority(self, self->u.group.drawCount);
    }
    /* each type of node has its own draw function */
    count = self->u.group.drawCount;
    for (i = 0; i < count; i++) {
        lbl_803B5EB8[self->u.group.drawList[i]->type](view, self->u.group.drawList[i], textures, slot,
                                                       &self->u.group.drawScale);
    }
}
#pragma pop
