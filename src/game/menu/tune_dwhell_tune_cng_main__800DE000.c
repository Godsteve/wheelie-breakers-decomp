/* game/menu/tune_dwhell_tune_cng_main__800DE000.c: CDwhellTuneCngView_PlayArrow. Belongs to game/menu/tune_dwhell_tune_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DE000 size 0x60 likely: plays left/right arrow anim | live: ran only where expected */
#include "wb/menu.h"

typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct CngViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims;
    /* 0xC */ s32 animCount;
} CngViewPart; /* size 0x10 */

typedef struct DwhellTuneCngView {
    /* 0x00 */ void *menuData;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *frameModel;
    /* 0x0C */ Vec3f *framePos;
    /* 0x10 */ CngViewPart parts[4]; /* arrows, then one gauge per parameter */
    /* 0x50 */ CTextPaneSet *panes;
    /* 0x54 */ const char *paramNames[3];
    /* 0x60 */ u8 unk60[8];
    /* 0x68 */ const char *bikeNames[18];
    /* 0xB0 */ const char *bikeName;
    /* 0xB4 */ u8 unkB4[0xC];
    /* 0xC0 */ Vec3f scale;
    /* 0xCC */ void *preview;
    /* 0xD0 */ void *res;
    /* 0xD4 */ CButtonGuide *buttonGuide;
} DwhellTuneCngView; /* size 0xD8 */

typedef struct BikeParam {
    /* 0x0 */ s16 speed;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 cardCount;
    /* 0xA */ s16 unkA;
} BikeParam;
/* Plays the animation of the arrow after a cursor move: direction 0 = left, 1 = right. Other values are
 * ignored. */
void CDwhellTuneCngView_PlayArrow(DwhellTuneCngView *self, u32 direction) {
    if (direction < 2) {
        Anm *anim = self->parts[0].anims[(u8)direction];

        Anm_Restart(anim);
        Model_SetAnim(self->parts[0].model, Anm_GetObj(anim));
    }
}
