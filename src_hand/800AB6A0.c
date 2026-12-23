typedef struct MenuBaseViewWork {
    u8 unk0[0xB0];
    void *title;   /* 0xB0 */
    void *help;    /* 0xB4 */
    u8 unkB8[4];
    u8 visible;    /* 0xBC */
    u8 scrolling;  /* 0xBD */
    u8 unkBE;      /* 0xBE */
    u8 unkBF;
    f32 textX;     /* 0xC0 */
    f32 textRight; /* 0xC4 */
    s32 waitCount; /* 0xC8 */
} MenuBaseViewWork;

/* Constructor of the menu frame with title bar and help line. Both texts start empty and the help line does not
 * scroll. */
MenuBaseViewWork *MenuBaseView_ctor(MenuBaseViewWork *self) {
    self->visible = 1;
    self->title = NULL;
    self->help = NULL;
    self->scrolling = 0;
    self->unkBE = 0;
    self->textRight = 0.0f;
    self->textX = 0.0f;
    self->waitCount = 0;
    return self;
}
