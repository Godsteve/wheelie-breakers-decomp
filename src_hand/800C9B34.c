typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;

/* Sets all fields of the shop to empty and the scale for the shape of the picture. */
void CCardShop_InitMembers(CCardShop *self) {
    self->panel = NULL;
    self->detail = NULL;
    self->dialog = NULL;
    self->menuCommon = NULL;
    self->money = 0;
    self->done = 0;
    self->state = 0;
    self->cardSet = NULL;
    self->scrollList = NULL;
    self->tab = 0;
    self->dialogCursor = 0;
    self->res = NULL;
    self->unk3C[0] = NULL;
    self->unk3C[1] = NULL;
    /* On a 16:9 picture everything is narrowed to 75 percent. */
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
}
