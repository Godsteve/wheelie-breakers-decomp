/* Returns the effect handle for one of the 12 common race effects, or -1 when the effect list does not have it.
 * The parameter is the number of the common effect, not a card number. */
void *RaceResource_GetCommonEffectHandle(RaceResource *self, s32 cardNo) {
    s32 effectNo = self->cardEffectIndex[cardNo];

    if (effectNo >= 0) {
        return ((void **)self->effectHandles)[effectNo];
    }
    return (void *)-1;
}
