extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
void dtor_8001DA74(void *mtx, s32 flag);
extern void *gFontMgr;
void CButtonGuide_Draw(void *guide);
f32 FontMgr_AddText(void *self, s32 wrap, f32 x, f32 y, f32 z, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, s32 wrap, f32 left, f32 y, f32 z, f32 right, f32 width, u32 color, s32 fontKind, const char *text);

typedef struct YesNoDialog {
    void *models[21];
    StoryVec3 modelPos[4]; /* 0x054 */
    u8 unk84[0x14];
    s32 ready;             /* 0x098 */
    StoryVec3 textPos[4];  /* 0x09C */
    StoryVec3 textSize[4]; /* 0x0CC */
    s32 fontSize[4];       /* 0x0FC */
    s32 textAlign[4];      /* 0x10C */
    void *texts[4];        /* 0x11C */
    void *buttonGuide;     /* 0x12C */
    f32 wideScale;         /* 0x130 */
} YesNoDialog;

/* Draws the yes/no dialog when visible is not 0: the models, the texts of the two buttons and the message, then
 * the button guide. */
void MenuDialogYesNo_Draw(YesNoDialog *self, void *layer, s32 visible) {
    f32 mtx[3][4];
    StoryVec3 scale;
    s32 i;

    if (visible != 0) {
        if (self->ready != 0) {
            for (i = 0; i < 4; i++) {
                Mtx34_ctor(mtx);
                /* Put the model in place and narrow it for a 16:9 picture. */
                Mtx34_SetTrans(mtx, &self->modelPos[i]);
                /* The message window (2) keeps its width on a 16:9 picture. */
                if (i != 2) {
                    scale.x = self->wideScale;
                    scale.y = 1.0f;
                    scale.z = 1.0f;
                    Mtx34_Scale(mtx, &scale);
                }
                /* Model 3 only marks a place; the button guide draws there. */
                if (i != 3) {
                    Model_DrawMtx(self->models[i], layer, mtx, NULL);
                }
                dtor_8001DA74(mtx, -1);
            }
        }
        for (i = 0; i < 4; i++) {
            if (self->texts[i] != NULL) {
                /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
                if (self->textAlign[i] == 0) {
                    FontMgr_AddText(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textPos[i].y,
                                    self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
                } else if (self->textAlign[i] == 2) {
                    f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                    FontMgr_PrintAlignedZ(gFontMgr, 1, left, self->textPos[i].z, self->textPos[i].y,
                                          left + self->textSize[i].x, self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
                }
            }
        }
        CButtonGuide_Draw(self->buttonGuide);
    }
}
