void Model_dtor(void *self, s32 flag);
void Anm_dtor(void *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);

typedef struct StatusHudModels {
    void *resource;  /* 0x00 */
    void *models[4]; /* 0x04 */
    void *anims[4];  /* 0x14 */
} StatusHudModels;

/* Destructor of the status display. Frees the four icon models, their animations and the layout file; the
 * memory of the object itself is freed only when flag is above 0. */
StatusHudModels *RaceStatusHud_dtor(StatusHudModels *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        for (i = 0; i < 4; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
        }
        for (i = 0; i < 4; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        if (self->resource != NULL) {
            G3dResource_dtor(self->resource, 1);
            self->resource = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
