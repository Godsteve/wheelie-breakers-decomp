void RaceMonster_Summon(void *monster, s32 card, Vec3f *pos);

/* Summons the monster of this card number at the monster place of the bike (node MNS_POS). */
void Racer_SummonMonster(Racer *self, s32 card) {
    RaceMonster_Summon(self->monster, card, &self->monsterPos);
}
