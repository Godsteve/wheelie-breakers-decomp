typedef struct EffectListHeader {
    u8 unk0[6];
    s16 count; /* 0x6 */
} EffectListHeader;
typedef struct EffectListRecord {
    s16 id; /* 0x0 */
    char name[0x8E]; /* 0x2 */
} EffectListRecord; /* size 0x90 */
typedef struct EffectNameList {
    void *data; /* 0x0 */
    EffectListHeader *header; /* 0x4 */
    EffectListRecord *records; /* 0x8 */
} EffectNameList;
s32 strcmp(const char *a, const char *b);

/* Looks an effect up by its name. Returns its number, or -1 when it is not in the list. */
s32 EffectList_FindIdByName(EffectNameList *self, const char *name) {
    s32 count = self->header->count;
    EffectListRecord *records;
    s32 i;

    for (i = 0; i < count; i++) {
        records = self->records;
        if (strcmp(name, records[i].name) == 0) {
            return records[i].id;
        }
    }
    return -1;
}
