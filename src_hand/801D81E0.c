struct TagProcessor;

void __dl__FPv(void *block);

/* Destructor of a small helper of the text writer; there is nothing to clean up. The memory is freed when inCharge
 * is above 0. Returns the object. */
struct TagProcessor *nw4hbm_ut_TagProcessorHelper_dtor(struct TagProcessor *self, s16 inCharge) {
    if (self != NULL && inCharge > 0) {
        __dl__FPv(self);
    }
    return self;
}
