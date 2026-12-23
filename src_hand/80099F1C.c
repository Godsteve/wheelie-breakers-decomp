/* Adds the two effects of the action to the drawing list, if they are there and switched on. */
void MonsterAction_DrawEffects(MonsterAction *self) {
    MonsterAction *effectSlot;
    s32 effectNo;
    void *curEffect;

    effectNo = 0;
    effectSlot = self;
    do {
        curEffect = effectSlot->effect[0];
        if ((curEffect != NULL) && ((s32) self->unk5C[effectNo] != 0)) {
            Effect_AddToDraw((s32) curEffect);
        }
        effectNo += 1;
        effectSlot = (MonsterAction *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
}
