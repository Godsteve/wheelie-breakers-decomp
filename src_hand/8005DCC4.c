s32 Sdy_IsGroupLoading(u8 group);
void Sdy_StopCategory(u8 category, s32 fadeFrames);

/* Stops all sounds of a category with a fade of fadeFrames. Category 3 stands for 1 and 2 together. */
void SoundManager_StopCategory(SoundManager *self, s32 category, s32 fadeFrames) {
    s32 systemReady;
    s32 groupLoaded;
    s32 i;

    do {
        /* The sound group must be loaded; the answer is kept in groupReady. */
        if (self->groupReady == 0) {
            do {
                if (self->systemReady == 0) {
                    if (Sdy_IsReady() == 0) {
                        systemReady = 0;
                        break;
                    }
                    self->systemReady = 1;
                }
                systemReady = 1;
            } while (0);
            if (systemReady) {
                /* 0xFF = no group chosen; library state 3 = loaded. */
                if (self->group == 0xFF || Sdy_IsGroupLoading(self->group) != 3) {
                    groupLoaded = 0;
                    break;
                }
                self->groupReady = 1;
            } else {
                groupLoaded = 0;
                break;
            }
        }
        groupLoaded = 1;
    } while (0);
    if (groupLoaded && category > 0) {
        /* Number of the category in the sound library. */
        u8 playerNo[6] = {0xFF, 4, 5, 0, 1, 2};

        Sdy_StopCategory(playerNo[category], fadeFrames);
        /* Empty the slots of these sounds. */
        for (i = 0; i < 96; i++) {
            if (self->slots[i].used && (category == self->slots[i].category || (category == 3 && (self->slots[i].category == 1 || self->slots[i].category == 2)))) {
                SoundSlot *slot = &self->slots[i];

                slot->handle = 0;
                slot->used = 0;
                slot->paused = 0;
                slot->volume = 1.0f;
                slot->pitch = 1.0f;
                slot->category = 0;
                slot->mode13 = 0;
                slot->isVoice = 0;
            }
        }
    }
}
