/* game/menu/menu_ride_preview.c  0x8010BE0C-0x8010BF6C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 8010BE0C size 0x160 proven: 0x244 object, buffers for bike and rider archives */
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
void CRidePreview_SetViewCount(CRidePreview *self, s32 count);
void CRidePreview_SetupCamera(CRidePreview *self);
s16 CRidePreview_LoadBike(CRidePreview *self, s16 bike, s16 colour);
s16 CRidePreview_LoadRider(CRidePreview *self, s16 character, s16 costume);
void CRidePreview_CreateBikeModel(CRidePreview *self, s32 view, s32 file);
void CRidePreview_CreateRiderModel(CRidePreview *self, s32 file);

/* Constructor of the 3D preview that shows Duel Runners and a rider in the menus. Makes memory for six bike
 * files and four rider files and marks everything as empty (-1). */
CRidePreview *CRidePreview_ctor(CRidePreview *self) {
    self->cameraFile = NULL;
    self->cameraRes = NULL;
    /* six places for loaded bikes, with fixed memory for model and texture */
    for (s32 i = 0; i < 6; i++) {
        memset(&self->bikeFiles[i], 0, sizeof(BikeFile));
        self->bikeFiles[i].bike = -1;
        self->bikeFiles[i].colour = -1;
        self->bikeFiles[i].isUsed = 0;
        self->bikeFiles[i].buffer = operator_new_array(0x25800, 1);
        self->bikeFiles[i].textureBuffer = operator_new_array(0x2B000, 1);
    }
    for (s32 i = 0; i < 4; i++) {
        /* four views, each can show one bike */
        memset(&self->bikes[i], 0, sizeof(BikeView));
        self->bikes[i].shownFile[0] = -1;
        self->bikes[i].shownFile[1] = -1;
        self->bikes[i].file = -1;
        self->bikes[i].bike = -1;
        self->bikes[i].colour = -1;
    }
    /* four places for loaded riders */
    self->motionFile = NULL;
    for (s32 i = 0; i < 4; i++) {
        self->riderFiles[i].file = NULL;
        self->riderFiles[i].buffer = operator_new_array(0x61800, 1);
        self->riderFiles[i].character = -1;
        self->riderFiles[i].costume = -1;
        self->riderFiles[i].isUsed = 0;
    }
    for (s32 i = 0; i < 1; i++) {
        /* only one rider can be shown */
        memset(&self->riders[i], 0, sizeof(RiderView));
        self->riders[i].shownFile[0] = -1;
        self->riders[i].shownFile[1] = -1;
        self->riders[i].file = -1;
        self->riders[i].character = -1;
        self->riders[i].costume = -1;
    }
    self->useBikeScale = 0;
    return self;
}
}
#pragma cplusplus reset
