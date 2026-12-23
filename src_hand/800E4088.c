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
    virtual void f20();
    virtual void f24();
    virtual void f28();
};
extern "C" {
s32 CStaffRoll_Exec(void *self);

/* Running step of the staff roll task: when the staff roll is over, it ends the task (call f28). */
s32 CEndingTask_Exec(void *self) {
    if (CStaffRoll_Exec((void *) M2C_FIELD(self, void **, 0x14)) == 0) {
        ((Obj10 *) self)->f28();
    }
    return 0;
}
}
#pragma cplusplus reset
