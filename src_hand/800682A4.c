#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Hit_IntersectTriangle(RaceVec3 *start, RaceVec3 *end, HitVertex *vertex, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate);
s32 HitNode_CheckRay(HitNode *self, RaceVec3 *start, RaceVec3 *end, u32 mask, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate, u32 *hitAttr);

static inline s32 StageHit_CheckTriangle(StageHit *self, HitRay *ray, HitVertex *vertex) {
    s32 result;
    u32 attr;

    if (vertex == NULL) {
        return 0;
    }
    result = 0;
    ray->hitRate = 1.0f;
    attr = vertex->attr;
    if (!(attr & 0x20000000) && !(attr & 0x10000000) && (attr & ray->mask)) {
        result = Hit_IntersectTriangle(&ray->start, &ray->end, vertex, &ray->hitPos, &ray->hitNormal, &ray->hitRate);
        if (result) {
            ray->hitAttr = attr;
            self->hitVertex = vertex;
        }
    }
    ray->hit = result;
    return result;
}

/* tries the triangle of the last frame first, then the whole box tree */
s32 StageHit_CheckRay(StageHit *self, HitRay *ray) {
    s32 hit = 0;
    HitVertex *vertex = ray->lastVertex;

    ray->hit = 0;
    if (vertex != NULL) {
        hit = StageHit_CheckTriangle(self, ray, vertex);
    }
    if (ray->hit == 0) {
        ray->lastVertex = NULL;
        ray->hitRate = 1.0f;
        hit = HitNode_CheckRay(self->nodes, &ray->start, &ray->end, ray->mask, &ray->hitPos, &ray->hitNormal, &ray->hitRate, &ray->hitAttr);
        ray->hit = hit;
        if (hit) {
            self->hitRate = ray->hitRate;
            ray->lastVertex = self->hitVertex = self->nodes->hitVertex;
        } else {
            self->hitRate = -1.0f;
        }
    }
    return hit;
}
