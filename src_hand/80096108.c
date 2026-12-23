/* Returns how many unlock messages are waiting. The loop looks for the kind in the mask, but its result is not
 * used. */
s32 GameData_GetUnlockCount(GameData *self, u32 kindMask) {
    s32 kind;

    for (kind = 0; kind < 17; kind++) {
        if ((1 << kind) & kindMask) {
            break;
        }
    }
    return self->unlockCount;
}
