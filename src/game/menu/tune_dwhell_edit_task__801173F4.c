/* game/menu/tune_dwhell_edit_task__801173F4.c: CDWhellEditView_Reset. Belongs to game/menu/tune_dwhell_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 801173F4 size 0x348 proven: list of 0xc entries; title "Duel Runner Design" */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;
typedef struct CDWhellEditView {
    void *models[8];            /* 0x00 four rows, the scroll bar and others */
    void *layoutModels[8];
    Anm *anims[9];             /* 0x40 two per row, then the scroll bar */
    void *res;
    Vec3f modelPos[8];
    u8 unkC8[8];
    s32 rowState[4];
    s32 row;                    /* row of the cursor */
    s32 visible;
    Vec3f textPos[100];
    Vec3f textSize[100];
    s32 fontSize[100];
    s32 textAlign[100];
    const char *texts[100];
    s32 top;                    /* first shown item */
    s32 itemCount;
    s32 selected;
    CButtonGuide *guide;
    f32 widthScale;
    s32 index;                  /* position of the scroll bar */
    CNewMark *newMarks[4];
    u8 isNew[45];
} CDWhellEditView;
typedef struct SaveSlot {
    u8 unk0[0x3A4];
    s16 selected[2];            /* 0x3A4 chosen costume, 0x3A6 chosen Duel Runner */
    u8 unk3A8[0x608];
    s16 itemCount[2];           /* 0x9B0 costumes, 0x9B2 Duel Runners */
    u8 unk9B4[0x18];
    s32 newFlags[4];            /* 0x9CC two words of bits for each kind */
} SaveSlot;
typedef struct TextId {
    s32 file;
    s32 group;
    s32 id;
} TextId;
typedef struct TextIdTable {
    TextId ids[100];
} TextIdTable;
extern const TextIdTable lbl_8025DC18;
extern void *gGameData;
extern void *gTextData;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(void *gameData);
const char *TextData_GetText(void *textData, s32 file, s32 group, s32 id);
void MenuData_SetHelpText(void *menuData, const char *text);
void Anm_Restart(Anm *anm);
void Anm_Stop(Anm *anm);
void Anm_SetRate(Anm *anm, f32 rate);
void Anm_SetFrame(Anm *anm, f32 frame);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);
void *operator_new(u32 size, s32 heap);
CNewMark *CNewMark_ctor(CNewMark *self, void *menuData);
void *memset(void *dst, s32 value, u32 size);

/* Puts the Duel Runner design list in its start state: the texts, the cursor on the runner chosen in the save
 * slot, the scroll bar, and the NEW marks. */
void CDWhellEditView_Reset(CDWhellEditView *self) {
    SaveSlot *slot;
    s32 top;
    s32 index;
    s32 count;

    self->selected = 0;
    self->top = 0;
    self->itemCount = 12;
    self->row = 0;
    /* all four rows start with their normal (not chosen) animation at its last frame */
    for (s32 i = 0; i < 4; i++) {
        self->rowState[i] = 0;
        Anm_Restart(self->anims[i * 2]);
        Model_SetAnim(self->models[i], Anm_GetObj(self->anims[i * 2]));
        Anm_SetFrame(self->anims[i * 2], (f32)self->anims[i * 2]->length);
    }
    /* every animation stands still at its last frame */
    for (s32 i = 0; i < 9; i++) {
        Anm_SetFrame(self->anims[i], (f32)self->anims[i]->length);
        Anm_Stop(self->anims[i]);
        Anm_SetRate(self->anims[i], 0.0f);
    }
    {
        /* 100 texts, found by file, group and number */
        TextIdTable table = lbl_8025DC18;

        for (s32 i = 0; i < 100; i++) {
            self->texts[i] = TextData_GetText(gTextData, table.ids[i].file, table.ids[i].group, table.ids[i].id);
        }
    }
    self->visible = 1;
    MenuData_SetHelpText(gMenuData, self->texts[0]);
    slot = GameData_GetActiveSlot(gGameData);
    self->itemCount = slot->itemCount[1];
    /* four rows are visible: the list never scrolls past the last four entries */
    top = self->itemCount - 4;
    self->selected = slot->selected[1];
    if (top < slot->selected[1]) {
        self->top = top;
        self->row = slot->selected[1] - top;
        self->index = slot->selected[1];
    } else {
        self->index = self->top = slot->selected[1];
        self->row = 0;
    }
    index = self->index;
    count = self->itemCount;
    /* place the scroll bar: frame 0 is the top and frame 99 the bottom of the list */
    if (index == 0 || count == 0) {
        Anm_SetFrame(self->anims[8], 0.0f);
    } else {
        Anm_SetFrame(self->anims[8], 99.0f * ((f32)index / (f32)(count - 1)));
    }
    memset(self->isNew, 0, 45);
    for (s32 i = 0; i < 45; i++) {
        /* the "new" bits of the runners start at the third word; only the low 6 bits of the shift count matter */
        s32 word = i / 32 + 2;

        if ((1 << (i - word * 32)) & slot->newFlags[word]) {
            self->isNew[i] = 1;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        /* one NEW mark for each visible row */
        CNewMark *mark = (CNewMark *)operator_new(0x34, 1);

        if (mark != NULL) {
            mark = CNewMark_ctor(mark, gMenuData);
        }
        self->newMarks[i] = mark;
    }
}
}
#pragma cplusplus reset
