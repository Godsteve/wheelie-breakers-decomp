/* game/menu/save_wii_remote_save__800DF91C.c: CWiiRemoteSave_WaitLoad. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800DF91C size 0x40C tested: polls, creates view and dialogs | live: held at 0: screen black; released: it appears */
#include "wb/menu.h"

/* wb-flags: -ipa file */
#pragma pool_strings on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct TextRef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 group;
    /* 0x8 */ s32 index;
} TextRef;

typedef struct RemoteSlot {
    /* 0x0 */ u8 remote;
    /* 0x1 */ u8 connected;
} RemoteSlot;

typedef struct RemoteSave {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ const char *texts[8];
    /* 0x24 */ const char *remoteNames[4];
    /* 0x34 */ u8 state;
    /* 0x38 */ void *menuData;
    /* 0x3C */ void *view;
    /* 0x40 */ void *saveSlot;
    /* 0x44 */ u8 cursor;
    /* 0x48 */ void *slotDialog;
    /* 0x4C */ void *confirmDialog;
    /* 0x50 */ void *messageDialog;
    /* 0x54 */ u8 dialogCursor;
    /* 0x58 */ CTextPaneSet *panes;
    /* 0x5C */ RemoteSlot slots[4];
    /* 0x64 */ const char *title;
    /* 0x68 */ const char *helpTexts[2];
    /* 0x70 */ u16 saveTitle[0x10];
} RemoteSave;

extern void *gTextData;
extern void *gFontMgr;
extern void *gMenuData;

void MenuData_Update(void *self);
u32 TextData_IsReady(void *self);
u32 MenuData_IsReady(void *self);
u32 FontMgr_IsFontLoaded(void *self, s32 font);
void *operator_new(u32 size, s32 heap);
void *CWiiRemoteSaveView_ctor(void *self);
void CWiiRemoteSaveView_SetCursor(void *self, u8 slot, u8 visible);
void CWiiRemoteSave_SetState(RemoteSave *self, u8 state);
void *CYesNoWindow_ctor(void *self);
void *MenuDialogYesNo_ctor(void *self);
void MenuDialogYesNo_Load(void *self, void *menuData);
void MenuDialogYesNo_Start(void *self);
void *MenuDialogOk_ctor(void *self);
void MenuDialogOk_Load(void *self, void *menuData);
void MenuDialogOk_Start(void *self);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *file);
void G3dResource_dtor(void *self, s32 flag);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_dtor(void *self, s32 flag);
s32 Model_FindNode(void *self, const char *name, void **node);
void *CTextPaneSet_ctor(void *self);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, void **node);
u32 strlen(const char *text);
s32 ENCConvertStringUtf8ToUtf16(u16 *dst, u32 *dstLength, const char *src, u32 *srcLength);

static const char sTitleText[] = "Yu-Gi-Oh! 5D's WB";
static const char *sSaveTitle = sTitleText;

typedef struct PaneName {
    const char *names[1];
} PaneName;


static inline void CreatePanes(RemoteSave *self) {
            void *panes;
            void *res;
            void *layoutModel;
            void *node;

            res = operator_new(4, 1);
            if (res != NULL) {
                res = G3dResource_ctor(res, MenuData_GetFile(gMenuData, 0));
            }
            layoutModel = operator_new(0x34, 1);
            if (layoutModel != NULL) {
                layoutModel = Model_ctorResByName(layoutModel, res, "e4020");
            }
            node = NULL;
            panes = operator_new(sizeof(CTextPaneSet), 1);
            if (panes != NULL) {
                panes = CTextPaneSet_ctor(panes);
            }
            self->panes = panes;
            {
                char name[0x20];
                PaneName pane = {"Model1"};

                memset(name, 0, sizeof(name));
                memcpy(name, pane.names[0], sizeof(name));
                Model_FindNode(layoutModel, name, &node);
                CTextPaneSet_CreateFromNode(self->panes, &node);
            }
            if (res != NULL) {
                G3dResource_dtor(res, 1);
            }
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
            }
}

static inline void SetTitle(RemoteSave *self) {
    u32 length = strlen(sSaveTitle);

    memset(self->saveTitle, 0, sizeof(self->saveTitle));
    ENCConvertStringUtf8ToUtf16(self->saveTitle, &length, sSaveTitle, &length);
}

static inline void *GetTextData(void) {
    return gTextData;
}

static inline void *GetFontMgr(void) {
    return gFontMgr;
}

static inline s32 IsLoaded(RemoteSave *self, void *textData) {
    void *fontMgr = GetFontMgr();

    MenuData_Update(self->menuData);
    return TextData_IsReady(textData) == 1 && MenuData_IsReady(self->menuData) == 1 && FontMgr_IsFontLoaded(fontMgr, 1) == 1 && FontMgr_IsFontLoaded(fontMgr, 2) == 1;
}

/* Waits for the files of the "write to Wii Remote" screen and then builds it: view, three dialogs, texts and
 * text panes. Returns 1 when ready, 0 while loading. */
s32 CWiiRemoteSave_WaitLoad(RemoteSave *self) {
    s32 i;

    if (IsLoaded(self, gTextData)) {
        void *object;

        /* view with the four places for Wii Remotes */
        object = operator_new(0xD8, 1);
        if (object != NULL) {
            object = CWiiRemoteSaveView_ctor(object);
        }
        self->view = object;
        CWiiRemoteSave_SetState(self, 2);
        CWiiRemoteSaveView_SetCursor(self->view, self->cursor, 1);
        /* window that names the chosen Wii Remote */
        object = operator_new(0xC0, 1);
        if (object != NULL) {
            object = CYesNoWindow_ctor(object);
        }
        self->slotDialog = object;
        /* yes/no question, then the message window */
        object = operator_new(0x134, 1);
        if (object != NULL) {
            object = MenuDialogYesNo_ctor(object);
        }
        self->confirmDialog = object;
        MenuDialogYesNo_Load(self->confirmDialog, self->menuData);
        MenuDialogYesNo_Start(self->confirmDialog);
        object = operator_new(0xEC, 1);
        if (object != NULL) {
            object = MenuDialogOk_ctor(object);
        }
        self->messageDialog = object;
        MenuDialogOk_Load(self->messageDialog, self->menuData);
        MenuDialogOk_Start(self->messageDialog);
        {
            /* eight texts for the questions and messages */
            TextRef refs[8] = {
                {17, 1, 1692}, {17, 1, 1702}, {17, 0, 1521}, {31, 0, 5012},
                {31, 0, 5017}, {31, 0, 5014}, {31, 0, 5011}, {31, 0, 5010},
            };

            s32 i;

            for (i = 0; i < 8; i++) {
                self->texts[i] = TextData_GetText(gTextData, refs[i].file, refs[i].group, refs[i].index);
            }
        }
        self->title = TextData_GetText(gTextData, 17, 2, 1413);
        {
            /* two help lines */
            TextRef refs[2] = {{17, 0, 1518}, {17, 1, 1611}};

            s32 i;

            for (i = 0; i < 2; i++) {
                self->helpTexts[i] = TextData_GetText(gTextData, refs[i].file, refs[i].group, refs[i].index);
            }
        }
        memset(self->remoteNames, 0, sizeof(self->remoteNames));
        {
            /* names of the four Wii Remotes */
            TextRef refs[4] = {{17, 0, 7924}, {17, 0, 7925}, {17, 0, 7926}, {17, 0, 7927}};

            s32 i;

            for (i = 0; i < 4; i++) {
                self->remoteNames[i] = TextData_GetText(gTextData, refs[i].file, refs[i].group, refs[i].index);
            }
        }
        CreatePanes(self);
        self->saveSlot = NULL;
        SetTitle(self);
        CWiiRemoteSave_SetState(self, 2);
        return 1;
    }
    return 0;
}
