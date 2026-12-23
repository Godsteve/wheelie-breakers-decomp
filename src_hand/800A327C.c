#pragma cplusplus on
#ifndef SCRIPTWINDOW_CLASS
#define SCRIPTWINDOW_CLASS
class ScriptWindow {
public:
    virtual void init(); /* 0x08 */
    u8 unk4[0x2C];
};
#endif
extern "C" {
void *operator_new(u32 size, s32 heap);
s32 CScriptObjBase_Create(ScriptWindow *self, void *resource, void *name);
extern s32 CScriptTextWindow_vtable[];

/* Creates the message window of the story scenes from its resource. */
ScriptWindow *CScriptTextWindow_ctor(void *resource, void *name) {
    ScriptWindow *window = (ScriptWindow *)operator_new(sizeof(ScriptWindow), 1);

    if (window != NULL) {
        *(s32 **)window = CScriptTextWindow_vtable;
    }
    CScriptObjBase_Create(window, resource, name);
    window->init();
    return window;
}
}
#pragma cplusplus reset
