/* game/menu/matchup_match_up_entry__801121B8.c: CMatchUpEntry_DrawEntryComplete. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 801121B8 size 0xB0 tested: live test: Code: it is called only for player state 5. The prompt (joinText) is drawn in state 0 by CMatchUpEntry_Draw itself. The text 'Entry Complete' exists in memory. | was CMatchUpEntry_DrawEntry */
#include "wb/menu.h"

s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1);
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

typedef struct MatchUpEntryWindow {
    void *model;
    CTextPaneSet *panes;
} MatchUpEntryWindow;

typedef struct MatchUpEntryPlayer {
    u8 unk0[8];
    MatchUpEntryWindow *window;
    u8 unkC[0x10];
    CButtonGuide *guide;
} MatchUpEntryPlayer;

typedef struct CMatchUpEntry {
    u8 unk0[0x178];
    char *entryText;
    char *readyText;
    u8 unk180[0x10C];
    Vec3f scale;
} CMatchUpEntry;

/* Draws the panel of a player who has joined (state 5) with the text "Entry Complete" and the button help. */
void CMatchUpEntry_DrawEntryComplete(CMatchUpEntry *self, MatchUpEntryPlayer *player) {
    CTextPaneSet *panes;
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    MatchUpEntryWindow *window = player->window;

    panes = window->panes;
    if (panes != NULL) {
        Mtx34 mtx;
        Mtx34_ctor(&mtx);
        /* the window */
        Mtx34_SetTrans(&mtx, &panes->pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(window->model, layer, &mtx, 0);
        Mtx34_dtor(&mtx, -1);
    }
    CTextPane_DrawText(CTextPaneSet_GetPane(window->panes, 0), self->entryText, 0, -1);
    CButtonGuide_Draw(player->guide);
}
