/* game/menu/menu_ride_preview__8010D674.c: CRidePreview_LoadBike. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010D674 size 0x310 proven: finds a free file slot and starts bike archive load */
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

static char s_bikeFiles[][0x40] = {
    "/Bike/w01_Player_H.brres",
    "/Bike/w00_Yuseigo_H.brres",
    "/Bike/w02_Jack_H.brres",
    "/Bike/w06_Ushio_H.brres",
    "/Bike/w03_Aki_H.brres",
    "/Bike/w04_Lua_H.brres",
    "/Bike/w05_Luka_H.brres",
    "/Bike/w08_Bomber_H.brres",
    "/Bike/w09_Mukuro_H.brres",
    "/Bike/w10_Takasu_H.brres",
    "/Bike/w11_Himuro_H.brres",
    "/Bike/w12_Jill_H.brres",
    "/Bike/w07_Jaguar_H.brres",
    "/Bike/w13_Security1_H.brres",
    "/Bike/w14_Security2_H.brres",
    "/Bike/w15_Gangs_H.brres",
};
static char s_bikeTextureFiles[][0x40] = {
    "/Bike/w01_Player_tex512.brres",
    "/Bike/w00_Yuseigo_tex512.brres",
    "/Bike/w02_Jack_tex512.brres",
    "/Bike/w06_Ushio_tex512.brres",
    "/Bike/w03_Aki_tex512.brres",
    "/Bike/w04_Lua_tex512.brres",
    "/Bike/w05_Luka_tex512.brres",
    "/Bike/w08_Bomber_tex512.brres",
    "/Bike/w09_Mukuro_tex512.brres",
    "/Bike/w10_Takasu_tex512.brres",
    "/Bike/w11_Himuro_tex512.brres",
    "/Bike/w12_Jill_tex512.brres",
    "/Bike/w07_Jaguar_tex512.brres",
    "/Bike/w13_Security1_tex512.brres",
    "/Bike/w14_Security2_tex512.brres",
    "/Bike/w15_Gangs_tex512.brres",
};
static char s_playerTextureFile[0x40] = "/Bike/w01_Player%02d_tex512.brres";
int sprintf(char *buffer, const char *format, ...);

/* Starts loading model and texture of a Duel Runner for the preview. Returns the number of the file place
 * (0-5), or -1 if none is free or loading is locked. colour chooses the texture of bike 0. */
s16 CRidePreview_LoadBike(CRidePreview *self, s16 bike, s16 colour) {
    if (self->isLocked) {
        return -1;
    }
    /* look for an empty place */
    s32 slot = -1;
    for (s32 i = 0; i < 6; i++) {
        if (self->bikeFiles[i].isUsed == 0) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        /* all are in use: free the first one that is not on screen */
        for (s32 i = 0; i < 6; i++) {
            s32 isShown = 0;

            for (s32 j = 0; j < 4; j++) {
                /* used by one of the views? */
                if (i == self->bikes[j].shownFile[0] || i == self->bikes[j].shownFile[1] || i == self->bikes[j].file) {
                    isShown = 1;
                    break;
                }
            }
            /* 1 = still loading, must not be freed */
            if (!isShown && self->bikeFiles[i].isUsed != 1) {
                if (self->bikeFiles[i].file != NULL) {
                    File_dtor(self->bikeFiles[i].file, 1);
                    self->bikeFiles[i].file = NULL;
                }
                if (self->bikeFiles[i].textureFile != NULL) {
                    File_dtor(self->bikeFiles[i].textureFile, 1);
                    self->bikeFiles[i].textureFile = NULL;
                }
                Memory_ProcessFrees();
                slot = i;
                break;
            }
        }
    }
    if (slot == -1) {
        return -1;
    }
    /* model file, into the fixed memory of this place */
    void *file = operator_new(0x10C, 0);
    if (file != NULL) {
        file = File_ctorBuffer(file, s_bikeFiles[bike], 2, self->bikeFiles[slot].buffer, 1);
    }
    self->bikeFiles[slot].file = file;
    /* the own bike has one texture file per colour, the others have one fixed file */
    if (bike == 0) {
        char path[128];

        sprintf(path, s_playerTextureFile, colour);
        void *textureFile = operator_new(0x10C, 0);
        if (textureFile != NULL) {
            textureFile = File_ctorPriority(textureFile, path, self->bikeFiles[slot].textureBuffer != NULL, 1);
        }
        self->bikeFiles[slot].textureFile = textureFile;
    } else {
        void *textureFile = operator_new(0x10C, 0);
        if (textureFile != NULL) {
            textureFile = File_ctorPriority(textureFile, s_bikeTextureFiles[bike], self->bikeFiles[slot].textureBuffer != NULL, 1);
        }
        self->bikeFiles[slot].textureFile = textureFile;
    }
    /* 1 = loading */
    self->bikeFiles[slot].bike = bike;
    self->bikeFiles[slot].colour = colour;
    self->bikeFiles[slot].isUsed = 1;
    return slot;
}
}
#pragma cplusplus reset
