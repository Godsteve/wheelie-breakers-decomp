extern void *__vt__CMatchUpTask[];
extern MatchUpState lbl_80260BD8; /* null pointer to member function */

/* Constructor of the task that leads through the match-up menus. No screen exists yet and the three member
 * function pointers (init, exec, draw) are empty. priority is passed on to CLwTask. */
void *CMatchUpTask_ctor(CMatchUpTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CMatchUpTask;
    /* one pointer per screen; only the current screen exists */
    self->raceSettings = NULL;
    self->entry = NULL;
    self->opponentSelect = NULL;
    self->unk2C = NULL;
    self->unk30 = NULL;
    self->runnerSelect = NULL;
    self->recipeSelect1P = NULL;
    self->recipeSelect2P = NULL;
    self->recipeSelect4P = NULL;
    self->child = NULL;
    /* empty member function pointers, set by the Init function */
    self->init = lbl_80260BD8;
    self->exec = lbl_80260BD8;
    self->draw = lbl_80260BD8;
    /* start values: +3C the screen is running, +44 one player */
    self->unk3C = 1;
    self->unk40 = 2;
    self->unk44 = 1;
    return self;
}
