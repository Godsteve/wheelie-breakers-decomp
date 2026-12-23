/* game/menu/matchup_match_up_entry__80112034.c: CMatchUpEntry_DrawDataPanel. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80112034 size 0x184 proven: source label and deck name */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

void Mtx34_ctor(Mtx34 *self);
void dtor_8001DA74(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, void *pass);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CButtonGuide_Draw(CButtonGuide *self);

typedef struct MatchUpDataGroup {
    const char **names;
    s32 count;
} MatchUpDataGroup;

/* save data that a player can choose: group 0 to 2, item in the group */
typedef struct MatchUpDataSelect {
    u8 isRemoteRead;
    u8 unk1;
    s8 group;
    s8 item;
    u8 unk4[0x10];
    MatchUpDataGroup groups[3]; /* 0x14 */
} MatchUpDataSelect;

typedef struct EntryWindow {
    void *model;
    CTextPaneSet *panes;
} EntryWindow;

typedef struct EntryPlayer {
    MatchUpDataSelect *select;
    void *panel;
    EntryWindow *window;        /* 0x08 */
    EntryWindow *dataWindow;    /* 0x0C */
    void *number;
    void *unk14;
    CButtonGuide *guide;        /* 0x18 */
} EntryPlayer;

typedef struct MatchUpEntry {
    u8 unk0[0x154];
    const char *texts[18];      /* 0x154 */
    const char *noDataText;     /* 0x19C */
    u8 unk1A0[0xEC];
    Vec3f scale;                /* 0x28C */
} MatchUpEntry;

/* Draws the panel in which a player chooses his data: window and arrows, the kind of data as title, its name and the
 * button help. For a Wii Remote without good data a "no data" text stands in place of the name. */
void CMatchUpEntry_DrawDataPanel(MatchUpEntry *self, EntryPlayer *player) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    MatchUpDataSelect *select = player->select;
    EntryWindow *window;
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    /* the window with the data, then the pair of arrows */
    window = player->window;
    if (window->panes != NULL) {
        Mtx34_SetTrans(&mtx, &window->panes->pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(window->model, layer, &mtx, 0);
    }
    window = player->dataWindow;
    if (window->panes != NULL) {
        Mtx34_SetTrans(&mtx, &window->panes->pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(window->model, layer, &mtx, 0);
    }

    /* text numbers of the titles: Wii Remote, save slot, current game */
    s32 titles[3] = {6, 12, 13};
    s32 group = select->group;
    const char *name = select->groups[group].names[select->item];
    const char *text = NULL;
    s32 isEmpty = 0;
    /* Wii Remote without good data */
    if (select->group == 0 && !select->isRemoteRead) {
        isEmpty = 1;
        text = self->noDataText;
    }
    if (!isEmpty) {
        text = name;
    }
    CTextPane_DrawText(CTextPaneSet_GetPane(window->panes, 2), self->texts[titles[group]], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(window->panes, 0), text, 0, -1);
    CButtonGuide_Draw(player->guide);
    dtor_8001DA74(&mtx, -1);
}
}
#pragma cplusplus reset
