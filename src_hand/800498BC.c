typedef struct ResourceRacers {
    u8 unk0[0x738];
    /* 0x738 */ s32 racerCount;
    /* 0x73C */ s32 viewCount;
    /* 0x740 */ s32 bikeId[8];
    /* 0x760 */ s32 riderId[8];
    /* 0x780 */ s32 bikeColor[8];
    /* 0x7A0 */ s32 riderColor[8];
} ResourceRacers;

/* Sets which bikes and riders have to be loaded. Without a list of riders, each rider has the same number as
 * his bike. The colours are 0 when no list is given. */
void RaceResource_SetRacers(ResourceRacers *self, s32 count, s32 *bikes, s32 *riders, s32 *bikeColors, s32 *riderColors) {
    s32 i;

    self->racerCount = count;
    for (i = 0; i < self->racerCount; i++) {
        self->bikeId[i] = bikes[i];
        /* Standard values first; the lists that were given replace them below. */
        self->riderId[i] = bikes[i];
        self->bikeColor[i] = 0;
        self->riderColor[i] = 0;
    }
    if (riders != NULL) {
        for (i = 0; i < self->racerCount; i++) {
            self->riderId[i] = riders[i];
        }
    }
    if (bikeColors != NULL) {
        for (i = 0; i < self->racerCount; i++) {
            self->bikeColor[i] = bikeColors[i];
        }
    }
    if (riderColors != NULL) {
        for (i = 0; i < self->racerCount; i++) {
            self->riderColor[i] = riderColors[i];
        }
    }
}
