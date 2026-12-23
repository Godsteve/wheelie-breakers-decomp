/* game/race1/race_stage_hit_part3.c  0x80068728-0x80068AAC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 HitGroup_CheckRay(HitGroup *self, void *arg1, s32 arg2);
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, HitRay *rays);
s32 HitNode_CheckRay(HitNode *self, RaceVec3 *start, RaceVec3 *end, u32 mask, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate, u32 *hitAttr);
void HitNode_Init(HitNode *self, HitBox *box, HitStrip *strips, HitVertex *vertices);
s32 HitNode_IntersectsSegment(HitNode *self, RaceVec3 *start, RaceVec3 *end);
void HitNode_LinkChildren(HitNode *self, HitNode *nodes);
void HitNode_ctor(void);
s32 HitNode_dtor(HitNode *self, s32 arg1);
s32 Hit_IntersectTriangle(RaceVec3 *start, RaceVec3 *end, HitVertex *vertex, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate);
void __dl__FPv(s32 arg0);

/* 80068728 size 0x74 likely: runs HitGroup_CheckRay on an array of 0x48 byte rays | live: ran only where expected */
/* Tests several rays against all collision objects of the group and stores in each ray whether it hit
 * something. */
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, HitRay *rays) {
    s32 i;

    for (i = 0; i < rayCount; i++) {
        rays[i].hit = HitGroup_CheckRay(self, &rays[i], 0);
    }
}

/* 8006879C size 0x4 proven: empty element constructor for the node array */
void HitNode_ctor(void) {

}

/* 800687A0 size 0x40 proven: element destructor for the node array */
s32 HitNode_dtor(HitNode *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 800687E0 size 0x80 proven: centre and half size from the file box */
/* Prepares one node of the box tree: finds its triangle strips and turns the box corners into a centre and half
 * sizes. */
void HitNode_Init(HitNode *self, HitBox *box, HitStrip *strips, HitVertex *vertices) {
    self->box = box;
    self->strips = &strips[box->firstStrip];
    self->vertices = vertices;
    self->center.x = 0.5f * (box->max.x + box->min.x);
    self->center.y = 0.5f * (box->max.y + box->min.y);
    self->center.z = 0.5f * (box->max.z + box->min.z);
    self->half.x = box->max.x - self->center.x;
    self->half.y = box->max.y - self->center.y;
    self->half.z = box->max.z - self->center.z;
}

/* 80068860 size 0xD8 proven: turns eight child indices at box +0x20 into pointers */
/* Changes the 8 child numbers from the file into pointers. A negative number means there is no child. */
void HitNode_LinkChildren(HitNode *self, HitNode *nodes) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (self->box->child[i] >= 0) {
            self->child[i] = &nodes[self->box->child[i]];
        } else {
            self->child[i] = NULL;
        }
    }
}

/* 80068938 size 0x174 proven: recursive ray test through strips and eight children */
/* tests the triangles of this box, then the boxes inside it */
s32 HitNode_CheckRay(HitNode *self, RaceVec3 *start, RaceVec3 *end, u32 mask, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate, u32 *hitAttr) {
    HitStrip *strip;
    s32 hit;
    s32 i;
    HitVertex *vertex;
    s32 j;
    u32 attr;
    s32 k;

    if (!HitNode_IntersectsSegment(self, start, end)) {
        return 0;
    }
    strip = self->strips;
    hit = 0;
    for (i = 0; i < self->box->stripCount; strip++, i++) {
        vertex = &self->vertices[strip->firstVertex];
        for (j = 0; j < strip->vertexCount - 2; j++, vertex++) {
            if (!(vertex[1].attr & 0x40000000) && !(vertex[2].attr & 0x40000000)) {
                attr = vertex->attr;
                if (!(attr & 0x20000000) && !(attr & 0x10000000) && (attr & mask)) {
                    if (Hit_IntersectTriangle(start, end, vertex, hitPos, hitNormal, hitRate)) {
                        *hitAttr = attr;
                        hit = 1;
                        self->hitVertex = vertex;
                    }
                }
            }
        }
    }
    for (k = 0; k < 8; k++) {
        if (self->child[k] != NULL) {
            if (HitNode_CheckRay(self->child[k], start, end, mask, hitPos, hitNormal, hitRate, hitAttr)) {
                hit = 1;
                self->hitVertex = ((HitNode *)self->child[k])->hitVertex;
            }
        }
    }
    return hit;
}
