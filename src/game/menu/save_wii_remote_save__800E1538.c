/* game/menu/save_wii_remote_save__800E1538.c: CWiiRemoteSaveView_SetSlotEnabled. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1538 size 0x78 tested: slot anim 0 frame | live: slot 2: the third remote becomes white; off: the connected remote is grey */
#include "wb/menu.h"

typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

/* a model with the text pane that gives its place and its animations */
typedef struct ViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims; /* 0 enabled, 1 disabled */
    /* 0xC */ s32 animCount;
} ViewPart; /* size 0x10 */

typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ ViewPart parts[6]; /* four slots, progress, cursor */
} RemoteSaveView;

void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Model_SetAnim(void *model, void *anmObj);

/* Shows the picture of a Wii Remote as connected: animation 0 at its last frame. */
void CWiiRemoteSaveView_SetSlotEnabled(RemoteSaveView *self, u8 slot) {
    ViewPart *part = &self->parts[slot];
    Anm *anim = part->anims[0];

    Anm_SetFrame(anim, anim->length);
    Model_SetAnim(part->model, Anm_GetObj(anim));
}
