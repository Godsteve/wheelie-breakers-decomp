extern void *__vt__CKeybordTask[];

typedef struct CKeybordTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ s32 child;
    /* 0x18 */ u8 unk18_[0x4];
    /* 0x1C */ s32 menu;
    /* 0x20 */ s32 menuCommon;
    /* 0x24 */ s8 unk24;
} CKeybordTask;

/* Constructor of the task for typing the player name. isNewProfile tells that a new profile is being made (then
 * other screens follow). */
void *CKeybordTask_ctor(CKeybordTask *self, s32 priority, s8 isNewProfile) {
    CLwTask_ctor((CLwTask *) self, priority);
    self->unk24 = isNewProfile;
    self->vtable = __vt__CKeybordTask;
    self->menu = 0;
    self->menuCommon = 0;
    self->child = 0;
    return self;
}
