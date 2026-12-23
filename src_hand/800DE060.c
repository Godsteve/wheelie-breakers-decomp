typedef struct TestRiding {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 done;
    /* 0x02 */ u8 next;
    /* 0x03 */ u8 busy;
    /* 0x04 */ void *view;
    /* 0x08 */ void *dialog;
    /* 0x0C */ u8 unlockedCourses;
    /* 0x0D */ u8 cursor;
    /* 0x10 */ s32 courseIds[13];
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ CButtonGuide *buttonGuide;
} TestRiding;

typedef struct GameDataTestRide {
    /* 0x0000 */ u8 unk0[0x3550];
    /* 0x3550 */ s32 unlockedCourses;
} GameDataTestRide;

extern GameDataTestRide *gGameData;
void *memset(void *dst, s32 value, u32 size);

/* Constructor of the course choice for a test ride. It copies the mask of open courses from the game data. */
TestRiding *CTestRiding_ctor(TestRiding *self) {
    self->view = NULL;
    self->dialog = NULL;
    self->state = 0;
    self->buttonGuide = NULL;
    self->cursor = 0;
    self->done = 0;
    self->next = 0;
    self->busy = 0;
    self->unlockedCourses = gGameData->unlockedCourses;
    memset(self->courseIds, 0, sizeof(self->courseIds));
    return self;
}
