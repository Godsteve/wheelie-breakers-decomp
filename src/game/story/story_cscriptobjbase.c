/* game/story/story_cscriptobjbase.c  0x800A287C-0x800A29F4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CScriptObjBase_Create(CScriptObjBase *self, void *data, void *name);
void CScriptObjBase_Empty(void);
s32 CScriptObjBase_GetPos(CScriptObjBase *self);
void CScriptObjBase_Release(CScriptObjBase *self);
void CScriptObjBase_SetPos(CScriptObjBase *self, const StoryVec3 *pos);
void *G3dResource_ctor(void *self, void *data);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void Model_BindAllTextures(void *model, void *resource);
void Model_SetZTest(void *model, s32 enabled);
void *Model_ctorResByName(void *self, void *resource, void *name);
void *Model_dtor(void *arg0, s32 arg1);
extern void *g_graphics;
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
extern StoryVec3 sScriptDrawOffset;

/* 800A287C size 0xFC tested: model from resource and name, position zero; base of the RTTI script classes | live: resource and model pointers set or cleared in memory */
/* Creates the common part of a story object: opens the resource, makes the model and binds its textures. The
 * object is hidden at first. */
s32 CScriptObjBase_Create(CScriptObjBase *self, void *data, void *name) {
    void *resource;
    void *model;

    resource = operator_new(4, 1);
    if (resource != NULL) {
        resource = G3dResource_ctor(resource, data);
    }
    self->res = resource;
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorResByName(model, self->res, name);
    }
    self->model = model;
    Model_SetZTest(self->model, 1);
    Model_BindAllTextures(self->model, self->res);
    memset(&self->pos, 0, sizeof(self->pos));
    self->visible = 0;
    /* Wide screen: everything is drawn 25% narrower. The variable is called offset, but it is used as a scale. */
    if (M2C_FIELD(g_graphics, u8 *, 0x18) != 0) {
        sScriptDrawOffset.x = 0.75f;
        sScriptDrawOffset.y = sScriptDrawOffset.z = 1.0f;
    } else {
        sScriptDrawOffset.x = sScriptDrawOffset.y = sScriptDrawOffset.z = 1.0f;
    }
    return 1;
}

/* 800A2978 size 0x64 tested: deletes the resource +4 and the model +8 | live: resource and model pointers set or cleared in memory */
void CScriptObjBase_Release(CScriptObjBase *self) {
    void *temp_r0;
    void *temp_r3;

    temp_r0 = self->res;
    if (temp_r0 != NULL) {
        G3dResource_dtor((s32 *) temp_r0, 1);
        self->res = NULL;
    }
    temp_r3 = self->model;
    if (temp_r3 != NULL) {
        Model_dtor(temp_r3, 1);
        self->model = NULL;
    }
}

/* 800A29DC size 0xC proven: copies a vec3 to +C */
/* Moves a script object: copies the new position over the stored one.
   The position sits right behind the first three words of the object. */
void CScriptObjBase_SetPos(CScriptObjBase *self, const StoryVec3 *pos) {
    memcpy(&self->pos, pos, sizeof(StoryVec3));
}

/* 800A29E8 size 0x8 proven: returns this+C */
s32 CScriptObjBase_GetPos(CScriptObjBase *self) {
    return (s32) &self->pos;
}

/* 800A29F0 size 0x4 proven: empty function */
void CScriptObjBase_Empty(void) {

}
