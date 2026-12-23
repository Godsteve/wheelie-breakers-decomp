#pragma cplusplus on
class ScnObj {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual int SetAnmObj(void *anim, int kind); /* 0x34 */
};

/* Attaches an animation to the model. The 6 leaves the kind of animation open, so the library finds it out
 * itself. */
extern "C" void Model_SetAnim(Model *self, void *anim) {
    ((ScnObj *)self->scnMdl)->SetAnmObj(anim, 6);
}
#pragma cplusplus reset
