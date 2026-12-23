/* game/menu/menu_ride_preview__8010D394.c: CRidePreview_CreateBikeModel. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010D394 size 0x2E0 proven: Res and Model from loaded bike file, skips Eff nodes */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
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

/* nw4r::g3d::ResMdl: a checked pointer to one model of a file */
typedef struct ResMdlData {
    u8 unk0[0x48];
    s32 toName;                 /* 0x48 from the start of the model */
} ResMdlData;

extern const char lbl_80267BC0[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267BE0[]; /* "g3d_resmdl_ac.h" */
extern const char lbl_803B11A4[8]; /* "ResMdl" */
extern const char lbl_803B1740[4]; /* "ref" */
extern const char lbl_8025D158[]; /* pool of file names, "Eff" is at 0x1B */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
int strlen(const char *s);
int strcmp(const char *a, const char *b);
s32 G3dResource_GetResMdlNumEntries(void *self);
ResMdlData *G3dResource_GetResMdlByIndex(void *self, s32 index);
void *AnmSet_ctorSharedName(void *self, void *res, void *model, const char *name, s32 loop);

static inline const char *ResMdl_GetName(ResMdlData *self) {
    if (self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267BE0, 0x72, lbl_80267BC0, lbl_803B11A4, lbl_803B1740);
    }
    if (self->toName != 0) {
        return (const char *)self + self->toName;
    }
    return NULL;
}

/* puts a loaded bike in the hidden one of the two places and shows it */
void CRidePreview_CreateBikeModel(CRidePreview *self, s32 view, s32 file) {
    s32 shown = self->bikes[view].shown;

    if (file == self->bikes[view].shownFile[shown]) {
        self->bikes[view].file = file;
        self->bikes[view].state = 0;
        return;
    }
    s32 next = shown == 0;
    void *data = File_GetData(self->bikeFiles[file].file);
    void *res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, data);
    }
    self->bikes[view].res[next] = res;

    s32 count = G3dResource_GetResMdlNumEntries(self->bikes[view].res[next]);
    s32 bikeModel = 0;
    s32 effectModel = -1;
    for (s32 i = 0; i < count; i++) {
        const char *name = ResMdl_GetName(G3dResource_GetResMdlByIndex(self->bikes[view].res[next], i));

        s32 last = strlen(name) - 3;
        if (strcmp(name + last, &lbl_8025D158[0x1B]) == 0) {
            effectModel = i;
            if (i == 0) {
                bikeModel = 1;
            }
        }
    }
    self->bikes[view].shownBike[next] = self->bikeFiles[file].bike;

    void *model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorRes(model, self->bikes[view].res[next], bikeModel);
    }
    self->bikes[view].models[next] = model;
    Model_SetOutlineIds(self->bikes[view].models[next], 0);
    if (effectModel >= 0) {
        void *effect = operator_new(0x34, 1);

        if (effect != NULL) {
            effect = Model_ctorRes(effect, self->bikes[view].res[next], effectModel);
        }
        self->bikes[view].effectModels[next] = effect;
        Model_ClearOutlineIds(self->bikes[view].effectModels[next]);
    }
    if (self->bikes[view].effectModels[next] != NULL) {
        const char *name = ResMdl_GetName(G3dResource_GetResMdlByIndex(self->bikes[view].res[next], effectModel));
        void *anmSet = operator_new(0x28, 1);

        if (anmSet != NULL) {
            anmSet = AnmSet_ctorSharedName(anmSet, self->bikes[view].res[next], self->bikes[view].effectModels[next], name, 1);
        }
        self->bikes[view].effectAnmSets[next] = anmSet;
    }

    data = File_GetData(self->bikeFiles[file].textureFile);
    void *textureRes = operator_new(4, 1);
    if (textureRes != NULL) {
        textureRes = G3dResource_ctor(textureRes, data);
    }
    self->bikes[view].textureRes[next] = textureRes;
    Model_BindAllTextures(self->bikes[view].models[next], self->bikes[view].textureRes[next]);
    if (self->bikes[view].effectModels[next] != NULL) {
        Model_BindAllTextures(self->bikes[view].effectModels[next], self->bikes[view].textureRes[next]);
    }
    self->bikes[view].shownFile[next] = file;
    self->bikes[view].file = file;
    self->bikes[view].state = 0;
    self->bikes[view].shown = next;
}
}
#pragma cplusplus reset
