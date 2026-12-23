/* game/race2/race_hud_race_card_hud_part5.c  0x800842E4-0x80084930. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 Anm_IsEnd(Anm *self);
s32 RaceCardHud_IsNoticeStateEnd(RaceCardHud *self, s32 arg1);

/* 800842E4 size 0x164 tested: 0 none, 1 in, 2 out | live: off: the notice card (Tremendous Fire) is not shown */
#pragma push
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);

#pragma dont_inline off
#pragma inline_depth(8)
/* plays one of the five animations of a notice card from the start */
static inline void CardHud_PlayNoticeAnm(RaceCardHud *self, s32 slot, s32 anm) {
    s32 index = slot * 5 + anm;

    if (self->noticeAnm[index] != NULL) {
        Anm_Restart(self->noticeAnm[index]);
        Model_SetAnim((&self->noticeModel)[slot], Anm_GetObj(self->noticeAnm[index]));
    }
}

/* Sets the state of the notice card: 1 plays animations 0 and 1, 2 plays animations 2 and 3, everything else
 * hides it. */
void RaceCardHud_SetNoticeState(RaceCardHud *self, s32 slot, s32 state) {
    switch (state) {
    case 1:
        (&self->noticeState)[slot] = 1;
        CardHud_PlayNoticeAnm(self, slot, 0);
        CardHud_PlayNoticeAnm(self, slot, 1);
        break;
    case 2:
        (&self->noticeState)[slot] = 2;
        CardHud_PlayNoticeAnm(self, slot, 2);
        CardHud_PlayNoticeAnm(self, slot, 3);
        break;
    default:
        (&self->noticeState)[slot] = 0;
        break;
    }
}
#pragma pop

/* 80084448 size 0x98 tested: end test of the notice anim | live: returns 0: the notice card stays for ever */
s32 RaceCardHud_IsNoticeStateEnd(RaceCardHud *self, s32 arg1) {
    s32 temp_r0;
    s32 var_r7;

    var_r7 = 0;
    temp_r0 = M2C_FIELD(&self->file0[arg1], s32 *, 0x4A0);
    switch (temp_r0) {                              /* irregular */
    case 0:
        var_r7 = 1;
        break;
    case 1:
        var_r7 = Anm_IsEnd(M2C_FIELD(&self->file0[(arg1 * 5) + 1], Anm **, 0x3C4));
        break;
    case 2:
        var_r7 = Anm_IsEnd(M2C_FIELD(&self->file0[(arg1 * 5) + 3], Anm **, 0x3C4));
        break;
    }
    return var_r7;
}

/* 800844E0 size 0x450 proven: draws name and scrolling description */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
extern "C" {
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
/* one text field of a layout file */
struct CTextPane {
    Vec3f pos; /* 0x0 */
    Vec3f scale; /* 0xC */
    s32 align; /* 0x18 */
    s32 fontSize; /* 0x1C */
    char name[0x40]; /* 0x20 */
    s32 nameLength; /* 0x60 */
    CTextPane();
}; /* size 0x64 */
extern void *gFontMgr;
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34f *self, const Vec3f *scale);
void Mtx34_dtor(Mtx34f *self, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34f *mtx, void *scaleVec);
void *CTextPaneSet_GetPane(void *self, u32 index);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);
void FontMgr_BeginClip(void *self);
void FontMgr_AddClipRange(void *self, s32 x, s32 y, s32 w, s32 h);

/* Draws the text of the chosen card: its name, and the description, which first stands still and, when it is too
 * long, then scrolls to the left. */
void RaceCardHud_DrawCardText(RaceCardHud *self, void *layer) {
    if (self->textState != 0) {
        Mtx34f mtx;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, (Vec3f *) self->layout828);
        /* Background of the name, then the name itself. */
        if (self->layoutKind != 2) {
            Mtx34_Scale(&mtx, &self->scale);
        }
        Model_DrawMtx(self->model114, layer, &mtx, 0);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->layout828, 0), (const char *)self->nameText, 0, -1);
        /* Only some layouts have a field for the description. */
        if (self->layout830 != NULL) {
            CTextPane pane = *(CTextPane *) CTextPaneSet_GetPane(self->layout830, 0);

            Mtx34_SetTrans(&mtx, (Vec3f *) self->layout830);
            Model_DrawMtx(self->model110, layer, &mtx, 0);
            if (self->layoutKind == 1) {
                FontMgr_BeginClip(gFontMgr);
            }
            if (self->textState == 1) {
                /* waiting: the text stands at the left edge */
                f32 right = CTextPane_DrawText(&pane, (const char *)self->textBuf, 0, -1);

                /* Remember how far the text reaches past the right edge, and the start of the scrolling. */
                self->unk614 = right - self->unk60C;
                self->textScroll = -self->unk60C + pane.pos.x;
            } else if (self->textState == 2) {
                /* scrolling */
                pane.pos.x = self->unk60C + self->textScroll;
                if (CTextPane_DrawText(&pane, (const char *)self->textBuf, 0, -1) <= self->unk608) {
                    /* The end of the text has passed the left edge. */
                    self->unk61C = 1;
                }
            }
            if (self->layoutKind == 1) {
                /* Cut the text off outside its field (315 wide). */
                FontMgr_AddClipRange(gFontMgr, self->unk608, pane.pos.z, 315, pane.scale.z);
            }
        }
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
#pragma pop
