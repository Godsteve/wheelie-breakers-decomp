s32 HitNode_IntersectsSegment(HitNode *self, RaceVec3 *start, RaceVec3 *end);
s32 Hit_IntersectTriangle(RaceVec3 *start, RaceVec3 *end, HitVertex *vertex, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate);
s32 HitNode_CheckRay(HitNode *self, RaceVec3 *start, RaceVec3 *end, u32 mask, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate, u32 *hitAttr);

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
