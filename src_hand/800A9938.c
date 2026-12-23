void *Memory_GetAllocator(void);
void *Construct__Q34nw4r3g3d6ScnLODFP12MEMAllocatorPUlUlPFPQ34nw4r3g3d6ScnLOD_i(void *allocator, u32 *size, s32 maxCount, void *lodFunc);
void *operator_new_array(u32 size, s32 heap);
extern void ModelGroup_DefaultLODFunc(void);

/* Constructor of a model group: a level-of-detail group of the 3D library. Only one of its models is drawn at a
 * time; a function chooses which. The function set here always chooses the first model. maxCount is the largest
 * number of models it can hold. */
ModelGroup *ModelGroup_ctor(ModelGroup *self, s32 maxCount) {
    /* The group object of the library, with room for maxCount scene objects. */
    self->group = Construct__Q34nw4r3g3d6ScnLODFP12MEMAllocatorPUlUlPFPQ34nw4r3g3d6ScnLOD_i(Memory_GetAllocator(), NULL, maxCount, ModelGroup_DefaultLODFunc);
    self->maxCount = maxCount;
    self->count = 0;
    /* A list of our own keeps the models themselves. */
    self->models = operator_new_array(maxCount * sizeof(void *), 1);
    return self;
}
