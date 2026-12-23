/* Deletes all files of the story scene: the two common ones, 22 characters, 14 backgrounds and 14 hologram
 * backgrounds. */
void ScriptResource_Release(ScriptResource *self) {
    ScriptResource *chrSlot;
    ScriptResource *bgSlot;
    ScriptResource *solidSlot;
    s32 chrNo;
    s32 bgNo;
    s32 solidNo;
    void *oldCommonA;
    void *oldCommonB;
    void *chrFile;
    void *bgFile;
    void *solidFile;

    oldCommonA = self->commonFileA;
    if (oldCommonA != NULL) {
        File_dtor(oldCommonA, 1);
        self->commonFileA = NULL;
    }
    oldCommonB = self->commonFileB;
    if (oldCommonB != NULL) {
        File_dtor(oldCommonB, 1);
        self->commonFileB = NULL;
    }
    /* The files of the characters. The pointer moves on by 4 bytes each round. */
    chrSlot = self;
    chrNo = 0;
    do {
        chrFile = chrSlot->chrFiles[0];
        if (chrFile != NULL) {
            File_dtor(chrFile, 1);
            chrSlot->chrFiles[0] = NULL;
        }
        chrNo += 1;
        chrSlot = (ScriptResource *)((s8 *)chrSlot + 4);
    } while (chrNo < 0x16);
    /* The files of the backgrounds. */
    bgSlot = self;
    bgNo = 0;
    do {
        bgFile = bgSlot->bgFiles[0];
        if (bgFile != NULL) {
            File_dtor(bgFile, 1);
            bgSlot->bgFiles[0] = NULL;
        }
        bgNo += 1;
        bgSlot = (ScriptResource *)((s8 *)bgSlot + 4);
    } while (bgNo < 0xE);
    /* The files of the hologram backgrounds. */
    solidSlot = self;
    solidNo = 0;
    do {
        solidFile = solidSlot->bgSolidFiles[0];
        if (solidFile != NULL) {
            File_dtor(solidFile, 1);
            solidSlot->bgSolidFiles[0] = NULL;
        }
        solidNo += 1;
        solidSlot = (ScriptResource *)((s8 *)solidSlot + 4);
    } while (solidNo < 0xE);
    self->state = 0;
}
