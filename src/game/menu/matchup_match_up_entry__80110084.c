/* game/menu/matchup_match_up_entry__80110084.c: CMatchUpEntry_Init. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80110084 size 0xF0 proven: player count +250, widescreen scale */
#include "wb/menu.h"

extern u8 *g_graphics;

typedef struct CMatchUpEntry {
    u8 unk0[8];
    void *pads[8];
    u8 players[4][0x44];        /* 0x28 */
    void *windows[4];           /* 0x138 */
    void *unk148[2];
    u8 unk150[4];
    u8 texts[0x50];             /* 0x154 */
    u8 unk1A4[0xA4];
    s32 unk248;
    s32 unk24C;
    void *menuCommon;           /* 0x250 */
    u8 unk254[0x14];
    s32 unk268;
    u8 unk26C[0x20];
    Vec3f scale;                /* 0x28C */
    u8 unk298[0xB0];
    s32 unk348;
    s32 unk34C;
    s32 unk350;
    u8 unk354;
    u8 unk355;
} CMatchUpEntry;

/* Sets the start values of the match-up entry screen: all lists empty, and a width of 3/4 on wide screens.
 * menuCommon is the common menu data. */
void CMatchUpEntry_Init(CMatchUpEntry *self, void *menuCommon) {
    self->menuCommon = menuCommon;
    self->unk355 = 0;
    self->unk268 = 0;
    self->unk348 = 0;
    self->unk354 = 0;
    self->unk24C = 0;
    self->unk350 = 0;
    self->unk34C = 1;
    memset(self->unk298, 0, sizeof(self->unk298));
    memset(self->players, 0, sizeof(self->players));
    memset(self->pads, 0, sizeof(self->pads));
    memset(self->texts, 0, sizeof(self->texts));
    memset(self->unk148, 0, sizeof(self->unk148));
    memset(self->windows, 0, sizeof(self->windows));
    /* byte 0x18 = wide screen */
    if (g_graphics[0x18] != 0) {
        f32 width = 0.75f;
        self->scale.z = 1.0f;
        self->scale.x = width;
        self->scale.y = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    self->unk248 = 0;
}
