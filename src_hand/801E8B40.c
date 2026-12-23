extern void *(*Sdy_AllocAlignFunc)(u32 size, s32 align);

/* Allocates aligned memory through the function that the game has given to the sound driver. Returns NULL when
 * there is no such function. */
void *Sdy_AllocFromHeap_Align(u32 size, s32 align) {
    if (Sdy_AllocAlignFunc == NULL) {
        return NULL;
    }
    return Sdy_AllocAlignFunc(size, align);
}
