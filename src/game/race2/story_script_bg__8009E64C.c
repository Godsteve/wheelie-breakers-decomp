/* game/race2/story_script_bg__8009E64C.c: CScriptBgSolid_Create. Belongs to game/race2/story_script_bg.c, kept apart because its declarations differ from its neighbours'. */
/* 8009E64C size 0x90 proven: allocates 0x2C, vtable of RTTI CScriptBgSolid */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
extern void *CScriptBgSolid_vtable[];
class ScriptObj {
public:
    virtual void OnInit(); /* +8 */
};
void *operator_new(u32 size, s32 heap);
s32 CScriptObjBase_Create(void *self, void *res, void *model);
CScriptBgSolid *CScriptBgSolid_Create(void *res, void *model);

/* Creates the hologram (Solid Vision) version of a story background. */
CScriptBgSolid *CScriptBgSolid_Create(void *res, void *model) {
    CScriptBgSolid *obj = (CScriptBgSolid *) operator_new(sizeof(CScriptBgSolid), 1);

    if (obj != NULL) {
        obj->vtable = CScriptBgSolid_vtable;
    }
    CScriptObjBase_Create(obj, res, model);
    obj->useVisAnm = 0;
    ((ScriptObj *) obj)->OnInit();
    return obj;
}
}
