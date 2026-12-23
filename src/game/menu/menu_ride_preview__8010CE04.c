/* game/menu/menu_ride_preview__8010CE04.c: CRidePreview_Update. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010CE04 size 0x37C proven: file states, model swap, anim steps */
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

/* Updates the 3D preview every frame: finishes loading, builds the models of new bikes and riders and frees the
 * ones they replaced. */
void CRidePreview_Update(CRidePreview *self) {
    /* camera file has arrived */
    if (!self->isCameraLoaded && self->cameraFile != NULL && File_IsLoaded(self->cameraFile)) {
        self->isCameraLoaded = 1;
        CRidePreview_SetupCamera(self);
    }
    /* the file delete task is done, loading is allowed again */
    if (self->isLocked && !CFileDeleteTask_IsBusy(gFileDeleteTask)) {
        self->isLocked = 0;
    }
    /* free the models that were replaced */
    for (s32 i = 0; i < self->viewCount; i++) {
        /* there are two sets of models; the one that is not shown is freed */
        s32 old = self->bikes[i].shown - 1;

        if (old < 0) {
            old = 1;
        }
        if (self->bikes[i].models[old] != NULL) {
                if (self->bikes[i].models[old] != NULL) {
                    Model_dtor(self->bikes[i].models[old], 1);
                    self->bikes[i].models[old] = NULL;
                }
                if (self->bikes[i].effectModels[old] != NULL) {
                    Model_dtor(self->bikes[i].effectModels[old], 1);
                    self->bikes[i].effectModels[old] = NULL;
                }
                if (self->bikes[i].res[old] != NULL) {
                    G3dResource_dtor(self->bikes[i].res[old], 1);
                    self->bikes[i].res[old] = NULL;
                }
                if (self->bikes[i].textureRes[old] != NULL) {
                    G3dResource_dtor(self->bikes[i].textureRes[old], 1);
                    self->bikes[i].textureRes[old] = NULL;
                }
                if (self->bikes[i].effectAnmSets[old] != NULL) {
                    AnmSet_dtor(self->bikes[i].effectAnmSets[old], 1);
                    self->bikes[i].effectAnmSets[old] = NULL;
                }
                self->bikes[i].shownFile[old] = -1;
                Memory_ProcessFrees();
            }
        }
    for (s32 i = 0; i < 6; i++) {
        /* isUsed: 0 empty, 1 loading, 2 loaded */
        if (self->bikeFiles[i].isUsed == 1 && File_IsLoaded(self->bikeFiles[i].file) && File_IsLoaded(self->bikeFiles[i].textureFile)) {
            self->bikeFiles[i].isUsed = 2;
        }
    }
    for (s32 i = 0; i < self->viewCount; i++) {
        /* state 1: build the model when the file is there; 2: try again to get a place for the file */
        if (self->bikes[i].state == 1) {
            if (self->bikeFiles[self->bikes[i].file].isUsed == 2) {
                CRidePreview_CreateBikeModel(self, i, self->bikes[i].file);
            }
        } else if (self->bikes[i].state == 2) {
            self->bikes[i].file = CRidePreview_LoadBike(self, self->bikes[i].bike, self->bikes[i].colour);
            if (self->bikes[i].file >= 0) {
                self->bikes[i].state = 1;
            }
        }
    }
    for (s32 i = 0; i < self->riderCount; i++) {
        /* the same for the rider */
        s32 old = self->riders[i].shown - 1;

        if (old < 0) {
            old = 1;
        }
        if (self->riders[i].models[old] != NULL) {
            if (self->riders[i].models[old] != NULL) {
                Model_dtor(self->riders[i].models[old], 1);
                self->riders[i].models[old] = NULL;
            }
            if (self->riders[i].motions[old] != NULL) {
                Motion_dtor(self->riders[i].motions[old], 1);
                self->riders[i].motions[old] = NULL;
            }
            self->riders[i].shownFile[old] = -1;
            Memory_ProcessFrees();
        }
    }
    /* the rider needs the motion file too */
    if (self->motionFile != NULL && !self->isMotionLoaded && File_IsLoaded(self->motionFile)) {
        self->isMotionLoaded = 1;
    }
    if (self->isMotionLoaded) {
        for (s32 i = 0; i < 4; i++) {
            /* rider files that have arrived */
            if (self->riderFiles[i].isUsed == 1 && File_IsLoaded(self->riderFiles[i].file)) {
                self->riderFiles[i].isUsed = 2;
            }
        }
        for (s32 i = 0; i < self->riderCount; i++) {
            if (self->riders[i].state == 1) {
                if (self->riderFiles[self->riders[i].file].isUsed == 2) {
                    CRidePreview_CreateRiderModel(self, self->riders[i].file);
                }
            } else if (self->riders[i].state == 2) {
                self->riders[i].file = CRidePreview_LoadRider(self, self->riders[i].character, self->riders[i].costume);
                if (self->riders[i].file >= 0) {
                    self->riders[i].state = 1;
                }
            }
        }
    }
}
}
#pragma cplusplus reset
