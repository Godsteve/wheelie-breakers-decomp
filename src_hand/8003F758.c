typedef struct Shot { u8 data[0x140]; } Shot;
void Stage_DrawLensFlare(void *stage);
void Racer_DrawEffects(Racer *racer);
void Shot_DrawEffect(Shot *shot);

/* Puts the effects of the race into the draw list: lens flare, racers and projectiles. */
void RaceManager_DrawEffects(RaceManager *self) {
    s32 i;
    s32 visible;

    /* Leave out one frame when asked to. */
    if (self->unkFD[0xB]) {
        self->unkFD[0xB] = 0;
        return;
    }
    visible = 1;
    switch (self->state) {
    /* No effects in the stage intro, in tutorial messages and at the end. */
    case 1:
    case 10:
    case 15:
        visible = 0;
        break;
    }
    if (visible) {
        Stage_DrawLensFlare(self->stage);
        for (i = 0; i < self->racerCount; i++) {
            Racer_DrawEffects(self->racers[i]);
        }
        for (i = 0; i < 50; i++) {
            Shot_DrawEffect(&((Shot *)self->projectiles)[i]);
        }
    }
}
