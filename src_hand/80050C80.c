s32 HitGroup_CheckRay(HitGroup *self, HitRay *ray, s32 a);

/* Tests a ray against the course. The hit is stored in ray; the return value says whether something was hit. */
s32 Stage_CheckHit(Stage *self, HitRay *ray) {
    return HitGroup_CheckRay(self->hitGroup, ray, 0);
}
