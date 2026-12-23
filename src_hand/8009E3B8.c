/* Adds the two effects to the drawing list, if they are there and switched on. */
void RacerEffect_DrawEffects(RacerEffect *self) {
    RacerEffect *effectSlot;
    s32 effectNo;
    void *curEffect;

    effectNo = 0;
    effectSlot = self;
    do {
        curEffect = effectSlot->effect[0];
        if ((curEffect != NULL) && ((s32) self->effectOn[effectNo] != 0)) {
            Effect_AddToDraw((s32) curEffect);
        }
        effectNo += 1;
        effectSlot = (RacerEffect *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
}
