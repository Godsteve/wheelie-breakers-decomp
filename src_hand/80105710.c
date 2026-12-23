void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

typedef struct RacerStatusHud2P {
    u8 unk0[0x96C];
    void *iconModels[2];
    u8 unk974[0x788];
    void *iconAnims[2][5];      /* 0x10FC */
    u8 unk1124[0x6C];
    s32 iconVisible[2];         /* 0x1190 */
} RacerStatusHud2P;

/* Sets the picture of the card that a racer has just used. icon is the racer, frame the picture number. Nothing
 * happens while the entry is not shown. */
void RacerStatusHud2P_SetUsedCard(RacerStatusHud2P *self, s32 icon, s32 frame) {
    if (self->iconVisible[icon] != 0) {
        Anm_SetFrame(self->iconAnims[icon][0], (f32)frame);
        Model_SetAnim(self->iconModels[icon], Anm_GetObj(self->iconAnims[icon][0]));
    }
}
