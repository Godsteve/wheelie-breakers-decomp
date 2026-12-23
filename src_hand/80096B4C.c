/* Destructor of the wrist strap screen. Deletes its two pictures; with freeMemory above 0 the object itself
 * too. */
void *StrapMenu_dtor(void *self, s32 freeMemory) {
    void *dispSlot;
    s32 dispNo;
    s32 *disp;

    if (self != NULL) {
        dispSlot = self;
        dispNo = 0;
        do {
            disp = M2C_FIELD(dispSlot, s32 **, 4);
            if (disp != NULL) {
                StrapDisp_dtor(disp, 1);
                M2C_FIELD(dispSlot, s32 **, 4) = NULL;
            }
            dispNo += 1;
            dispSlot += 4;
        } while (dispNo < 2);
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
