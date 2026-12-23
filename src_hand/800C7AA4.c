/* Runs the status display for one frame: an icon is switched off as soon as its animation (+14) has ended. */
void RaceStatusHud_Update(RaceStatusHud *self) {
    RaceStatusHud *slot;
    s32 i;

    slot = self;
    i = 0;
    do {
        /* The loop moves a pointer over the four icons instead of using an index. */
        if (((s32) slot->icons[0] != 0) && (Anm_IsEnd(M2C_FIELD(slot, void **, 0x14)) != 0)) {
            slot->icons[0] = 0;
        }
        i += 1;
        slot = (RaceStatusHud *)((s8 *)slot + 4);
    } while (i < 4);
}
