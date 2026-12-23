/* game/engine/system_scene_manager__8001C854.c: SceneManager_Init. Belongs to game/engine/system_scene_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8001C854 size 0x8E8 proven: creates 28 layers and the scene roots */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct GraphicsView {
    u8 unk0[0x18];
    u8 wide; /* 0x18 */
};
struct SceneManagerView {
    SceneLayer *layers; /* 0x00 */
    void *scnRoots[9]; /* 0x04 */
    void *filter; /* 0x28, ScreenFilter */
    u8 outlineEnabled; /* 0x2C */
    u8 outlineSkip; /* 0x2D */
    u8 fadeR, fadeG, fadeB, fadeA; /* 0x2E */
    u8 fadeEnabled; /* 0x32 */
    u8 calcEnabled; /* 0x33 */
    void (*preDrawCallback)(s32 layer, void *arg); /* 0x34 */
    void *preDrawArg; /* 0x38 */
    u8 captureRequested; /* 0x3C */
    u8 captureDraw; /* 0x3D */
    u8 captureAlpha; /* 0x3E */
};
extern GraphicsView *g_graphics;
extern const s32 lbl_802679F0[28]; /* number of objects of each layer */
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void SceneLayer_ctor(SceneLayer *self);
void SceneLayer_dtor(SceneLayer *self, s16 inCharge);
void *Memory_GetAllocator(void);
void *Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(void *allocator, u32 *size, u32 maxChildren, u32 maxObjects, u32 lightObjects, u32 lightSets);
void SceneLayer_Init(SceneLayer *self, s32 objectMax);
void SceneLayer_SetOrtho(SceneLayer *self, s32 ortho);
void SceneLayer_SetCameraPos(SceneLayer *self, VEC3 value);
void SceneLayer_SetCameraTarget(SceneLayer *self, VEC3 value);
void SceneLayer_SetCameraUp(SceneLayer *self, VEC3 value);
void SceneLayer_SetNear(SceneLayer *self, f32 value);
void SceneLayer_SetFar(SceneLayer *self, f32 value);
void SceneLayer_SetAspect(SceneLayer *self, f32 value);
void SceneLayer_SetScnRoot(SceneLayer *self, void *scnRoot);
void SceneLayer_SetFlags(SceneLayer *self, u32 flags);
void *ScreenFilter_ctor(void *self); /* ScreenFilter constructor */
void ScreenFilter_Init(void *self);
static inline void SceneLayer_SetOrthoSize(SceneLayer *self, f32 width, f32 height) {
    self->orthoWidth = width;
    self->orthoHeight = height;
}
/* makes the 28 layers and the nine nw4r scenes they are drawn with */
void SceneManager_Init(SceneManagerView *self) {
    self->layers = (SceneLayer *)__construct_new_array(operator_new_array(28 * sizeof(SceneLayer) + 0x10, 0), (void *)SceneLayer_ctor,
                                                       (void *)SceneLayer_dtor, sizeof(SceneLayer), 28);
    f32 aspect = 1.3333334f;
    if (g_graphics->wide) {
        aspect = 1.7777778f;
    }
    self->scnRoots[0] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 100, 200, 128, 128);
    self->scnRoots[1] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 80, 160, 128, 128);
    self->scnRoots[2] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 50, 100, 128, 128);
    self->scnRoots[3] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 50, 100, 128, 128);
    self->scnRoots[4] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 250, 350, 128, 128);
    self->scnRoots[5] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 100, 200, 128, 128);
    self->scnRoots[6] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 20, 50, 128, 128);
    self->scnRoots[7] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 20, 50, 128, 128);
    self->scnRoots[8] = Construct__Q34nw4r3g3d7ScnRootFP12MEMAllocatorPUlUlUlUlUl(Memory_GetAllocator(), NULL, 20, 50, 128, 128);
    for (s32 i = 0; i < 28; i++) {
        SceneLayer_Init(&self->layers[i], lbl_802679F0[i]);
        self->layers[i].index = i;
        if (i == 1 || i == 18) {
            SceneLayer_SetOrtho(&self->layers[i], 1);
            SceneLayer_SetOrthoSize(&self->layers[i], 640.0f, 480.0f);
            SceneLayer_SetCameraPos(&self->layers[i], VEC3(320.0f, 20.0f, 240.0f));
            SceneLayer_SetCameraTarget(&self->layers[i], VEC3(320.0f, -10.0f, 240.0f));
            SceneLayer_SetCameraUp(&self->layers[i], VEC3(0.0f, 0.0f, -1.0f));
            SceneLayer_SetNear(&self->layers[i], 0.0f);
            SceneLayer_SetFar(&self->layers[i], 50.0f);
            if (i == 1) {
                SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[3]);
                SceneLayer_SetFlags(&self->layers[i], 0x40);
            } else if (i == 18) {
                SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[4]);
            }
        } else if (i >= 6 && i <= 9) {
            SceneLayer_SetAspect(&self->layers[i], aspect);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[1]);
            SceneLayer_SetFlags(&self->layers[i], 0x40);
            if (i >= 7 && i <= 9) {
                SceneLayer_SetFlags(&self->layers[i], 0x10);
                self->layers[i].cameraIndex = i - 5;
            }
        } else if (i >= 2 && i <= 5) {
            SceneLayer_SetAspect(&self->layers[i], aspect);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[2]);
            SceneLayer_SetFlags(&self->layers[i], 0x40);
            if (i >= 3 && i <= 5) {
                SceneLayer_SetFlags(&self->layers[i], 0x10);
                self->layers[i].cameraIndex = i - 1;
            }
        } else if (i >= 20 && i <= 23) {
            SceneLayer_SetAspect(&self->layers[i], aspect);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[5]);
            SceneLayer_SetFlags(&self->layers[i], 0x40);
            if (i >= 21 && i <= 23) {
                SceneLayer_SetFlags(&self->layers[i], 0x10);
                self->layers[i].cameraIndex = i - 19;
            }
        } else if (i == 19) {
            SceneLayer_SetOrtho(&self->layers[i], 1);
            SceneLayer_SetOrthoSize(&self->layers[i], 640.0f, 480.0f);
            SceneLayer_SetCameraPos(&self->layers[i], VEC3(320.0f, 20.0f, 240.0f));
            SceneLayer_SetCameraTarget(&self->layers[i], VEC3(320.0f, -10.0f, 240.0f));
            SceneLayer_SetCameraUp(&self->layers[i], VEC3(0.0f, 0.0f, -1.0f));
            SceneLayer_SetNear(&self->layers[i], 0.0f);
            SceneLayer_SetFar(&self->layers[i], 50.0f);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[6]);
        } else if (i >= 24 && i <= 27) {
            SceneLayer_SetOrtho(&self->layers[i], 1);
            if (g_graphics->wide) {
                SceneLayer_SetOrthoSize(&self->layers[i], 80.0f, 45.0f);
            } else {
                SceneLayer_SetOrthoSize(&self->layers[i], 60.0f, 45.0f);
            }
            SceneLayer_SetCameraPos(&self->layers[i], VEC3(0.0f, 0.0f, 45.0f));
            SceneLayer_SetCameraTarget(&self->layers[i], VEC3(0.0f, 0.0f, 0.0f));
            SceneLayer_SetCameraUp(&self->layers[i], VEC3(0.0f, 1.0f, 0.0f));
            SceneLayer_SetNear(&self->layers[i], 0.0f);
            SceneLayer_SetFar(&self->layers[i], 200.0f);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[7]);
            if (i >= 25 && i <= 27) {
                SceneLayer_SetFlags(&self->layers[i], 0x10);
                self->layers[i].cameraIndex = i - 23;
            }
        } else if (i >= 14 && i <= 17) {
            SceneLayer_SetAspect(&self->layers[i], aspect);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[8]);
            SceneLayer_SetFlags(&self->layers[i], 0x40);
            if (i >= 15 && i <= 17) {
                SceneLayer_SetFlags(&self->layers[i], 0x10);
                self->layers[i].cameraIndex = i - 13;
            }
        } else {
            SceneLayer_SetAspect(&self->layers[i], aspect);
            SceneLayer_SetScnRoot(&self->layers[i], self->scnRoots[0]);
            SceneLayer_SetFlags(&self->layers[i], 0x40);
            if (i >= 11 && i <= 13) {
                SceneLayer_SetFlags(&self->layers[i], 0x10);
                self->layers[i].cameraIndex = i - 9;
            }
        }
    }
    void *filter = operator_new(0xC, 0);
    if (filter != NULL) {
        filter = ScreenFilter_ctor(filter);
    }
    self->filter = filter;
    ScreenFilter_Init(self->filter);
    self->outlineEnabled = 0;
    self->calcEnabled = 1;
    self->outlineSkip = 0;
    self->fadeEnabled = 0;
    self->fadeA = 0;
    self->fadeB = 0;
    self->fadeG = 0;
    self->fadeR = 0;
    self->preDrawCallback = NULL;
    self->preDrawArg = NULL;
    self->captureRequested = 0;
    self->captureDraw = 0;
}
}
#pragma cplusplus reset
