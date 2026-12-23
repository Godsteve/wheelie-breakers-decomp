/* game/menu/save_wii_remote_save__800E1100.c: CWiiRemoteSaveView_Release. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1100 size 0x190 proven: frees models */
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
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
extern void *gMenuData;
extern void *gTextData;

void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void operator_delete_array(void *ptr);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void __destroy_new_array(void *array, void *dtor);
void *MenuData_GetFile(void *menuData, s32 index);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *G3dResource_ctor(void *self, void *file);
void G3dResource_dtor(void *self, s32 flag);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *model, void **texture);
void Model_BindAllTextures(void *model, void *res);
void Model_SetZTest(void *model, s32 enabled);
s32 Model_FindNode(void *model, const char *name, void **node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(Anm *self);
void Anm_SetRate(Anm *self, f32 rate);
void *CTextPaneSet_ctor(void *self);
void *CTextPaneSet_dtor(void *self, s32 flag);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, void **node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
void *CButtonGuide_ctor(void *self, s32 kind, void *menuData);
void *CButtonGuide_dtor(CButtonGuide *self, s32 flag);
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos);
void CButtonGuide_SetWide(CButtonGuide *self, s32 wide);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* a model with the text pane that gives its place and its animations */
typedef struct ViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims;
    /* 0xC */ s32 animCount;
} ViewPart; /* size 0x10 */
typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ ViewPart parts[6]; /* four slots, progress, cursor */
    /* 0x68 */ ViewPart numbers[4];
    /* 0xA8 */ CTextPaneSet *panes;
    /* 0xAC */ u8 unkAC;
    /* 0xAD */ u8 cursorVisible;
    /* 0xAE */ u8 progressVisible;
    /* 0xAF */ u8 unkAF;
    /* 0xB0 */ Vec3f progressPos;
    /* 0xBC */ u8 unkBC[8];
    /* 0xC4 */ CButtonGuide *buttonGuide;
    /* 0xC8 */ Vec3f scale;
    /* 0xD4 */ void *res;
} RemoteSaveView;
/* Frees all parts of the "write to Wii Remote" view: six models and four player numbers with their animations,
 * button guide, text panes and archive. */
void CWiiRemoteSaveView_Release(RemoteSaveView *self) {
    ViewPart *part;
    s32 i;
    s32 j;
    s32 n;

    /* four Remotes, progress picture and cursor */
    for (i = 0; i < 6; i++) {
        part = &self->parts[i];
        if (part->model != NULL) {
            Model_dtor(part->model, 1);
            part->model = NULL;
        }
        for (j = 0; j < part->animCount; j++) {
            if (part->anims[j] != NULL) {
                Anm_dtor(part->anims[j], 1);
                part->anims[j] = NULL;
            }
        }
        if (part->anims != NULL) {
            operator_delete_array(part->anims);
            part->anims = NULL;
        }
    }
    /* player numbers */
    for (n = 0; n < 4; n++) {
        part = &self->numbers[n];
        if (part->model != NULL) {
            Model_dtor(part->model, 1);
            part->model = NULL;
        }
        for (j = 0; j < part->animCount; j++) {
            if (part->anims[j] != NULL) {
                Anm_dtor(part->anims[j], 1);
                part->anims[j] = NULL;
            }
        }
        if (part->anims != NULL) {
            operator_delete_array(part->anims);
            part->anims = NULL;
        }
    }
    if (self->buttonGuide != NULL) {
        CButtonGuide_dtor(self->buttonGuide, 1);
        self->buttonGuide = NULL;
    }
    if (self->panes != NULL) {
        __destroy_new_array(self->panes, CTextPaneSet_dtor);
        self->panes = NULL;
    }
    /* the archive goes last, the models above were made from it */
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}
