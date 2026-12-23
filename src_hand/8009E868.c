#pragma cplusplus on
extern "C" {
extern void *CScriptChr_vtable[];
class ScriptObj {
public:
    virtual void OnInit(); /* +8 */
};
void *operator_new(u32 size, s32 heap);
s32 CScriptObjBase_Create(void *self, void *res, void *model);
CScriptChr *CScriptChr_Create(ScriptChrData *chrData, void *res, void *model);

/* Creates a character of the story scenes. chrData describes the character (animations and faces). */
CScriptChr *CScriptChr_Create(ScriptChrData *chrData, void *res, void *model) {
    CScriptChr *obj = (CScriptChr *) operator_new(sizeof(CScriptChr), 1);

    if (obj != NULL) {
        obj->vtable = CScriptChr_vtable;
    }
    CScriptObjBase_Create(obj, res, model);
    obj->chrData = chrData;
    ((ScriptObj *) obj)->OnInit();
    return obj;
}
}
