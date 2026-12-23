extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
extern s32 lbl_8026C070[];

typedef struct DsLinkTexts {
    u8 unk0[0x80];
    s32 messageState; /* 0x80 */
    u8 unk84[0xA0];
    void *texts[5];   /* 0x124 */
    u8 unk138[0xC];
    u8 active;        /* 0x144 */
    u8 unk145[7];
    s32 unk14C;       /* 0x14C */
    s32 unk150;       /* 0x150 */
    s32 unk154;       /* 0x154 */
    s32 unk158;       /* 0x158 */
} DsLinkTexts;

/* Brings the DS link page to its starting state: loads the five texts and clears the state of the connection. */
void OptionDsLinkView_Start(DsLinkTexts *self) {
    /* All constant tables of this file lie in one block; the three used here give file, group and index of each text. */
    s32 *tables = lbl_8026C070;
    void *textData = gTextData;

    if (textData != NULL) {
        s32 *textIndex = &tables[0x108 / 4];
        s32 *textGroup = &tables[0xF4 / 4];
        s32 *textFile = &tables[0xE0 / 4];
        s32 i;

        for (i = 0; i < 5; i++) {
            self->texts[i] = TextData_GetText(textData, textFile[i], textGroup[i], textIndex[i]);
        }
    }
    /* Message 0 asks the player to press A. */
    self->messageState = 0;
    self->active = 0;
    self->unk14C = 0;
    self->unk154 = 0;
    self->unk150 = 0;
    self->unk158 = 0;
}
