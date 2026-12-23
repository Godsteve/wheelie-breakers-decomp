extern void *__vt__CRaceCameraBack[];

/* Sets up the back camera (mode 6). The eye is at z 1.1 and the target at z 0, so the camera probably stands in
 * front of the racer and looks back. There are two sets of eye and target places next to the racer, but both
 * hold the same values; the first one is used. */
CRaceCameraBack *CRaceCameraBack_ctor(CRaceCameraBack *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = __vt__CRaceCameraBack;
    {
        Vec3f offset;

        offset.x = 0.35f;
        offset.y = 0.0f;
        offset.z = 1.1f;
        self->eyeOffset[0].x = offset.x;
        self->eyeOffset[0].y = offset.y;
        self->eyeOffset[0].z = offset.z;
    }
    {
        Vec3f offset;

        offset.x = 0.35f;
        offset.y = 0.0f;
        offset.z = 1.1f;
        self->eyeOffset[1].x = offset.x;
        self->eyeOffset[1].y = offset.y;
        self->eyeOffset[1].z = offset.z;
    }
    {
        Vec3f offset;

        offset.x = 0.2f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        self->targetOffset[0].x = offset.x;
        self->targetOffset[0].y = offset.y;
        self->targetOffset[0].z = offset.z;
    }
    {
        Vec3f offset;

        offset.x = 0.2f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        self->targetOffset[1].x = offset.x;
        self->targetOffset[1].y = offset.y;
        self->targetOffset[1].z = offset.z;
    }
    self->reset = 1;
    self->offsetIndex = 0;
    return self;
}
