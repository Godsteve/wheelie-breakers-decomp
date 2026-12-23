void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
typedef struct DeckHud {
    u8 unk0[0x18];
    void *deckModel;    /* 0x18 */
    void *drawModel;    /* 0x1C */
    u8 unk20[8];
    void *warningModel; /* 0x28 */
    void *deckAnim;     /* 0x2C */
    void *drawAnim;     /* 0x30 */
    u8 unk34[8];
    void *warningAnims[2]; /* 0x3C */
    u8 unk44[0xC];
    s32 visible;        /* 0x50 */
    s32 deckState;      /* 0x54 */
    s32 drawState;      /* 0x58 */
    s32 warningState;   /* 0x5C */
} DeckHud;

/* Switches the parts of the deck display on or off. Even and odd numbers form pairs: the even one hides the
 * part, the odd one shows it and restarts its animation. */
void RaceDeckHud_SetState(DeckHud *self, u32 state) {
    switch (state) {
    /* The whole deck. */
    case 0:
        self->visible = 0;
        break;
    case 1:
        self->visible = 1;
        break;
    /* Flash of the deck. */
    case 2:
        self->deckState = 0;
        break;
    case 3:
        self->deckState = 1;
        Anm_Restart(self->deckAnim);
        Model_SetAnim(self->deckModel, Anm_GetObj(self->deckAnim));
        break;
    /* Full Hand warning, although the fields are called draw. */
    case 4:
        self->drawState = 0;
        break;
    case 5:
        self->drawState = 1;
        Anm_Restart(self->drawAnim);
        Model_SetAnim(self->drawModel, Anm_GetObj(self->drawAnim));
        break;
    /* Large picture of the drawn card, although the fields are called warning. */
    case 6:
        self->warningState = 0;
        break;
    case 7:
        self->warningState = 1;
        Anm_Restart(self->warningAnims[0]);
        Model_SetAnim(self->warningModel, Anm_GetObj(self->warningAnims[0]));
        Anm_Restart(self->warningAnims[1]);
        Model_SetAnim(self->warningModel, Anm_GetObj(self->warningAnims[1]));
        break;
    }
}
