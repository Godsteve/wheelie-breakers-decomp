void RacerDuel_RemoveEffect(RacerDuel *, s32);

/* Ends all running effects that were started under this id, which means by the same card. */
void RacerDuel_RemoveEffectsById(RacerDuel *self, u32 effectId) {
    RacerDuel *walk;
    s32 slot;

    slot = 0;
    /* The pointer moves on by 0xC bytes per round, so effects[0] is always the next of the 20 effects. */
    walk = self;
    do {
        if (((s16) walk->effects[0].type != 0) && (effectId == (u32) walk->effects[0].id)) {
            RacerDuel_RemoveEffect(self, slot);
        }
        slot += 1;
        walk = (RacerDuel *)((s8 *)walk + 0xC);
    } while (slot < 0x14);
}
