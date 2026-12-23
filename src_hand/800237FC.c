void BpcEffect_Delete(void *instance);
void Mtx34_dtor(Mtx34f *self, s32 inCharge);
void __dl__FPv(void *p);

/* Destructor of an effect: deletes the instance in the effect library, and the object too when inCharge is
 * above 0. */
Effect *Effect_dtor(Effect *self, s16 inCharge) {
    if (self != NULL) {
        BpcEffect_Delete(self->instance);
        Mtx34_dtor(&self->mtx, -1);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
