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
