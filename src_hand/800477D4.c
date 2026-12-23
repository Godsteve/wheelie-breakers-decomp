extern char sIntroRiderAnimNames[7][128];
void *operator_new(u32 size, s32 heap);
void *Motion_ctorResByName(void *self, G3dResource *resource, void *model, const char *name, s32 heap);
void *Motion_dtor(void *self, s32 destroy);
void *Motion_GetAnmObj(void *self);
void Model_RemoveAnim(void *model, void *anmObj);

/* Gives the intro model the animation that fits a character. Six characters have their own, all others use
 * number 0. */
void RaceManager_SetIntroRiderAnim(RaceManager *self, s16 riderId) {
    s32 anim;
    void *motion;

    if (self->introAnim != NULL) {
        /* Take the old animation off the model and delete it. */
        Model_RemoveAnim(self->introModel, Motion_GetAnmObj(self->introAnim));
        if (self->introAnim != NULL) {
            Motion_dtor(self->introAnim, 1);
            self->introAnim = NULL;
        }
    }
    anim = 0;
    /* Character numbers: 4 Aki, 5 Lua, 6 Luka, 12 Yeager, 9 Takasu, 11 Jill. */
    switch (riderId) {
    case 4:
        anim = 1;
        break;
    case 5:
        anim = 2;
        break;
    case 6:
        anim = 3;
        break;
    case 12:
        anim = 4;
        break;
    case 9:
        anim = 5;
        break;
    case 11:
        anim = 6;
        break;
    }
    motion = operator_new(0x14, 1);
    if (motion != NULL) {
        motion = Motion_ctorResByName(motion, self->resource58, self->introModel, sIntroRiderAnimNames[anim], 1);
    }
    self->introAnim = motion;
}
