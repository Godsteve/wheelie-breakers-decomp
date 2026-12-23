#pragma cplusplus on
class AnmObj {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual f32 GetFrame() const; /* 0x20 */
};

/* Returns 1 when the animation has reached its last frame. */
extern "C" int Motion_IsFinished(Motion *self) {
    return ((AnmObj *)self->anmObj)->GetFrame() >= self->frameCount;
}
#pragma cplusplus reset
