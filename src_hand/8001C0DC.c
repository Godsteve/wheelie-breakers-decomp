#pragma cplusplus on
class ScnGroup {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual int Insert(u32 index, void *object); /* 0x34 */
    virtual void *Remove(u32 index);             /* 0x38 */
    u8 unk4[0xE0];
    u32 count; /* 0xE4 */
};

/* Fills the scene group of the layer again with the objects that were added this frame. Layers with flag 0x10
 * are left alone. */
extern "C" void SceneLayer_RebuildList(SceneLayer *self) {
    if (!(self->flags & 0x10)) {
        ScnGroup *root = (ScnGroup *)self->scnRoot;
        s32 i;

        /* Take out everything from the last frame, starting at the end. */
        while (root->count != 0) {
            if (root->count != 0) {
                root->Remove(root->count - 1);
            }
        }
        /* Then add the objects collected for this frame, in order. */
        for (i = 0; i < self->objectCount; i++) {
            root = (ScnGroup *)self->scnRoot;
            root->Insert(root->count, self->objects[i]);
        }
    }
}
#pragma cplusplus reset
