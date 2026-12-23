/* Prepares the difficulty of the computer riders for a race: first chooses the level numbers for the riders,
 * then reads their values from AIDifficult.txt. The parameter course is really a pointer to the settings of the
 * race. */
void AIDifficulty_Load(AIDifficulty *self, void *text, s32 course) {
    memset(self->records, 0, sizeof(self->records));
    AIDifficulty_SelectLevels(self, course);
    AIDifficulty_ParseFile(self, text);
}
