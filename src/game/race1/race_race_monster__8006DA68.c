/* game/race1/race_race_monster__8006DA68.c: RaceMonster_SetupDraw. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006DA68 size 0x14C tested: scale 0.1 matrix for the model of a view | live: off: monster not visible */
#include "wb/race1.h"

typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;

void Mtx34_Scale(Mtx34f *self, RaceVec3 *scale);
void Mtx34_dtor(Mtx34f *self, s32 mode);
void ModelGroup_Draw(void *self, void *layer, Mtx34f *mtx);
void MonsterAction_DrawModel(void *self, void *layer);

/* adds the monster models to the layers of this view */
void RaceMonster_SetupDraw(RaceMonster *self, void *layer, void *effectLayer, void *layer3) {
    if (self->modelGroup[0] != NULL && self->state >= 1) {
        Mtx34f mtx = *(Mtx34f *)self->mtx;
        RaceVec3 scale;

        scale.x = 0.1f;
        scale.y = 0.1f;
        scale.z = 0.1f;
        Mtx34_Scale(&mtx, &scale);
        ModelGroup_Draw(self->modelGroup[0], layer, &mtx);
        if (self->modelGroup[1] != NULL) {
            ModelGroup_Draw(self->modelGroup[1], effectLayer, &mtx);
        }
        if (self->action != NULL) {
            MonsterAction_DrawModel(self->action, effectLayer);
        }
        if (self->prevAction != NULL) {
            MonsterAction_DrawModel(self->prevAction, effectLayer);
        }
        if (self->unk1C4[1]) {
            self->unk1C4[1] = 0;
            self->unk1C4[0] = 1;
        }
        Mtx34_dtor(&mtx, -1);
    }
}
