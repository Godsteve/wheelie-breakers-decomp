#pragma cplusplus on
class CTuneProcBase {
public:
    virtual s32 waitLoad();
    virtual s32 exec();
    virtual void draw();
    virtual void release();
};
extern "C" {
extern void *lbl_8026F0B8[];
}

/* Constructor of the base class of the tuning screens. It only sets the function table. */
extern "C" void *CTuneProcBase_ctor(void **self) {
    *self = lbl_8026F0B8;
    return self;
}
#pragma cplusplus reset
