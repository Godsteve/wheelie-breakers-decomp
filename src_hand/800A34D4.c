void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
void Anm_Stop(void *anm);
void Anm_SetRate(void *anm, f32 rate);
void *memset(void *dst, s32 value, u32 size);
void ScriptTextLine_Set(ScriptTextLine *line, void *font, void *text, s32 x, s32 y, u8 r, u8 g, u8 b, f32 width, s32 alpha, s32 typing);

/* Adds a text line to the message window and opens the window if needed. There is room for two lines. Judging
 * by the callers, text, x and y are not a position but the three numbers that find the text (group, sub group,
 * number); r, g, b are the colour. */
void CScriptTextWindow_AddText(CScriptTextWindow *self, void *font, void *text, s32 x, s32 y, u8 r, u8 g, u8 b, u8 typing) {
    /* Window is open or opening: just add the line. */
    if (self->base.state == 1) {
        if (self->lineCount >= 2) {
            return;
        }
    } else {
        /* New message: start again without lines. */
        memset(&self->unk20, 0, 4);
        /* Hidden: play the opening animation. */
        if (self->base.visible == 0) {
            self->base.visible = 1;
            Anm_Stop(self->anims[0]);
            Anm_SetRate(self->anims[0], 1.0f);
            Anm_Restart(self->anims[0]);
            Model_SetAnim(self->base.model, Anm_GetObj(self->anims[0]));
        }
        self->base.state = 1;
    }
    ScriptTextLine_Set(&self->lines[self->lineCount], font, text, x, y, r, g, b, 583.0f, 255, typing);
    self->lineCount++;
}
