/* game/menu/tune_dwhell_tune_cng_main_part3.c  0x800DDE78-0x800DE000. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DDE78 size 0x188 tested: bike preview load, three gauge anims value/20 | live: forced screen with 4 bikes: bike id 2 showed another runner and other gauge lengths; off: cursor 3 but bike and gauges stay */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
void CRidePreview_SetBike(void *self, s32 view, s16 bike, s16 colour);

/* a parameter is 0 to 20, the gauge animation has 100 frames */
static inline f32 GetGaugeFrame(s32 value) {
    f32 frame = value / 20.0f;
    frame *= 100.0f;
    return frame;
}

/* Shows a Duel Runner in the "change Duel Runner" view: 3D preview, three value bars and name. customName is
 * used for a runner without a fixed name. riderId is passed to the preview as its colour value; characterId is
 * not used. */
void CDwhellTuneCngView_SetBike(DwhellTuneCngView *self, s16 bikeId, s16 characterId, s16 riderId, BikeParam *param, const char *customName) {
    CRidePreview_SetBike(self->preview, 0, bikeId, riderId);
    if (param != NULL) {
        /* a value of 20 fills the bar (frame 100) */
        f32 frame0 = GetGaugeFrame(param->speed);
        f32 frame1 = GetGaugeFrame(param->unk2);
        f32 frame2 = GetGaugeFrame(param->unk4);

        /* one bar for each value */
        Anm_SetFrame(self->parts[1].anims[0], frame0);
        Model_SetAnim(self->parts[1].model, Anm_GetObj(self->parts[1].anims[0]));
        Anm_SetFrame(self->parts[2].anims[0], frame1);
        Model_SetAnim(self->parts[2].model, Anm_GetObj(self->parts[2].anims[0]));
        Anm_SetFrame(self->parts[3].anims[0], frame2);
        Model_SetAnim(self->parts[3].model, Anm_GetObj(self->parts[3].anims[0]));
    }
    /* fixed name, or the name given by the player */
    self->bikeName = self->bikeNames[bikeId];
    if (self->bikeName == NULL) {
        self->bikeName = customName;
    }
}
#pragma pop
