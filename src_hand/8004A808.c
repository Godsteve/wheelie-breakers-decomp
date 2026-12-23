/* Returns the handle of an effect of the race. The number is its place in the effect list and is not checked. */
void *RaceResource_GetEffectHandle(RaceResource *self, s32 effectNo) {
    return ((void **)self->effectHandles)[effectNo];
}
