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
s32 CStaffRoll_WaitLoad(void *self);

/* Loading step of the staff roll task: when the staff roll is ready, it starts the running step (call f1C). */
s32 CEndingTask_WaitLoad(void *self) {
    if (CStaffRoll_WaitLoad((void *) M2C_FIELD(self, void **, 0x14)) == 1U) {
        ((Obj10 *) self)->f1C();
    }
    return 0;
}
}
#pragma cplusplus reset
