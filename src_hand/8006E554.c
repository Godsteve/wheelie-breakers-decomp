/* one detail level seen from the start of RaceMonster; the next level is 0x10 bytes further */
typedef struct MonsterDetailView {
    u8 unk0[0x4C];
    /* 0x4C */ void *bodyMotion[4];
    u8 unk5C[0x20];
    /* 0x7C */ void *cardMotion[4];
} MonsterDetailView;

void *MonsterInfo_FindAction(void *info, s16 cardId, s32 kind);
void MonsterAction_SetCenter(void *action, RaceVec3 center, f32 radius);

/* Lets the monster go into its idle state: idle action, idle animation on both detail levels. Does nothing when
 * no monster is there (state 0). */
void RaceMonster_StartIdle(RaceMonster *self) {
    s32 i;
    MonsterDetailView *detail;

    if (self->state != 0) {
        /* Action kind 4 is used while idle. */
        MonsterAction_SetAction(self->action, MonsterInfo_FindAction(self->monsterInfo, self->cardId, 4));
        MonsterAction_SetCenter(self->action, self->center, self->radius);
        MonsterAction_Start(self->action);
        self->state = 3;
        /* No animation before this one: do not blend. */
        if (self->anim < 0) {
            self->blendFrames = 0;
        }
        self->prevAnim = self->anim;
        self->anim = 1;
        if (self->modelGroup[0] != NULL) {
            /* The view moves on by 0x10 bytes (4 pointers) for each detail level. */
            for (i = 0, detail = (MonsterDetailView *)self; i < 2; i++, detail = (MonsterDetailView *)((u8 *)detail + 0x10)) {
                Motion_Restart(detail->bodyMotion[self->anim]);
                if (detail->cardMotion[self->anim] != NULL) {
                    Motion_Restart(detail->cardMotion[self->anim]);
                }
            }
            RaceMonster_UpdateAnimBlend(self);
        }
    }
}
