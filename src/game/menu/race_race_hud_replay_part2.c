/* game/menu/race_race_hud_replay_part2.c  0x80118914-0x801189BC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CTextPaneSet_GetPane(CTextPaneSet *self, u32 arg1);
f32 CTextPane_DrawText(CTextPane *self, s32 arg1, s32 arg2, s32 arg3);
void RaceReplayHud_Draw(void *arg0);
void RaceReplayHud_Reset(void);
void RaceReplayHud_SetVisible(void *arg0, s32 arg1);
void RaceReplayHud_Start(void *arg0);
void RaceReplayHud_Update(void);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern s32 *g_sceneManager;

/* 80118914 size 0x4 guess: empty | live: ran only where expected */
void RaceReplayHud_Reset(void) {

}

/* 80118918 size 0xC tested: clears flag | live: runs at each restart; called with the "Replay" text shown: text gone, +4 = 0 */
void RaceReplayHud_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
}

/* 80118924 size 0x4 guess: empty | live: ran only where expected */
void RaceReplayHud_Update(void) {

}

/* 80118928 size 0x68 proven: text only */
void RaceReplayHud_Draw(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0) != 0) {
        SceneManager_GetLayer(g_sceneManager, 0x12);
        if ((s32) M2C_FIELD(arg0, s32 *, 4) != 0) {
            CTextPane_DrawText(CTextPaneSet_GetPane(M2C_FIELD(arg0, CTextPaneSet **, 0xC), 0U), M2C_FIELD(arg0, s32 *, 8), 0, -1);
        }
    }
}

/* 80118990 size 0x2C proven: flag 0 or 1 */
void RaceReplayHud_SetVisible(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 4) = 0;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 4) = 1;
        return;
    }
}
