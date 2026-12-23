/* wb-in-file: only the same behind its real neighbours */
#pragma cplusplus on
class ScnMdl {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual int SetAnmObj(void *anim, int kind); /* 0x34 */
    virtual int RemoveAnmObj(void *anim);        /* 0x38 */
    virtual int RemoveAnmObj(int type);          /* 0x3C */
};

/* takes the animation of one kind off the model; the kinds are the library's animation types in the same order */
extern "C" void Model_RemoveAnimByKind(Model *self, s32 kind) {
    const s32 types[7] = {0, 1, 2, 3, 4, 5, 6};

    ((ScnMdl *)self->scnMdl)->RemoveAnmObj(types[kind]);
}
#pragma cplusplus reset
