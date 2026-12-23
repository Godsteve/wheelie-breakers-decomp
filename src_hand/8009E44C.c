#pragma cplusplus on
extern "C" {
extern void *CScriptBg_vtable[];
class ScriptObj {
public:
    virtual void OnInit(); /* +8 */
};
void *operator_new(u32 size, s32 heap);
s32 CScriptObjBase_Create(void *self, void *res, void *model);
CScriptBg *CScriptBg_Create(void *res, void *model, u8 useVisAnm);

/* Creates a background of the story scenes. With useVisAnm it also gets a moving texture. */
CScriptBg *CScriptBg_Create(void *res, void *model, u8 useVisAnm) {
    CScriptBg *obj = (CScriptBg *) operator_new(sizeof(CScriptBg), 1);

    if (obj != NULL) {
        obj->vtable = CScriptBg_vtable;
    }
    CScriptObjBase_Create(obj, res, model);
    obj->useVisAnm = useVisAnm;
    ((ScriptObj *) obj)->OnInit();
    return obj;
}
}
