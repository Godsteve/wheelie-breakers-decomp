/* game/engine/system_scene_layer_part2.c  0x8001BF90-0x8001C510. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CalcMaterial__Q34nw4r3g3d7ScnRootFv(void **arg0);
void CalcView__Q34nw4r3g3d7ScnRootFv(void *arg0);
void CalcWorld__Q34nw4r3g3d7ScnRootFv(void **arg0);
void DrawOpa__Q34nw4r3g3d7ScnRootFv(void *arg0);
void DrawXlu__Q34nw4r3g3d7ScnRootFv(void *arg0);
void GXSetScissor(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GXSetViewport(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void GatherDrawScnObj__Q34nw4r3g3d7ScnRootFv(void *arg0);
s32 GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(void *arg0);
s32 GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(s32 arg0, u32 arg1, s32 arg2);
void GetProjectionMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX44(void **arg0, s32 arg1);
void SceneLayer_AddObject(SceneLayer *self, s32 arg1);
void SceneLayer_ApplyViewport(SceneLayer *self);
void SceneLayer_Calc(SceneLayer *self);
void SceneLayer_ClearFlags(SceneLayer *self, s32 arg1);
void SceneLayer_Draw(SceneLayer *self, s32 arg1);
Vec3f SceneLayer_GetCameraPos(SceneLayer *self);
Vec3f SceneLayer_GetCameraTarget(SceneLayer *self);
void SceneLayer_GetFadeColor(SceneLayer *self, void *arg1);
f32 SceneLayer_GetFovy(SceneLayer *self);
void SceneLayer_GetViewMtx(SceneLayer *self, Mtx34f *out);
void SceneLayer_GetViewport(SceneLayer *self, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
u8 SceneLayer_IsFadeEnabled(SceneLayer *self);
void SceneLayer_SetAmbientColor(SceneLayer *self, void *arg1);
void SceneLayer_SetAspect(SceneLayer *self, f32 farg0);
void SceneLayer_SetCameraPos(SceneLayer *self, Vec3f value);
void SceneLayer_SetCameraTarget(SceneLayer *self, Vec3f value);
void SceneLayer_SetCameraUp(SceneLayer *self, Vec3f value);
void SceneLayer_SetFadeColor(SceneLayer *self, s8 arg1, s8 arg2, s8 arg3, s8 arg4);
void SceneLayer_SetFadeEnabled(SceneLayer *self, s8 arg1);
void SceneLayer_SetFar(SceneLayer *self, f32 farg0);
void SceneLayer_SetFlags(SceneLayer *self, s32 arg1);
void SceneLayer_SetFovy(SceneLayer *self, f32 farg0);
void SceneLayer_SetLightColor(SceneLayer *self, void *arg1);
void SceneLayer_SetLightPos(SceneLayer *self, void *arg1);
void SceneLayer_SetNear(SceneLayer *self, f32 farg0);
void SceneLayer_SetOrtho(SceneLayer *self, s8 arg1);
void SceneLayer_SetScissor(SceneLayer *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void SceneLayer_SetScnRoot(SceneLayer *self, s32 arg1);
void SceneLayer_SetTwist(SceneLayer *self, f32 farg0);
void SceneLayer_SetUseTwist(SceneLayer *self, s8 arg1);
void SceneLayer_SetViewport(SceneLayer *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void SceneLayer_UpdateCamera(SceneLayer *self);
void SceneLayer_UpdateLights(SceneLayer *self);
void ZSort__Q34nw4r3g3d7ScnRootFv(void *arg0);

/* 8001BF90 size 0x8 proven: field F0, used as ScnRoot */
void SceneLayer_SetScnRoot(SceneLayer *self, s32 arg1) {
    self->scnRoot = (void *) arg1;
}

/* 8001BF98 size 0x14 proven: x, y, w, h at 4 */
void SceneLayer_SetViewport(SceneLayer *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->viewportX = arg1;
    self->viewportY = arg2;
    self->viewportW = arg3;
    self->viewportH = arg4;
}

/* 8001BFAC size 0x24 proven: reads the four viewport floats */
void SceneLayer_GetViewport(SceneLayer *self, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    *arg1 = self->viewportX;
    *arg2 = self->viewportY;
    *arg3 = self->viewportW;
    *arg4 = self->viewportH;
}

/* 8001BFD0 size 0x14 proven: four floats at 14 */
void SceneLayer_SetScissor(SceneLayer *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->scissorX = arg1;
    self->scissorY = arg2;
    self->scissorW = arg3;
    self->scissorH = arg4;
}

/* 8001BFE4 size 0x1C proven: vector at 24 */
/* Returns the camera position of the layer. */
Vec3f SceneLayer_GetCameraPos(SceneLayer *self) {
    return self->cameraPos;
}

/* 8001C000 size 0x1C proven: vector at 30 */
/* Returns the point the camera of the layer looks at. */
Vec3f SceneLayer_GetCameraTarget(SceneLayer *self) {
    return self->cameraTarget;
}

/* 8001C01C size 0x1C proven: vector at 24 */
/* Sets the camera position of the layer. */
void SceneLayer_SetCameraPos(SceneLayer *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->cameraPos.x = x;
    self->cameraPos.y = y;
    self->cameraPos.z = z;
}

/* 8001C038 size 0x1C proven: vector at 30 */
/* Sets the point the camera of the layer looks at. */
void SceneLayer_SetCameraTarget(SceneLayer *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->cameraTarget.x = x;
    self->cameraTarget.y = y;
    self->cameraTarget.z = z;
}

/* 8001C054 size 0x1C proven: vector at 3C, set to 0,1,0 */
/* Sets the up direction of the layer's camera. */
void SceneLayer_SetCameraUp(SceneLayer *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->cameraUp.x = x;
    self->cameraUp.y = y;
    self->cameraUp.z = z;
}

/* 8001C070 size 0x8 proven: field 50, passed as near plane */
void SceneLayer_SetNear(SceneLayer *self, f32 farg0) {
    self->nearZ = farg0;
}

/* 8001C078 size 0x8 proven: field 54, passed as far plane */
void SceneLayer_SetFar(SceneLayer *self, f32 farg0) {
    self->farZ = farg0;
}

/* 8001C080 size 0x8 proven: field 48 */
f32 SceneLayer_GetFovy(SceneLayer *self) {
    return self->fovy;
}

/* 8001C088 size 0x8 proven: field 48 */
void SceneLayer_SetFovy(SceneLayer *self, f32 farg0) {
    self->fovy = farg0;
}

/* 8001C090 size 0x8 tested: field 58 | live: 30 tilts the whole picture by about 30 degrees (value in degrees) */
void SceneLayer_SetTwist(SceneLayer *self, f32 farg0) {
    self->twist = farg0;
}

/* 8001C098 size 0x8 proven: field 4C, value from the screen ratio */
void SceneLayer_SetAspect(SceneLayer *self, f32 farg0) {
    self->aspect = farg0;
}

/* 8001C0A0 size 0x8 tested: byte 5C | live: 0: a twist of 30 is ignored (up vector used), 1: picture tilted */
void SceneLayer_SetUseTwist(SceneLayer *self, s8 arg1) {
    self->useTwist = (u8) arg1;
}

/* 8001C0A8 size 0x34 proven: appends to the object array when not full */
void SceneLayer_AddObject(SceneLayer *self, s32 arg1) {
    s32 temp_r6;

    temp_r6 = self->objectCount;
    if ((temp_r6 < (s32) self->objectMax) && (arg1 != 0)) {
        self->objects[temp_r6] = (void *) arg1;
        self->objectCount += 1;
    }
}

/* 8001C0DC size 0xB8 likely: refills the scene group from the array | live: ran only where expected */
#pragma cplusplus on
class ScnGroup {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual int Insert(u32 index, void *object); /* 0x34 */
    virtual void *Remove(u32 index);             /* 0x38 */
    u8 unk4[0xE0];
    u32 count; /* 0xE4 */
};

/* Fills the scene group of the layer again with the objects that were added this frame. Layers with flag 0x10
 * are left alone. */
extern "C" void SceneLayer_RebuildList(SceneLayer *self) {
    if (!(self->flags & 0x10)) {
        ScnGroup *root = (ScnGroup *)self->scnRoot;
        s32 i;

        /* Take out everything from the last frame, starting at the end. */
        while (root->count != 0) {
            if (root->count != 0) {
                root->Remove(root->count - 1);
            }
        }
        /* Then add the objects collected for this frame, in order. */
        for (i = 0; i < self->objectCount; i++) {
            root = (ScnGroup *)self->scnRoot;
            root->Insert(root->count, self->objects[i]);
        }
    }
}
#pragma cplusplus reset

/* 8001C194 size 0x4C proven: ScnRoot CalcWorld/CalcMaterial, then lights */
void SceneLayer_Calc(SceneLayer *self) {
    if (!(self->flags & 0x10)) {
        CalcWorld__Q34nw4r3g3d7ScnRootFv((void **) self->scnRoot);
        CalcMaterial__Q34nw4r3g3d7ScnRootFv((void **) self->scnRoot);
        SceneLayer_UpdateLights(self);
    }
}

/* 8001C1E0 size 0xCC proven: viewport, camera, ScnRoot draw */
void SceneLayer_Draw(SceneLayer *self, s32 arg1) {
    s32 sp8;

    if ((s32) self->objectCount > 0) {
        SceneLayer_UpdateCamera(self);
        CalcView__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
        GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34((s32) self->scnRoot, 2U, (s32) &self->viewMtx);
        sp8 = GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
        GetProjectionMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX44((void **) &sp8, (s32) self->projMtx[0]);
        GatherDrawScnObj__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
        if (!(self->flags & 0x40)) {
            ZSort__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
        }
        if (!(self->flags & 0x20)) {
            DrawOpa__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
        }
        if (!(self->flags & 0x20)) {
            DrawXlu__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
        }
        self->objectCount = 0;
        return;
    }
    if (arg1 != 0) {
        SceneLayer_UpdateCamera(self);
        CalcView__Q34nw4r3g3d7ScnRootFv(self->scnRoot);
    }
}

/* 8001C2AC size 0xA8 proven: GXSetViewport and scissor */
void SceneLayer_ApplyViewport(SceneLayer *self) {
    GXSetViewport((f32) self->viewportX, (f32) self->viewportY, (f32) self->viewportW, (f32) self->viewportH, 0.0f, 1.0f);
    GXSetScissor(self->scissorX, self->scissorY, self->scissorW, self->scissorH);
}

/* 8001C354 size 0x10 proven: ors into 104 */
void SceneLayer_SetFlags(SceneLayer *self, s32 arg1) {
    self->flags |= arg1;
}

/* 8001C364 size 0x10 proven: clears bits in 104 */
void SceneLayer_ClearFlags(SceneLayer *self, s32 arg1) {
    self->flags &= ~arg1;
}

/* 8001C374 size 0x8 proven: byte 5D selects orthographic projection */
void SceneLayer_SetOrtho(SceneLayer *self, s8 arg1) {
    self->ortho = (u8) arg1;
}

/* 8001C37C size 0x64 proven: copies matrix at 80 */
/* Copies the view matrix of the layer to out. */
void SceneLayer_GetViewMtx(SceneLayer *self, Mtx34f *out) {
    *out = self->viewMtx;
}

/* 8001C3E0 size 0x84 proven: copies matrix at B0 */
typedef struct Mtx44f { f32 m[4][4]; } Mtx44f;

/* Copies the projection matrix of the layer to out. */
void SceneLayer_GetProjMtx(SceneLayer *self, Mtx44f *out) {
    *out = *(Mtx44f *)self->projMtx;
}

/* 8001C464 size 0x1C tested: vector at 70, used by UpdateLights | live: with light colour red and ambient black, (0,1,0) lights the road red, (0,-1,0) leaves it black */
void SceneLayer_SetLightPos(SceneLayer *self, void *arg1) {
    self->lightPos.x = M2C_FIELD(arg1, f32 *, 0);
    self->lightPos.y = M2C_FIELD(arg1, f32 *, 4);
    self->lightPos.z = M2C_FIELD(arg1, f32 *, 8);
}

/* 8001C480 size 0x24 tested: live test: Repeated live. +6C red lights the road with direction up and the ceiling with direction down; +7C red lights everything whatever the direction. SceneLayer_UpdateLights passes +6C to InitLig */
void SceneLayer_SetLightColor(SceneLayer *self, void *arg1) {
    self->lightColor.r = M2C_FIELD(arg1, u8 *, 0);
    self->lightColor.g = M2C_FIELD(arg1, u8 *, 1);
    self->lightColor.b = M2C_FIELD(arg1, u8 *, 2);
    self->lightColor.a = M2C_FIELD(arg1, u8 *, 3);
}

/* 8001C4A4 size 0x24 tested: live test: Code: Stage_ApplySceneAnim passes it the ResAnmAmbLight colour, while 8001C480 gets the ResAnmLight colour together with the light direction. The two names are swapped. The new name is in u */
void SceneLayer_SetAmbientColor(SceneLayer *self, void *arg1) {
    self->ambientColor.r = M2C_FIELD(arg1, u8 *, 0);
    self->ambientColor.g = M2C_FIELD(arg1, u8 *, 1);
    self->ambientColor.b = M2C_FIELD(arg1, u8 *, 2);
    self->ambientColor.a = M2C_FIELD(arg1, u8 *, 3);
}

/* 8001C4C8 size 0x8 tested: byte 108, manager fills the viewport when set | live: enabled with fade colour blue: blue veil over the view, getter 1; disabled: gone, getter 0 */
void SceneLayer_SetFadeEnabled(SceneLayer *self, s8 arg1) {
    self->fadeEnabled = (u8) arg1;
}

/* 8001C4D0 size 0x8 tested: byte 108 | live: enabled with fade colour blue: blue veil over the view, getter 1; disabled: gone, getter 0 */
u8 SceneLayer_IsFadeEnabled(SceneLayer *self) {
    return self->fadeEnabled;
}

/* 8001C4D8 size 0x14 proven: bytes 109-10C used as fill colour */
void SceneLayer_SetFadeColor(SceneLayer *self, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    self->fadeR = (u8) arg1;
    self->fadeG = (u8) arg2;
    self->fadeB = (u8) arg3;
    self->fadeA = (u8) arg4;
}

/* 8001C4EC size 0x24 proven: bytes 109-10C passed to ScreenFilter_FillRect */
void SceneLayer_GetFadeColor(SceneLayer *self, void *arg1) {
    M2C_FIELD(arg1, u8 *, 0) = (u8) self->fadeR;
    M2C_FIELD(arg1, u8 *, 1) = (u8) self->fadeG;
    M2C_FIELD(arg1, u8 *, 2) = (u8) self->fadeB;
    M2C_FIELD(arg1, u8 *, 3) = (u8) self->fadeA;
}
