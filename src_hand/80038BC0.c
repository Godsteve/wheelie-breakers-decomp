void RacerDuel_RemoveEffect(RacerDuel *, s32);

/* Ends all running effects that work on the monster: type 21 (cannot attack) and types 26 to 29 (attack and
 * defense changes). */
void RacerDuel_EndMonsterEffects(RacerDuel *self) {
    RacerDuel *walk;
    s16 effectType;
    s32 slot;
    s32 remove;

    slot = 0;
    /* The pointer moves on by 0xC bytes per round, so effects[0] is always the next of the 20 effects. */
    walk = self;
    do {
        effectType = walk->effects[0].type;
        if (effectType != 0) {
            remove = 0;
            if ((s16) walk->effects[0].time > 0) {
                /* True for 0x15 and for 0x1A to 0x1D. */
                if (effectType < 0x1A) {
                    if (effectType != 0x15) {

                    } else {
                        goto block_7;
                    }
                } else if (effectType < 0x1E) {
block_7:
                    remove = 1;
                }
                if (remove != 0) {
                    RacerDuel_RemoveEffect(self, slot);
                }
            }
        }
        slot += 1;
        walk = (RacerDuel *)((s8 *)walk + 0xC);
    } while (slot < 0x14);
}
