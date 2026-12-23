/* gives the collision points on one side of the bike an offset (the parameter velocity), the others none.
   isFront odd: the points with x above 0.1, otherwise those with x below -0.1 */
void BikeCollider_SetPointOffset(BikeCollider *self, RaceVec3 velocity, u8 isFront) {
    u32 i;
    BikeCollPoint *point;

    if (isFront & 1) {
        for (i = 0; i < self->pointCount; i++) {
            if (self->points[i].localPos.x > 0.1f) {
                self->points[i].velocity.x = velocity.x;
                self->points[i].velocity.y = velocity.y;
                self->points[i].velocity.z = velocity.z;
            } else {
                RaceVec3 zero;
                zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
                self->points[i].velocity.x = zero.x;
                self->points[i].velocity.y = zero.y;
                self->points[i].velocity.z = zero.z;
            }
        }
    } else {
        for (i = 0; i < self->pointCount; i++) {
            if (self->points[i].localPos.x < -0.1f) {
                self->points[i].velocity.x = velocity.x;
                self->points[i].velocity.y = velocity.y;
                self->points[i].velocity.z = velocity.z;
            } else {
                RaceVec3 zero;
                zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
                self->points[i].velocity.x = zero.x;
                self->points[i].velocity.y = zero.y;
                self->points[i].velocity.z = zero.z;
            }
        }
    }
}
