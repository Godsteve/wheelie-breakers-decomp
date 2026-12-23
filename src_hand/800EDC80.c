#pragma cplusplus on
class Obj10 {
public:
    u8 data[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
};
extern "C" {


/* Loading step of the opening task: nothing to wait for here (the demo loads its files itself), so it goes to
 * the running step at once (call f1C). */
s32 COpeningTask_WaitLoad(void *self) {
    ((Obj10 *) self)->f1C();
    return 0;
}
}
#pragma cplusplus reset
