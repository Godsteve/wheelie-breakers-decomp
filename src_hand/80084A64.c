void *Memory_GetAllocator(void);
void *nw4r_g3d_AnmObjChrBlend_Construct(void *allocator, u32 *size, void **resMdl, s32 max);
void *Construct__Q34nw4r3g3d20AnmObjMatClrOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(void *allocator, u32 *size, void **resMdl, s32 max);
void *Construct__Q34nw4r3g3d20AnmObjTexPatOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(void *allocator, u32 *size, void **resMdl, s32 max);
void *nw4r_g3d_AnmObjTexSrtOverride_Construct(void *allocator, u32 *size, void **resMdl, s32 max);
void Model_SetAnim(void *model, void *anmObj);

/* Constructor of an animation mixer for up to max animations of one kind: 0 joints, 2 material colours, 3
 * texture patterns, 4 texture movement. Joint animations are blended; for the other kinds the mixer only holds
 * several animations and is connected with the model at once. */
AnmBlend *AnmBlend_ctor(AnmBlend *self, void *model, s32 kind, s32 max) {
    void *resMdl;

    self->chr = NULL;
    self->unk4 = 0;
    self->texpat = NULL;
    self->texsrt = NULL;
    self->vis = NULL;
    /* The model data is needed to create the mixer. */
    resMdl = M2C_FIELD(model, void **, 8);
    switch (kind) {
    case 0: {
        void *res = resMdl;
        self->chr = nw4r_g3d_AnmObjChrBlend_Construct(Memory_GetAllocator(), NULL, &res, max);
        break;
    }
    case 2: {
        void *res = resMdl;
        self->texpat = Construct__Q34nw4r3g3d20AnmObjMatClrOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(Memory_GetAllocator(), NULL, &res, max);
        Model_SetAnim(model, self->texpat);
        break;
    }
    case 3: {
        void *res = resMdl;
        self->texsrt = Construct__Q34nw4r3g3d20AnmObjTexPatOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(Memory_GetAllocator(), NULL, &res, max);
        Model_SetAnim(model, self->texsrt);
        break;
    }
    case 4: {
        void *res = resMdl;
        self->vis = nw4r_g3d_AnmObjTexSrtOverride_Construct(Memory_GetAllocator(), NULL, &res, max);
        Model_SetAnim(model, self->vis);
        break;
    }
    }
    self->kind = kind;
    self->max = max;
    self->count = 0;
    return self;
}
