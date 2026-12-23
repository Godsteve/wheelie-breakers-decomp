/* game/race1/race_stage_hit__800681AC.c: StageHit_Init. Belongs to game/race1/race_stage_hit.c, kept apart because its declarations differ from its neighbours'. */
/* 800681AC size 0xF8 proven: relocates the HIT file: 0x28 header, vertices 0x1C, strips 8, boxes 0x40 */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *HitNode_ctor(HitNode *self);
void *HitNode_dtor(HitNode *self, s32 mode);
void HitNode_Init(HitNode *self, HitBox *box, HitStrip *strips, HitVertex *vertices);
void HitNode_LinkChildren(HitNode *self, HitNode *nodes);

static inline HitNode *NewHitNodes(u32 count) {
    return __construct_new_array(operator_new_array(count * sizeof(HitNode) + 0x10, 1), HitNode_ctor, HitNode_dtor, sizeof(HitNode), count);
}

/* Sets up the course collision from a loaded HIT file: finds the three tables in the file and builds the box
 * tree. */
void StageHit_Init(StageHit *self, HitHeader *file) {
    u8 *data;
    s32 i;

    self->file = file;
    self->header = file;
    /* After the header come vertices, triangle strips and boxes, one after the other. */
    data = (u8 *)(file + 1);
    self->vertices = (HitVertex *)data;
    data += file->vertexCount * sizeof(HitVertex);
    self->strips = (HitStrip *)data;
    data += file->stripCount * sizeof(HitStrip);
    self->boxes = (HitBox *)data;
    self->nodes = NewHitNodes(file->boxCount);
    for (i = 0; i < self->header->boxCount; i++) {
        /* Give each node its box, then connect it with its child nodes. */
        HitNode_Init(&self->nodes[i], &self->boxes[i], self->strips, self->vertices);
        HitNode_LinkChildren(&self->nodes[i], self->nodes);
    }
}
