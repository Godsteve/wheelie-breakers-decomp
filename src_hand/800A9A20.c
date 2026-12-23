#pragma cplusplus on

typedef struct ModelObj {
    void *unk0;
    void *scnObj; /* 0x4 */
} ModelObj;

class ScnGroup {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void insert(s32 index, void *obj); /* 0x34 */
    u8 unk4[0xE0];
    s32 objCount; /* 0xE4 */
};

/* Appends a model to the list and to the group of the 3D library. Nothing happens when the group is full. */
extern "C" void ModelGroup_Add(ModelGroup *self, ModelObj *model) {
    if (self->count < self->maxCount) {
        self->models[self->count++] = model;
        /* Insert it behind the last object of the library group. */
        ((ScnGroup *)self->group)->insert(((ScnGroup *)self->group)->objCount, model->scnObj);
    }
}
#pragma cplusplus reset
