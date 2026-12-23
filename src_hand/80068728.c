/* Tests several rays against all collision objects of the group and stores in each ray whether it hit
 * something. */
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, HitRay *rays) {
    s32 i;

    for (i = 0; i < rayCount; i++) {
        rays[i].hit = HitGroup_CheckRay(self, &rays[i], 0);
    }
}
