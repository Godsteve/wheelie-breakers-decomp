/* game/menu/matchup_match_up_entry__80111A6C.c: CMatchUpEntry_Draw. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80111A6C size 0x2DC proven: panel per player by state */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
typedef struct MatchUpDataGroup {
    const char **names;
    s32 count;
} MatchUpDataGroup;

typedef struct EntryRecord {
    u8 isGoodData;              /* the profile of the remote was read */
    u8 isJoined;
    s8 group;                   /* chosen save data: group and place in the group */
    s8 item;
    s8 slot;
    u8 unk5[3];
    s32 pad;                    /* 0x08 */
    s32 readState;              /* 0x0C */
    const char *message;        /* 0x10 */
    union {
        void **profile;         /* first name of the first group */
        MatchUpDataGroup groups[3]; /* 0x14 remote, used slots, active slot */
    } data;
} EntryRecord;

typedef struct EntryWindow {
    void *model;
    CTextPaneSet *panes;        /* the first pane gives the place of the model */
    void **anims;
} EntryWindow;

typedef struct EntryPlayer {
    EntryRecord *record;
    EntryWindow *panel;         /* 0x04 */
    EntryWindow *window;        /* 0x08 */
    EntryWindow *dataWindow;    /* 0x0C */
    EntryWindow *number;        /* 0x10 */
    void *unk14;
    CButtonGuide *guide;        /* 0x18 */
    void *unk1C;
    u8 state;                   /* 0x20 */
} EntryPlayer;

typedef struct EntryDialog {
    u8 unk0[0x34];
    Vec3f pos;                  /* 0x34 */
    u8 unk40[0x28];
    u8 unk68;
} EntryDialog;

typedef struct MatchUpEntry {
    u8 phase;                   /* 2 join, 3 read remotes, 4 choose data, 5 done */
    u8 unk1[0x127];
    void *dialogModel;          /* 0x128 */
    u8 unk12C[0x1C];
    EntryWindow title;          /* 0x148 */
    const char *texts[7];       /* 0x154 */
    const char *joinText;       /* 0x170 */
    u8 unk174[0x1C];
    const char *readingText;    /* 0x190 */
    u8 unk194[0x24];
    EntryPlayer players[4];     /* 0x1B8 */
    EntryPlayer *messagePlayer; /* 0x248 */
    s32 unk24C;
    s32 playerCount;            /* 0x250 */
    u8 unk254[0x38];
    Vec3f scale;                /* 0x28C */
    EntryRecord records[4];     /* 0x298 */
    EntryDialog *dialog;        /* 0x348 */
    s32 unk34C;
    s32 joinedCount;            /* 0x350 */
    u8 isCancelled;             /* 0x354 */
    u8 isDecided;
} MatchUpEntry;

extern void *g_sceneManager;
extern void *gMenuData;
void CMatchUpEntry_DrawDataPanel(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_DrawEntryComplete(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_DrawReadyPanel(MatchUpEntry *self, EntryPlayer *player);
void CMatchUpEntry_DrawMessage(MatchUpEntry *self);

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const Vec3f *scale);
void *SceneManager_GetLayer(void *self, s32 layer);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void MenuData_Draw(void *self);
void MenuDialogOk_Draw(void *self, void *layer, s32 mode);

static inline void DrawWindow(MatchUpEntry *self, EntryPlayer *player) {
    CTextPaneSet *panes;
    EntryWindow *window;
    void *layer;
    layer = SceneManager_GetLayer(g_sceneManager, 18);
    window = player->panel;
    panes = window->panes;

    if (panes != NULL) {
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, &panes->pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(window->model, layer, &mtx, NULL);
        Mtx34_dtor(&mtx, -1);
    }
}

static inline void DrawNumber(MatchUpEntry *self, EntryPlayer *player) {
    void *layer;
    layer = SceneManager_GetLayer(g_sceneManager, 18);
    EntryWindow *window = player->number;
    CTextPaneSet *panes = window->panes;

    if (panes != NULL) {
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, &panes->pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(window->model, layer, &mtx, NULL);
        Mtx34_dtor(&mtx, -1);
    }
}

static inline void DrawModel(MatchUpEntry *self, void *&model, void *layer, const Vec3f *pos) {
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, pos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(model, layer, &mtx, NULL);
    Mtx34_dtor(&mtx, -1);
}

/* Draws the match-up entry screen: common background, one panel per player depending on his state, the
 * controller numbers and an open message. */
void CMatchUpEntry_Draw(MatchUpEntry *self) {
    MenuData_Draw(gMenuData);
    s32 hasMessage = 0;
    for (s32 i = 0; i < 4; i++) {
        if (i < self->playerCount) {
            EntryPlayer *player = &self->players[i];

            /* 0 not joined, 1 joining, 2 reading, 5 joined, 6 choosing data, 8 ready */
            switch (player->state) {
            case 0:
                CTextPane_DrawText(CTextPaneSet_GetPane(player->panel->panes, 1), self->joinText, 0, -1);
                DrawWindow(self, player);
                break;
            case 1:
                DrawWindow(self, player);
                break;
            /* done with reading or waiting for a message: only the number is drawn */
            case 3:
            case 4:
            case 7:
                break;
            case 2:
                hasMessage = 1;
                break;
            case 6:
                CMatchUpEntry_DrawDataPanel(self, player);
                break;
            case 5:
                CMatchUpEntry_DrawEntryComplete(self, player);
                break;
            case 8:
                CMatchUpEntry_DrawReadyPanel(self, player);
                break;
            }
            DrawNumber(self, player);
        }
    }
    /* "please wait" window while Wii Remotes are being read */
    switch (self->phase) {
    case 3:
        if (hasMessage) {
            void *layer = SceneManager_GetLayer(g_sceneManager, 18);

            MenuDialogOk_Draw(self->dialog, layer, 0);
            Vec3f *pos = &self->dialog->pos;
            DrawModel(self, self->dialogModel, layer, pos);
        }
        break;
    }
    /* message for a single player */
    if (!hasMessage) {
        CMatchUpEntry_DrawMessage(self);
    }
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    DrawModel(self, self->title.model, layer, &self->title.panes->pos);
}
}
#pragma cplusplus reset
