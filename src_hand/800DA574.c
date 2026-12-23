#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void unk10();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

class RecipeWriteMain {
public:
    void **vtable;
    s32 unk4;
    CDekkiRecipeList *recipeList;
    void *confirmDialog;
    void *messageDialog;
    LwTask *saveTask;
    s32 unk18;
    s32 state;
    s32 unk20;
    CKeyboardWindow *keyboard;
};

extern "C" {
void CDekkiRecipeList_dtor(CDekkiRecipeList *self, s32 flag);
void *MenuDialogYesNo_dtor(void *self, s32 flag);
void *MenuDialogOk_dtor(void *self, s32 flag);
void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 flag);

/* Frees all parts of the "save recipe" screen: recipe list, both dialogs, keyboard and save task. */
void CDekkiRecipeWriteMain_Release(RecipeWriteMain *self) {
    if (self->recipeList != NULL) {
        CDekkiRecipeList_dtor(self->recipeList, 1);
        self->recipeList = NULL;
    }
    if (self->confirmDialog != NULL) {
        MenuDialogYesNo_dtor(self->confirmDialog, 1);
        self->confirmDialog = NULL;
    }
    if (self->messageDialog != NULL) {
        MenuDialogOk_dtor(self->messageDialog, 1);
        self->messageDialog = NULL;
    }
    if (self->keyboard != NULL) {
        CKeyboardWindow_dtor(self->keyboard, 1);
        self->keyboard = NULL;
    }
    if (self->saveTask != NULL) {
        delete self->saveTask;
        self->saveTask = NULL;
    }
}

}

#pragma cplusplus reset
