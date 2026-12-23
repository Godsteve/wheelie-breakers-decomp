void AnmBlend_SetWeight(void *blend, s32 index, f32 weight);
void Motion_Restart(void *motion);

/* Switches the rider to a pose for the introduction before the race, or back to normal. lost = 1 chooses the
 * motion "Start" (resultMotionB), 0 the motion "Remote" (resultMotionA). */
void Racer_SetIntroPose(Racer *self, s32 enable, s32 lost) {
    s32 i;

    if (enable) {
        if (lost) {
            /* Below 0 means that this rider has no such motion. */
            if (self->resultMotionB >= 0) {
                /* Fade out the four riding motions and show only the pose. */
                for (i = 0; i < 4; i++) {
                    AnmBlend_SetWeight(self->motionBlend, i, 0.0f);
                }
                AnmBlend_SetWeight(self->motionBlend, self->resultMotionB, 1.0f);
                Motion_Restart(self->motion9C);
                /* Flag 0x100000 = the pose is shown. */
                self->flags |= 0x100000;
            }
        } else {
            if (self->resultMotionA >= 0) {
                for (i = 0; i < 4; i++) {
                    AnmBlend_SetWeight(self->motionBlend, i, 0.0f);
                }
                AnmBlend_SetWeight(self->motionBlend, self->resultMotionA, 1.0f);
                Motion_Restart(*(void **)&self->unk88[0x10]);
                self->flags |= 0x100000;
            }
        }
    } else {
        if (self->resultMotionB >= 0) {
            /* Back to normal: take the weight of both poses away. */
            AnmBlend_SetWeight(self->motionBlend, self->resultMotionB, 0.0f);
        }
        if (self->resultMotionA >= 0) {
            AnmBlend_SetWeight(self->motionBlend, self->resultMotionA, 0.0f);
        }
        self->flags &= ~0x100000;
    }
}
