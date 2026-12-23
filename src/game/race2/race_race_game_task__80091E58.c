/* game/race2/race_race_game_task__80091E58.c: CRaceGameTask_dtor. Belongs to game/race2/race_race_game_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80091E58 size 0xC8 proven: vtable+08 */
#include "wb/race2.h"

extern void *CRaceGameTask_vtable[];
extern void *g_sceneManager;
typedef struct CRaceGameTask {
    s32 link[4]; /* 0x0 */
    void **vtable; /* 0x10 */
    void *race; /* 0x14 */
    void *resource; /* 0x18 */
    s32 state; /* 0x1C */
    void *courseFile; /* 0x20 */
} CRaceGameTask;
void *CLwTask_dtor(void *task, s16 flags);
void RaceManager_dtor(void *self, s32 flags);
void *RaceResource_dtor(void *self, s16 flags);

/* Destructor of the race task. Deletes the race, its files and the race setup (+0x20), and switches the fade off; with
 * flags above 0 the object itself too. */
CRaceGameTask *CRaceGameTask_dtor(CRaceGameTask *self, s32 flags) {
    if (self != NULL) {
        self->vtable = CRaceGameTask_vtable;
        if (self->race != NULL) {
            RaceManager_dtor(self->race, 1);
            self->race = NULL;
        }
        if (self->resource != NULL) {
            RaceResource_dtor(self->resource, 1);
            self->resource = NULL;
        }
        if (self->courseFile != NULL) {
            __dl__FPv((s32) self->courseFile);
            self->courseFile = NULL;
        }
        SceneManager_SetFadeEnabled(g_sceneManager, 0);
        CLwTask_dtor(self, 0);
        if (flags > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
