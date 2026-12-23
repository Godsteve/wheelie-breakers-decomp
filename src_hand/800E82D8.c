#pragma use_lmw_stmw on
void operator_delete_array(void *array);
void __dl__FPv(void *p);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 destroy);
void *G3dResource_dtor(void *self, s32 destroy);

typedef struct RacePauseMenu {
    /* 0x000 */ void *fileData[5];
    /* 0x014 */ void *itemData[4];
    /* 0x024 */ void *res;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ void *models[11];
    /* 0x05C */ void *itemModels[4];
    /* 0x06C */ void *frameAnms[1];
    /* 0x070 */ void *anms[24];
    /* 0x0D0 */ u8 unkD0[0x11C];
    /* 0x1EC */ CTextPaneSet *titlePanes;
    /* 0x1F0 */ CTextPaneSet *helpPanes;
    /* 0x1F4 */ CTextPaneSet *itemPanes[4];
    /* 0x204 */ CTextPaneSet *messagePanes;
} RacePauseMenu;

#define DELETE_MODEL(no)                    \
    if (self->models[no] != NULL) {         \
        Model_dtor(self->models[no], 1);    \
        self->models[no] = NULL;            \
    }

#define DELETE_DATA(no)                         \
    if (self->fileData[no] != NULL) {           \
        operator_delete_array(self->fileData[no]); \
        self->fileData[no] = NULL;              \
    }

/* Destructor of the race pause menu: frees 11 models, five data blocks, four menu entries, all animations, the
 * archive and the text panes. destroy > 0 also frees the object itself. */
void *CRacePauseMenu_dtor(RacePauseMenu *self, s16 destroy) {
    s32 i;

    if (self != NULL) {
        DELETE_MODEL(0)
        DELETE_MODEL(1)
        DELETE_MODEL(2)
        DELETE_MODEL(3)
        DELETE_MODEL(4)
        DELETE_MODEL(5)
        DELETE_MODEL(6)
        DELETE_MODEL(7)
        DELETE_MODEL(8)
        DELETE_MODEL(9)
        DELETE_MODEL(10)
        DELETE_DATA(0)
        DELETE_DATA(1)
        DELETE_DATA(2)
        DELETE_DATA(3)
        DELETE_DATA(4)
        /* menu entries: model, copy of the model file and text panes */
        for (i = 0; i < 4; i++) {
            if (self->itemModels[i] != NULL) {
                Model_dtor(self->itemModels[i], 1);
                self->itemModels[i] = NULL;
            }
            if (self->itemData[i] != NULL) {
                operator_delete_array(self->itemData[i]);
                self->itemData[i] = NULL;
            }
            if (self->itemPanes[i] != NULL) {
                CTextPaneSet_dtor(self->itemPanes[i], 1);
                self->itemPanes[i] = NULL;
            }
        }
        /* a list with only one animation */
        for (i = 0; i < 1; i++) {
            if (self->frameAnms[i] != NULL) {
                Anm_dtor(self->frameAnms[i], 1);
                self->frameAnms[i] = NULL;
            }
        }
        /* six animations for each of the four entries */
        for (i = 0; i < 24; i++) {
            if (self->anms[i] != NULL) {
                Anm_dtor(self->anms[i], 1);
                self->anms[i] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        /* text panes for title, help and message */
        if (self->titlePanes != NULL) {
            CTextPaneSet_dtor(self->titlePanes, 1);
            self->titlePanes = NULL;
        }
        if (self->helpPanes != NULL) {
            CTextPaneSet_dtor(self->helpPanes, 1);
            self->helpPanes = NULL;
        }
        if (self->messagePanes != NULL) {
            CTextPaneSet_dtor(self->messagePanes, 1);
            self->messagePanes = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
