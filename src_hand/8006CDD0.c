void *Model_dtor(void *self, s32 mode);
void *Motion_dtor(void *self, s32 mode);
void *AnmBlend_dtor(void *self, s32 mode);
void *AnmSet_dtor(void *self, s32 mode);
void *G3dResource_dtor(G3dResource *self, s32 mode);
void *ModelGroup_dtor(void *self, s32 mode);

void *MonsterAction_dtor(void *self, s32 mode);
void Mtx34_dtor(f32 (*self)[4], s32 mode);
void __dl__FPv(void *block);

/* Destructor of the monster. Deletes models, motions, blends and actions of both detail levels; with inCharge
 * above 0 the object itself too. */
RaceMonster *RaceMonster_dtor(RaceMonster *self, s16 inCharge) {
    s32 i;
    s32 j;

    if (self != NULL) {
        /* The groups go first, before the models that are in them. */
        if (self->modelGroup[0] != NULL) {
            ModelGroup_dtor(self->modelGroup[0], 1);
            self->modelGroup[0] = NULL;
        }
        if (self->modelGroup[1] != NULL) {
            ModelGroup_dtor(self->modelGroup[1], 1);
            self->modelGroup[1] = NULL;
        }
        /* Parts of each detail level. */
        for (i = 0; i < 2; i++) {
            if (self->modelBuffer[i][0] != NULL) {
                __dl__FPv(self->modelBuffer[i][0]);
                self->modelBuffer[i][0] = NULL;
            }
            if (self->modelBuffer[i][1] != NULL) {
                __dl__FPv(self->modelBuffer[i][1]);
                self->modelBuffer[i][1] = NULL;
            }
            if (self->bodyModel[i] != NULL) {
                Model_dtor(self->bodyModel[i], 1);
                self->bodyModel[i] = NULL;
            }
            if (self->resource[i] != NULL) {
                G3dResource_dtor(self->resource[i], 1);
                self->resource[i] = NULL;
            }
            if (self->cardModel[i] != NULL) {
                Model_dtor(self->cardModel[i], 1);
                self->cardModel[i] = NULL;
            }
            /* The 4 animations of the body and the effect model (cardModel). */
            for (j = 0; j < 4; j++) {
                if (self->bodyMotion[i][j] != NULL) {
                    Motion_dtor(self->bodyMotion[i][j], 1);
                    self->bodyMotion[i][j] = NULL;
                }
                if (self->cardMotion[i][j] != NULL) {
                    Motion_dtor(self->cardMotion[i][j], 1);
                    self->cardMotion[i][j] = NULL;
                }
            }
            if (self->bodyBlend[i] != NULL) {
                AnmBlend_dtor(self->bodyBlend[i], 1);
                self->bodyBlend[i] = NULL;
            }
            if (self->cardBlend[i] != NULL) {
                AnmBlend_dtor(self->cardBlend[i], 1);
                self->cardBlend[i] = NULL;
            }
            if (self->anmSet[i] != NULL) {
                AnmSet_dtor(self->anmSet[i], 1);
                self->anmSet[i] = NULL;
            }
        }
        /* The two monster actions. */
        if (self->actionA != NULL) {
            MonsterAction_dtor(self->actionA, 1);
            self->actionA = NULL;
        }
        if (self->actionB != NULL) {
            MonsterAction_dtor(self->actionB, 1);
            self->actionB = NULL;
        }
        Mtx34_dtor(self->mtx, -1);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
