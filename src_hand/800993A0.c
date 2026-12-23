typedef struct MonsterInfoHeader {
    u8 unk0[6];
    s16 actionCount; /* 0x6 */
    s16 racerEffectCount; /* 0x8 */
} MonsterInfoHeader;
typedef struct MonsterActionEntry {
    s16 monster; /* 0x0 */
    s16 action; /* 0x2 */
    u8 unk4[0x110];
} MonsterActionEntry; /* size 0x114 */
typedef struct MonsterInfoData {
    void *data; /* 0x0 */
    MonsterInfoHeader *header; /* 0x4 */
    MonsterActionEntry *actions; /* 0x8 */
} MonsterInfoData;

/* Returns the record for one action of a monster, or NULL. monster is the card number; action 2 is the attack,
 * 3 the destruction and 4 idle. */
MonsterActionEntry *MonsterInfo_FindAction(MonsterInfoData *self, s16 monster, s32 action) {
    s32 i;

    for (i = 0; i < self->header->actionCount; i++) {
        if (monster == self->actions[i].monster && action == self->actions[i].action) {
            return &self->actions[i];
        }
    }
    return NULL;
}
