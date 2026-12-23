/* game/menu/menu_ride_preview__8010C4F8.c: CRidePreview_SetViewCount. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010C4F8 size 0x3D8 proven: 1 full or 2 split viewports of cameras 0xa/0x14 */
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

/* splits the screen for one, two or four bikes */
void CRidePreview_SetViewCount(CRidePreview *self, s32 count) {
    self->viewCount = count;
    f32 pixelAspect = 1.0f;
    if (g_graphics->isWide) {
        pixelAspect = 0.75f;
    }
    s32 width = g_graphics->width;
    s32 height = g_graphics->height;

    if (self->viewCount == 1) {
        f32 aspect = (f32)width / ((f32)height * pixelAspect);
        void *layer = SceneManager_GetLayer(g_sceneManager, 10);
        void *effectLayer = SceneManager_GetLayer(g_sceneManager, 20);

        SceneLayer_SetViewport(layer, 0, 0, width, height);
        SceneLayer_SetScissor(layer, 0, 0, width, height);
        SceneLayer_SetAspect(layer, aspect);
        SceneLayer_SetViewport(effectLayer, 0, 0, width, height);
        SceneLayer_SetScissor(effectLayer, 0, 0, width, height);
        SceneLayer_SetAspect(effectLayer, aspect);
        self->useBikeScale = 1;
    } else if (self->viewCount == 2) {
        height = height / 2;
        f32 aspect = (f32)width / ((f32)height * pixelAspect);

        s32 i;
        s32 y;
        for (i = 0, y = 0; i < 2; i++, y += height) {
            s32 viewY;
            void *layer = SceneManager_GetLayer(g_sceneManager, i + 10);
            void *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
            viewY = y - 10;
            if (i == 0) {
                viewY = y + 32;
            }
            SceneLayer_SetViewport(layer, 0, viewY, width, height);
            SceneLayer_SetScissor(layer, 0, y, width, height);
            SceneLayer_SetAspect(layer, aspect);
            SceneLayer_SetViewport(effectLayer, 0, viewY, width, height);
            SceneLayer_SetScissor(effectLayer, 0, y, width, height);
            SceneLayer_SetAspect(effectLayer, aspect);
        }
    } else {
        width = width / 2;
        height = height / 2;
        s32 margin;
        s32 column = width;
        margin = (s32)((f32)width * (1.0f - pixelAspect));
        width *= pixelAspect;
        f32 aspect = (f32)width / ((f32)height * pixelAspect);

        for (s32 i = 0; i < 4; i++) {
            void *layer = SceneManager_GetLayer(g_sceneManager, i + 10);
            void *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
            s32 x = i % 2 * column;
            s32 y = i / 2 * height;

            if (i % 2 == 0) {
                x += margin;
            }
            s32 viewY = y - 10;
            if (i < 2) {
                viewY = y + 32;
            }
            s32 viewX = x;
            if (i % 2 == 0) {
                viewX = x + 32;
            }
            SceneLayer_SetViewport(layer, viewX, viewY, width, height);
            SceneLayer_SetScissor(layer, x, y, width, height);
            SceneLayer_SetAspect(layer, aspect);
            SceneLayer_SetViewport(effectLayer, viewX, viewY, width, height);
            SceneLayer_SetScissor(effectLayer, x, y, width, height);
            SceneLayer_SetAspect(effectLayer, aspect);
        }
        self->useBikeScale = 1;
    }
}
}
#pragma cplusplus reset
