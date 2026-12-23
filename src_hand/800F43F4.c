extern void *__vt__CGPOverTask[];

typedef struct CGPOverTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x8];
    /* 0x1C */ void *menu;
    /* 0x20 */ u8 unk20_[0x4];
    /* 0x24 */ void *unk24;
} CGPOverTask;

/* Destructor of the task for the window after a lost Grand Prix race: deletes its menu and the picture files,
 * then the CLwTask base. Frees the memory too if destroy is above 0. */
void *CGPOverTask_dtor(CGPOverTask *self, s32 destroy) {
    if (self != NULL) {
        self->vtable = __vt__CGPOverTask;
        if (self->menu != NULL) {
            CGPOverMenu_dtor(self->menu, 1);
            self->menu = NULL;
        }
        if (self->unk24 != NULL) {
            CGameOverFile_dtor(self->unk24, 1);
            self->unk24 = NULL;
        }
        CLwTask_dtor(self, 0);
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
