/* Asks for a card profile of the computer racers (0 to 20) to be loaded. There are seven places, and a profile
 * that is already there is not added again. */
void RaceResource_AddAICardProfile(RaceResource *self, s32 profile) {
    s32 i;

    if (profile >= 0 && profile < 21) for (i = 0; i < 7; i++) {
        if (self->aiCardProfile[i] < 0) {
            self->aiCardProfile[i] = profile;
            break;
        }
        if (profile == self->aiCardProfile[i]) {
            break;
        }
    }
}
