void RacerDuel_HideMessage(RacerDuel *duel, s32 message);
void RacerDuel_ShowMessage(RacerDuel *duel, s32 message);

/* Shows or hides the "wrong way" message. Flag 0x80 remembers that it is on. */
void Racer_SetWrongWay(Racer *self, s32 wrongWay) {
    /* Not for racers that have finished (flag 2). */
    if (wrongWay && !(self->flags & 2)) {
        RacerDuel *duel = self->duel;
        s32 life = duel->lifePoints;

        /* Show it only once, and only while life points are left. */
        if (!(self->flags & 0x80) && life > 0) {
            self->flags |= 0x80;
            RacerDuel_ShowMessage(duel, 3);
        }
    } else if (self->flags & 0x80) {
        self->flags &= ~0x80;
        RacerDuel_HideMessage(self->duel, 3);
    }
}
