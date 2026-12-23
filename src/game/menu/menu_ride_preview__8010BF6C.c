/* game/menu/menu_ride_preview__8010BF6C.c: CRidePreview_dtor. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010BF6C size 0x348 proven: hands files to CFileDeleteTask */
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

/* files that are still loading are handed to the task that deletes them later */
CRidePreview *CRidePreview_dtor(CRidePreview *self, s32 mode) {
    if (self != NULL) {
        if (gFileDeleteTask == NULL) {
            CFileDeleteTask_Create(gFileDeleteTask);
        }
        if (self->cameraFile != NULL && File_GetStatus(self->cameraFile)) {
            CFileDeleteTask_Add(gFileDeleteTask, self->cameraFile, NULL);
        } else {
            if (self->cameraFile != NULL) {
                File_dtor(self->cameraFile, 1);
                self->cameraFile = NULL;
            }
        }
        if (self->cameraRes != NULL) {
            G3dResource_dtor(self->cameraRes, 1);
            self->cameraRes = NULL;
        }
        for (s32 i = 0; i < 6; i++) {
            if (self->bikeFiles[i].file != NULL && File_GetStatus(self->bikeFiles[i].file)) {
                CFileDeleteTask_Add(gFileDeleteTask, self->bikeFiles[i].file, self->bikeFiles[i].buffer);
            } else {
                if (self->bikeFiles[i].file != NULL) {
                    File_dtor(self->bikeFiles[i].file, 1);
                    self->bikeFiles[i].file = NULL;
                }
                if (self->bikeFiles[i].buffer != NULL) {
                    operator_delete_array(self->bikeFiles[i].buffer);
                    self->bikeFiles[i].buffer = NULL;
                }
            }
            if (self->bikeFiles[i].textureFile != NULL && File_GetStatus(self->bikeFiles[i].textureFile)) {
                CFileDeleteTask_Add(gFileDeleteTask, self->bikeFiles[i].textureFile, self->bikeFiles[i].textureBuffer);
            } else {
                if (self->bikeFiles[i].textureFile != NULL) {
                    File_dtor(self->bikeFiles[i].textureFile, 1);
                    self->bikeFiles[i].textureFile = NULL;
                }
                if (self->bikeFiles[i].textureBuffer != NULL) {
                    operator_delete_array(self->bikeFiles[i].textureBuffer);
                    self->bikeFiles[i].textureBuffer = NULL;
                }
            }
        }
        for (s32 i = 0; i < 4; i++) {
            for (s32 j = 0; j < 2; j++) {
                if (self->bikes[i].models[j] != NULL) {
                    Model_dtor(self->bikes[i].models[j], 1);
                    self->bikes[i].models[j] = NULL;
                }
                if (self->bikes[i].effectModels[j] != NULL) {
                    Model_dtor(self->bikes[i].effectModels[j], 1);
                    self->bikes[i].effectModels[j] = NULL;
                }
                if (self->bikes[i].res[j] != NULL) {
                    G3dResource_dtor(self->bikes[i].res[j], 1);
                    self->bikes[i].res[j] = NULL;
                }
                if (self->bikes[i].textureRes[j] != NULL) {
                    G3dResource_dtor(self->bikes[i].textureRes[j], 1);
                    self->bikes[i].textureRes[j] = NULL;
                }
                if (self->bikes[i].effectAnmSets[j] != NULL) {
                    AnmSet_dtor(self->bikes[i].effectAnmSets[j], 1);
                    self->bikes[i].effectAnmSets[j] = NULL;
                }
            }
        }
        if (self->motionFile != NULL && File_GetStatus(self->motionFile)) {
            CFileDeleteTask_Add(gFileDeleteTask, self->motionFile, NULL);
        } else {
            if (self->motionFile != NULL) {
                File_dtor(self->motionFile, 1);
                self->motionFile = NULL;
            }
        }
        for (s32 i = 0; i < 4; i++) {
            if (self->riderFiles[i].file != NULL && File_GetStatus(self->riderFiles[i].file)) {
                CFileDeleteTask_Add(gFileDeleteTask, self->riderFiles[i].file, self->riderFiles[i].buffer);
            } else {
                if (self->riderFiles[i].file != NULL) {
                    File_dtor(self->riderFiles[i].file, 1);
                    self->riderFiles[i].file = NULL;
                }
                if (self->riderFiles[i].buffer != NULL) {
                    operator_delete_array(self->riderFiles[i].buffer);
                    self->riderFiles[i].buffer = NULL;
                }
            }
        }
        for (s32 i = 0; i < 1; i++) {
            for (s32 j = 0; j < 2; j++) {
                if (self->riders[i].models[j] != NULL) {
                    Model_dtor(self->riders[i].models[j], 1);
                    self->riders[i].models[j] = NULL;
                }
                if (self->riders[i].motions[j] != NULL) {
                    Motion_dtor(self->riders[i].motions[j], 1);
                    self->riders[i].motions[j] = NULL;
                }
            }
        }
        CRidePreview_SetViewCount(self, 1);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
