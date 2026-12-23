/* game/menu/menu_ride_preview__8010D180.c: CRidePreview_Draw. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010D180 size 0x214 proven: bikes per view and rider */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct BikeFile {
    void *file;
    void *textureFile;
    void *buffer;               /* the two files are read into fixed buffers */
    void *textureBuffer;
    s16 bike;
    s16 colour;
    s32 isUsed;                 /* 1 loading, 2 loaded */
} BikeFile;

typedef struct BikeView {
    void *models[2];            /* 0x00 old and new model, swapped when loading is done */
    void *effectModels[2];      /* 0x08 "Eff" model, not every bike has one */
    void *res[2];               /* 0x10 */
    void *textureRes[2];        /* 0x18 */
    void *effectAnmSets[2];     /* 0x20 */
    s32 shownBike[2];           /* 0x28 */
    s32 shownFile[2];           /* 0x30 */
    s32 file;                   /* 0x38 */
    s32 shown;                  /* 0x3C which of the two models */
    s16 bike;                   /* 0x40 */
    s16 colour;
    s32 state;                  /* 0x44 0 ready, 1 file known, 2 no free place, 3 hidden */
} BikeView;

typedef struct RiderFile {
    void *file;
    void *buffer;
    s16 character;
    s16 costume;
    s32 isUsed;
} RiderFile;

typedef struct RiderView {
    void *models[2];
    void *motions[2];           /* 0x08 */
    s32 shownFile[2];           /* 0x10 */
    s32 file;                   /* 0x18 */
    s32 shown;                  /* 0x1C */
    s16 character;              /* 0x20 */
    s16 costume;
    s32 state;                  /* 0x24 same values as for the bikes */
} RiderView;

typedef struct CRidePreview {
    s32 viewCount;              /* 0x000 */
    u8 isCameraLoaded;
    void *cameraFile;           /* 0x008 */
    void *cameraRes;
    BikeFile bikeFiles[6];      /* 0x010 */
    BikeView bikes[4];          /* 0x0A0 */
    u8 isMotionLoaded;          /* 0x1C0 */
    void *motionFile;           /* 0x1C4 */
    RiderFile riderFiles[4];    /* 0x1C8 */
    RiderView riders[1];        /* 0x208 */
    Vec3f riderPos;             /* 0x230 */
    s32 riderCount;             /* 0x23C */
    u8 useBikeScale;            /* 0x240 */
    u8 isLocked;                /* 0x241 waits until old files are deleted */
} CRidePreview;

typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;
    u16 width;                  /* 0x1A */
    u16 height;
} Graphics;

extern Graphics *g_graphics;
extern void *gFileDeleteTask;
extern void *g_sceneManager;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void operator_delete_array(void *p);
void __dl__FPv(void *p);
void *memset(void *dst, s32 value, u32 size);
void *File_ctor(void *self, const char *path, s8 heap);
void *File_ctorBuffer(void *self, const char *path, u32 mode, void *buffer, s8 heap);
void *File_ctorPriority(void *self, const char *path, u8 type, s8 priority);
void *File_dtor(void *self, s32 mode);
s32 File_GetStatus(void *self);
s32 File_IsLoaded(void *self);
void *File_GetData(void *self);
void CFileDeleteTask_Create(void *self);
void CFileDeleteTask_Add(void *self, void *file, void *buffer);
s32 CFileDeleteTask_IsBusy(void *self);
void Memory_ProcessFrees(void);
void *Model_dtor(void *self, s32 mode);
void *Motion_dtor(void *self, s32 mode);
void *AnmSet_dtor(void *self, s32 mode);
void *G3dResource_dtor(void *self, s32 mode);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, const void *file, s32 heap);
void *Model_ctorRes(void *self, void *res, s32 index);
s32 Model_SetOutlineIds(void *model, s32 id);
void Model_ClearOutlineIds(void *model);
void Model_BindAllTextures(void *model, void *res);
void *Motion_ctorFile(void *self, const void *file, void *model, const char *name, s32 heap);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_SetViewport(void *self, s32 x, s32 y, s32 width, s32 height);
void SceneLayer_SetScissor(void *self, s32 x, s32 y, s32 width, s32 height);
void SceneLayer_SetAspect(void *self, f32 aspect);
void CRidePreview_SetViewCount(CRidePreview *self, s32 count);
void CRidePreview_SetupCamera(CRidePreview *self);
s16 CRidePreview_LoadBike(CRidePreview *self, s16 bike, s16 colour);
s16 CRidePreview_LoadRider(CRidePreview *self, s16 character, s16 costume);
void CRidePreview_CreateBikeModel(CRidePreview *self, s32 view, s32 file);
void CRidePreview_CreateRiderModel(CRidePreview *self, s32 file);

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct SceneLayer {
    u8 unk0[0xF8];
    s32 drawCount;
} SceneLayer;

extern f32 lbl_8025D118[]; /* size of each bike */
void Mtx34_ctor(Mtx34 *self);
void dtor_8001DA74(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, void *pass);

/* Draws the 3D preview: the bike of each view with its effect model, then the rider. Entries in state 3
 * (nothing to show) are left out. */
void CRidePreview_Draw(CRidePreview *self) {
    Vec3f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    void *layer = SceneManager_GetLayer(g_sceneManager, 10);
    void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);

    /* the bikes stand above each other, every view has its own camera */
    for (s32 i = 0; i < self->viewCount; i++) {
        if (self->bikes[i].state != 3) {
            Mtx34 mtx;
            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &pos);
            s32 shown = self->bikes[i].shown;
            /* optional size from a table, one value per bike */
            if (self->useBikeScale) {
                Vec3f scale;
                f32 size = lbl_8025D118[self->bikes[i].shownBike[shown]];
                scale.x = size;
                scale.y = size;
                scale.z = size;
                Mtx34_Scale(&mtx, &scale);
            }
            if (self->bikes[i].models[shown] != NULL) {
                Model_DrawMtx(self->bikes[i].models[shown], layer, &mtx, 0);
            }
            /* the effect goes to an own layer */
            if (self->bikes[i].effectModels[shown] != NULL) {
                Model_DrawMtx(self->bikes[i].effectModels[shown], effectLayer, &mtx, 0);
            }
            /* next bike 100 units higher */
            pos.y += 100.0f;
            dtor_8001DA74(&mtx, -1);
        }
    }
    /* layers from 11 and 21 on belong to the other views; no model is added to them, so their draw counter is raised by hand */
    for (s32 i = 1; i < self->viewCount; i++) {
        SceneLayer *view = (SceneLayer *)SceneManager_GetLayer(g_sceneManager, i + 10);
        SceneLayer *effectView = (SceneLayer *)SceneManager_GetLayer(g_sceneManager, i + 20);

        view->drawCount++;
        effectView->drawCount++;
    }
    /* rider */
    for (s32 i = 0; i < self->riderCount; i++) {
        if (self->riders[i].state != 3) {
            s32 shown = self->riders[i].shown;

            if (self->riders[i].models[shown] != NULL) {
                Mtx34 mtx;
                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->riderPos);
                Model_DrawMtx(self->riders[i].models[shown], layer, &mtx, 0);
                dtor_8001DA74(&mtx, -1);
            }
        }
    }
}
}
#pragma cplusplus reset
