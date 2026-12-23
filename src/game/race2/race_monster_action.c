/* game/race2/race_monster_action.c  0x80099448-0x800995D8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *AnmSet_dtor(AnmSet *self, s32 arg1);
s32 *Effect_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void MonsterAction_SetAction(MonsterAction *self, s32 arg1);
void MonsterAction_SetCenter(MonsterAction *self, Vec3f target, f32 radius);
void MonsterAction_SetFiles(s32 *arg0, s32 arg1);
void MonsterAction_Stop(MonsterAction *self);
void *MonsterAction_ctor(void *arg0);
void *MonsterAction_dtor(MonsterAction *self, s32 arg1);
M2C_UNK Mtx34_ctor(s32);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80099448 size 0x54 proven: clears 0x78 object, member of monster object */
void *MonsterAction_ctor(void *arg0) {
    Mtx34_ctor(arg0 + 0x18);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x5D) = 0;
    M2C_FIELD(arg0, s8 *, 0x5C) = 0;
    return arg0;
}

/* 8009949C size 0xCC proven: frees model, AnmSet, effects, SE handles */
void *MonsterAction_dtor(MonsterAction *self, s32 arg1) {
    AnmSet *temp_r3_4;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    if (self != NULL) {
        temp_r3 = self->effect[0];
        if (temp_r3 != NULL) {
            Effect_dtor((s32 *) temp_r3, 1);
            self->effect[0] = NULL;
        }
        temp_r3_2 = self->effect[1];
        if (temp_r3_2 != NULL) {
            Effect_dtor((s32 *) temp_r3_2, 1);
            self->effect[1] = NULL;
        }
        temp_r3_3 = self->model;
        if (temp_r3_3 != NULL) {
            Model_dtor(temp_r3_3, 1);
            self->model = NULL;
        }
        temp_r3_4 = self->anmSet;
        if (temp_r3_4 != NULL) {
            AnmSet_dtor(temp_r3_4, 1);
            self->anmSet = NULL;
        }
        Mtx34_dtor((s32) self->mtx[0], -1);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80099568 size 0x8 proven: setter +0 */
void MonsterAction_SetFiles(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}

/* 80099570 size 0x48 proven: stores 0x114 record at +4 */
void MonsterAction_SetAction(MonsterAction *self, s32 arg1) {
    if ((MonsterActionRecord *) self->record != NULL) {
        MonsterAction_Stop(self);
    }
    self->record = (MonsterActionRecord *) arg1;
}

/* 800995B8 size 0x20 tested: live test: By code: every caller, including RaceMonster_StartDestroy, passes the monster's own center and radius. It also stores the radius, worth a comment. I found no reader of the stored values, so */
/* Stores centre and radius of the monster for the action. */
void MonsterAction_SetCenter(MonsterAction *self, Vec3f target, f32 radius) {
    f32 z;
    f32 y;
    f32 x;

    x = target.x;
    y = target.y;
    z = target.z;
    self->unk4C.x = x;
    self->unk4C.y = y;
    self->unk4C.z = z;
    self->unk58 = radius;
}
