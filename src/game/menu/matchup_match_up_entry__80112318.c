/* game/menu/matchup_match_up_entry__80112318.c: CMatchUpEntry_DrawMessage. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80112318 size 0x138 proven: message dialog with player number model */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
/* one player that connects (CMatchUpMain) */
typedef struct MatchUpRecord {
    u8 unk0[8];
    s32 pad;                    /* 0x08 */
    u8 unkC[4];
    const char *message;        /* 0x10 */
} MatchUpRecord;

typedef struct MessageDialog {
    u8 unk0[0x34];
    VEC3 pos;                   /* 0x34 */
} MessageDialog;

typedef struct CMatchUpEntry {
    u8 unk0[0x138];
    void *numberModel;          /* 0x138: the player number */
    u8 unk13C[4];
    void **numberAnims;         /* 0x140 */
    u8 unk144[0x104];
    MatchUpRecord **messageOwner; /* 0x248: set while a message is shown */
    u8 unk24C[0x40];
    VEC3 numberScale;           /* 0x28C */
    u8 unk298[0xB0];
    MessageDialog *dialog;      /* 0x348 */
} CMatchUpEntry;

extern void *g_sceneManager;
extern const VEC3 lbl_802A7D20; /* number model relative to the dialog */

void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *self, s32 index);
void MenuDialogOk_SetMessage(MessageDialog *self, const char *message);
void MenuDialogOk_Draw(MessageDialog *self, void *layer, s32 withFrame);
void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *pos);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const VEC3 *scale);

/* Draws the message for one player, for example about his Wii Remote, together with the number of his
 * controller. Does nothing if no message is open. */
void CMatchUpEntry_DrawMessage(CMatchUpEntry *self) {
    if (self->messageOwner != NULL) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        MatchUpRecord *record = *self->messageOwner;

        MenuDialogOk_SetMessage(self->dialog, record->message);
        MenuDialogOk_Draw(self->dialog, layer, 1);
        VEC3 pos;
        /* the number stands at a fixed distance from the window; its animation frame is the controller number */
        memcpy(&pos, &self->dialog->pos, sizeof(VEC3));
        Anm_SetFrame(self->numberAnims[0], (f32)record->pad);
        Model_SetAnim(self->numberModel, Anm_GetObj(self->numberAnims[0]));
        Mtx34 mtx;
        Mtx34_ctor(&mtx);
        pos += lbl_802A7D20;
        Mtx34_SetTrans(&mtx, &pos);
        Mtx34_Scale(&mtx, &self->numberScale);
        Model_DrawMtx(self->numberModel, layer, &mtx, NULL);
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
