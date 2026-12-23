extern void *gFontMgr;

typedef struct OkDialog {
    void *models[13]; /* 0x000 */
    StoryVec3 modelPos[3]; /* 0x034 */
    u8 unk58[0x10];
    u8 showTitle; /* 0x068 */
    u8 unk69[0x3];
    s32 ready; /* 0x06C */
    StoryVec3 textPos[3]; /* 0x070 */
    StoryVec3 textSize[3]; /* 0x094 */
    s32 fontSize[3]; /* 0x0B8 */
    s32 textAlign[3]; /* 0x0C4: 0 left, 2 centre */
    const char *texts[4]; /* 0x0D0 */
    const char *title; /* 0x0E0 */
    void *buttonGuide; /* 0x0E4 */
    f32 wideScale; /* 0x0E8 */
} OkDialog;

#pragma cplusplus on
extern "C" {
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Mtx34_dtor(void *mtx, s32 flag);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
f32 FontMgr_AddText(void *self, s32 wrap, f32 x, f32 y, f32 z, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, s32 wrap, f32 left, f32 y, f32 z, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *guide);

/* Draws the one-button dialog: models first, then the texts, then the button guide. showButton only
 * switches the button guide on; the button itself depends on +68. */
void MenuDialogOk_Draw(OkDialog *self, void *layer, s32 showButton) {
    if (self->ready) {
        for (s32 i = 0; i < 3; i++) {
            /* Model 0 is the button, 1 the window and 2 the button help; 0 and 2 can be off. */
            u32 visible = 1;

            if (i == 0) {
                visible = self->showTitle;
            } else if (i == 2) {
                visible = showButton;
            }
            if (visible == 1) {
                f32 mtx[3][4];
                StoryVec3 scale;

                Mtx34_ctor(mtx);
                /* Put the model in place and narrow it for a 16:9 picture. */
                Mtx34_SetTrans(mtx, &self->modelPos[i]);
                /* The window itself is not narrowed on a 16:9 picture. */
                if (i != 1) {
                    scale.x = self->wideScale;
                    scale.y = 1.0f;
                    scale.z = 1.0f;
                    Mtx34_Scale(mtx, &scale);
                }
                /* Model 2 only marks a place; the button guide draws there. */
                if (i != 2) {
                    Model_DrawMtx(self->models[i], layer, mtx, NULL);
                }
                Mtx34_dtor(mtx, -1);
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (i == 0) {
            /* Text 0 is the text of the button (+E0). */
            if (self->showTitle && self->title != NULL) {
                if (self->textAlign[i] == 0) {
                    FontMgr_AddText(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textPos[i].y, self->textSize[i].x, -1,
                                    self->fontSize[i], self->title);
                } else if (self->textAlign[i] == 2) {
                    f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                    FontMgr_PrintAlignedZ(gFontMgr, 1, left, self->textPos[i].z, self->textPos[i].y, left + self->textSize[i].x,
                                          self->textSize[i].x, -1, self->fontSize[i], self->title);
                }
            }
        /* The other texts. The left-aligned case looks at the alignment of the text before (i - 1). */
        } else if (self->texts[i] != NULL) {
            if (self->textAlign[i - 1] == 0) {
                FontMgr_AddText(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textPos[i].y, self->textSize[i].x, -1,
                                self->fontSize[i], self->texts[i]);
            } else if (self->textAlign[i] == 2) {
                f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                FontMgr_PrintAlignedZ(gFontMgr, 1, left, self->textPos[i].z, self->textPos[i].y, left + self->textSize[i].x,
                                      self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
            }
        }
    }
    if (showButton) {
        CButtonGuide_Draw(self->buttonGuide);
    }
}
}
#pragma cplusplus reset
