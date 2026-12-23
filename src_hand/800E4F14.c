typedef struct TextKey {
    s32 bank;
    s32 group;
    s32 id;
} TextKey;

typedef struct RuleTextTable {
    TextKey keys[6];
} RuleTextTable;

typedef struct RaceTitleHud {
    /* 0x0 */ void *model;
    /* 0x4 */ s32 rule;
    /* 0x8 */ u8 unk8_[0x20];
    /* 0x28 */ const char *raceName;
    /* 0x2C */ const char *ruleText;
} RaceTitleHud;

extern const RuleTextTable lbl_802585C0;
extern void *gTextData;
const char *TextData_GetText(void *self, s32 bank, s32 group, s32 id);

/* Sets the rule text of the race title, or removes it when show is 0. The text depends on the rule found in
 * RaceTitleHud_Create. */
void RaceTitleHud_SetRuleText(RaceTitleHud *self, s32 show) {
    if (show) {
        RuleTextTable table = lbl_802585C0;

        self->ruleText = TextData_GetText(gTextData, table.keys[self->rule].bank, table.keys[self->rule].group, table.keys[self->rule].id);
    } else {
        self->ruleText = NULL;
    }
}
