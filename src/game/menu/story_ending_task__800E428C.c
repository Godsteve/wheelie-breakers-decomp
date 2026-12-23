/* game/menu/story_ending_task__800E428C.c: CStaffRoll_WaitLoad. Belongs to game/menu/story_ending_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800E428C size 0x214 proven: model StaffRoll and anims when Menu/StaffRoll.brres is loaded */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void *Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void *Model_dtor(void *self, s32 flag);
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
void *G3dResource_dtor(void *self, s32 flag);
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
void CStaffRollFile_Update(void *self);
s32 CStaffRollFile_IsLoaded(void *self);
void *CStaffRollFile_GetData(void *self);
s32 TextData_IsReady(void *self);
void Model_ClearOutlineIds(void *model);

typedef struct StaffRoll {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ void *file;
    /* 0x10 */ u8 unk10[0x18];
    /* 0x28 */ void *model;
    /* 0x2C */ Anm *anims[3];
    /* 0x38 */ void *res;
    /* 0x3C */ Vec3f pos;
    /* 0x48 */ Vec3f scale;
} StaffRoll;

static const char sAnmName[] = "StaffRoll";

static inline void *GetTextData(void) { return gTextData; }
static inline void CreateRes(StaffRoll *self) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, CStaffRollFile_GetData(self->file));
    }
    self->res = res;
}

/* Waits for the files and texts of the staff roll and then builds it: background model with three animations
 * and its place on the screen. Returns 1 when ready, 0 while loading. */
s32 CStaffRoll_WaitLoad(StaffRoll *self) {
    void *textData = GetTextData();

    CStaffRollFile_Update(self->file);
    if (CStaffRollFile_IsLoaded(self->file) && TextData_IsReady(textData)) {
        const char *modelName = "StaffRoll";
        /* three animations of different kinds with the same name */
        s32 kinds[3] = {0, 3, 2};
        const char *names[3] = {sAnmName, sAnmName, sAnmName};
        s32 x, y, width, height;
        s32 centerX;
        s32 i;
        void *model;

        CreateRes(self);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, self->res, modelName);
        }
        self->model = model;
        Model_ClearOutlineIds(self->model);
        for (i = 0; i < 3; i++) {
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->model, kinds[i], names[i], 1);
            }
            self->anims[i] = anm;
        }
        /* the picture is squeezed on a wide screen */
        if (g_graphics->widescreen) {
            self->scale.x = 0.75f;
            self->scale.y = self->scale.z = 1.0f;
        } else {
            self->scale.x = self->scale.y = self->scale.z = 1.0f;
        }
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        centerX = (x + width) / 2;
        self->pos.y = self->pos.z = 0.0f;
        /* keep the squeezed picture in the middle */
        self->pos.x = -(f32)centerX * self->scale.x + centerX;
        return 1;
    }
    return 0;
}
#pragma use_lmw_stmw on
