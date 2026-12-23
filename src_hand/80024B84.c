#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38(void *anim);
};
extern "C" {


/* Detaches an animation from the model. */
void Model_RemoveAnim(Model *self, void *anim) {
    void *sceneModel;

    sceneModel = (void *) (self->scnMdl);
    ((Obj0 *) sceneModel)->f38(anim);
}
}
#pragma cplusplus reset
