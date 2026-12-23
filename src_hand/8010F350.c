extern void *__vt__CDekkiRecipeNameCngMain[];
extern void *gGameData;
void *operator_new(u32 size, s32 heap);
void *CDekkiRecipeList_ctor(void *self, const char *cursor, void *a, s32 b, void *c, void *d);

typedef struct CDekkiRecipeNameCngMain {
    void *vtable;
    s32 unk4;
    CDekkiRecipeList *recipeList;
    void *dialog;
    u8 unk10[8];
    s32 cursor;
    u8 unk1C[0x8C];
    CKeyboardWindow *keyboard;
    void *unkAC;
} CDekkiRecipeNameCngMain;

/* Constructor of the screen for renaming a recipe. Creates the recipe list; the keyboard and the message window
 * are made later in WaitLoad. */
CDekkiRecipeNameCngMain *CDekkiRecipeNameCngMain_ctor(CDekkiRecipeNameCngMain *self) {
    void *list;

    CTuneProcBase_ctor(self);
    self->vtable = __vt__CDekkiRecipeNameCngMain;
    GameData_GetActiveSlot(gGameData);
    /* the list gets this value (0) as its title */
    self->cursor = 0;
    list = operator_new(sizeof(CDekkiRecipeList), 1);
    if (list != NULL) {
        list = CDekkiRecipeList_ctor(list, self->cursor, 0, 0, 0, 0);
    }
    self->recipeList = list;
    self->keyboard = NULL;
    self->unkAC = NULL;
    self->dialog = NULL;
    return self;
}
