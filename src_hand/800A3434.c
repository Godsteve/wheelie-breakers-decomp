void Anm_dtor(void *self, s32 flag);
void CScriptObjBase_Release(void *self);
void __destroy_new_array(void *array, void *dtor);
extern void StoryScriptUnk88_dtor(void);

/* Deletes the animations and text lines of the message window and then the common part of the object. */
void CScriptTextWindow_Term(CScriptTextWindow *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->anims[i] != NULL) {
            Anm_dtor(self->anims[i], 1);
            self->anims[i] = NULL;
        }
        self->anims[i] = NULL;
    }
    if (self->lines != NULL) {
        __destroy_new_array(self->lines, StoryScriptUnk88_dtor);
        self->lines = NULL;
    }
    CScriptObjBase_Release(self);
}
