/* game/story/race_racestatushud_part2.c  0x800C7A80-0x800C7C28. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 Anm_IsEnd(void *arg0);
void RaceStatusHud_Empty(void);
void RaceStatusHud_Reset(RaceStatusHud *self);
void RaceStatusHud_Update(RaceStatusHud *self);

/* 800C7A80 size 0x4 proven: empty function */
void RaceStatusHud_Empty(void) {

}

/* 800C7A84 size 0x20 tested: all icons off | live: call clears the message */
void RaceStatusHud_Reset(RaceStatusHud *self) {
    self->visible = 1;
    self->icons[0] = 0;
    self->icons[1] = 0;
    self->icons[2] = 0;
    self->icons[3] = 0;
}

/* 800C7AA4 size 0x70 tested: steps anims | live: off: message stands still */
/* Runs the status display for one frame: an icon is switched off as soon as its animation (+14) has ended. */
void RaceStatusHud_Update(RaceStatusHud *self) {
    RaceStatusHud *slot;
    s32 i;

    slot = self;
    i = 0;
    do {
        /* The loop moves a pointer over the four icons instead of using an index. */
        if (((s32) slot->icons[0] != 0) && (Anm_IsEnd(M2C_FIELD(slot, void **, 0x14)) != 0)) {
            slot->icons[0] = 0;
        }
        i += 1;
        slot = (RaceStatusHud *)((s8 *)slot + 4);
    } while (i < 4);
}

/* 800C7B14 size 0x114 tested: draws active icons | live: off: message gone */
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
void Mtx34_dtor(void *mtx, s32 flag);
typedef struct StatusHud {
    void *resource;   /* 0x00 */
    void *models[4];  /* 0x04 */
    void *anims[4];   /* 0x14 */
    s32 visible;      /* 0x24 */
    s32 iconState[4]; /* 0x28 */
    StoryVec3 pos;    /* 0x38 */
    StoryVec3 scale;  /* 0x44 */
} StatusHud;

/* Draws the status icons that are switched on. All of them use the same place. */
void RaceStatusHud_Draw(StatusHud *self) {
    f32 mtx[3][4];
    StoryVec3 iconPos;
    void *layer;
    s32 i;

    if (self->visible != 0) {
        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        for (i = 0; i < 4; i++) {
            if (self->iconState[i] != 0) {
                Mtx34_ctor(mtx);
                iconPos = self->pos;
                /* Each icon gets its own depth, so that they do not lie in the same plane. */
                iconPos.y += 0.1f * i;
                Mtx34_SetTrans(mtx, &iconPos);
                Mtx34_Scale(mtx, &self->scale);
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
                Mtx34_dtor(mtx, -1);
            }
        }
    }
}
