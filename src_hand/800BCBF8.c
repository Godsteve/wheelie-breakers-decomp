extern s32 CStoryInterTask_vtable[];
extern void *gGameData;
void StoryInterCtrl_dtor(void *self, s32 flag);
void *CLwTask_dtor(void *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the intermission menu task. Frees the controller and clears a byte of the game data; the memory
 * of the task is freed only when flag is above 0. */
MenuTask *CStoryInterTask_dtor(MenuTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryInterTask_vtable;
        if (self->ctrl != NULL) {
            StoryInterCtrl_dtor(self->ctrl, 1);
            self->ctrl = NULL;
        }
        M2C_FIELD(gGameData, u8 *, 0x7B36) = 0;
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
