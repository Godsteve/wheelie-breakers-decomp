#include "types.h"
#include "m2c_macros.h"
/* Region 0x800C8000-0x80124C00: menus, deck editing, card shop, tuning, match-up, save.
 * Class names CXxxTask and CRaceCameraXxx come from RTTI; the other names describe behaviour.
 * u8..f64 are defined elsewhere. Pointers are 4 bytes. A size is given only when the allocation shows it. */
#ifndef WB_DOCS_MENU_H
#define WB_DOCS_MENU_H

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size 0xC */

typedef struct CLwTask {
    /* 0x0 */ s32 state;  /* 1 Init, 2 WaitLoad, 6 Exec, 8 ExecChild, 9/10 ended */
    /* 0x4 */ s32 priority;  /* index of the task list */
    /* 0x8 */ struct CLwTask * next;
    /* 0xC */ struct CLwTask * prev;
    /* 0x10 */ void * vtable;  /* base table lbl_802675F0 */
} CLwTask; /* size 0x14 */

/* Layout shared by CGPInterTask, CGPCompleteTask, CGPClearTask, CStoryClearTask, CStoryNextTask, CMatchUpTopTask */
typedef struct MenuTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ CLwTask * child;  /* polled by ExecChild */
    /* 0x18 */ s32 step;  /* 0 loading, 1 running */
    /* 0x1C */ void * menu;  /* small menu object */
    /* 0x20 */ void * menuCommon;  /* gMenu */
} MenuTask; /* size not known */

/* Menu object of the GP, story clear and match-up top tasks */
typedef struct MenuObject {
    /* 0x0 */ void * menuCommon;
    /* 0x4 */ void * view;
    /* 0x8 */ void * dialog;
    /* 0xC */ s32 state;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 result;  /* cursor returned by the view */
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1A */ u8 unk1A_[0x2];
    /* 0x1C */ const char * title;
    /* 0x20 */ u8 visible;
} MenuObject; /* size not known */

/* CodeWarrior pointer to member function */
typedef struct MatchUpState {
    /* 0x0 */ s32 thisDelta;
    /* 0x4 */ s32 vtblOffset;  /* -1: not virtual */
    /* 0x8 */ void * func;
} MatchUpState; /* size 0xC */

/* State table: lbl_80274328 */
typedef struct CMatchUpTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ void * raceSettings;  /* C6000 screen */
    /* 0x18 */ void * entry;  /* C0000 screen */
    /* 0x1C */ void * opponentSelect;  /* C5000 screen */
    /* 0x20 */ void * recipeSelect1P;  /* CDekkiSelectMainCpu */
    /* 0x24 */ void * recipeSelect2P;  /* C3210 screen */
    /* 0x28 */ void * recipeSelect4P;  /* C3310 screen */
    /* 0x2C */ void * unk2C;
    /* 0x30 */ void * unk30;
    /* 0x34 */ void * runnerSelect;  /* C2300 screen */
    /* 0x38 */ CLwTask * child;
    /* 0x3C */ u8 unk3C;
    /* 0x3D */ u8 unk3D_[0x3];
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ MatchUpState init;
    /* 0x58 */ MatchUpState exec;
    /* 0x64 */ MatchUpState draw;
} CMatchUpTask; /* size 0x70 */

typedef struct CTextPane {
    /* 0x0 */ Vec3f pos;
    /* 0xC */ Vec3f scale;
    /* 0x18 */ s32 align;  /* 0 left, 1 right, 2 centre */
    /* 0x1C */ s32 fontSize;  /* index */
    /* 0x20 */ char name[0x40];
    /* 0x60 */ s32 nameLength;
} CTextPane; /* size 0x64 */

typedef struct CTextPaneSet {
    /* 0x0 */ Vec3f pos;
    /* 0xC */ CTextPane * panes;
    /* 0x10 */ s32 count;
} CTextPaneSet; /* size 0x14 */

typedef struct CScrollList {
    /* 0x0 */ s16 top;
    /* 0x2 */ s16 iter;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 cursor;
    /* 0x8 */ s32 visible;
    /* 0xC */ s32 count;
    /* 0x10 */ void * items;
    /* 0x14 */ s32 emptyValue;
} CScrollList; /* size 0x18 */

typedef struct CCardThumb {
    /* 0x0 */ void * model;
    /* 0x4 */ Vec3f pos;
    /* 0x10 */ Vec3f scale;
    /* 0x1C */ s16 cardId;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F_[0x1];
    /* 0x20 */ void * anims[4];
} CCardThumb; /* size 0x30 */

typedef struct CCardSetEntry {
    /* 0x0 */ s32 id;
    /* 0x4 */ s32 inDeck;
    /* 0x8 */ s32 inStock;
} CCardSetEntry; /* size 0xC */

typedef struct CCardSet {
    /* 0x0 */ void * cardInfo;
    /* 0x4 */ CCardSetEntry entries[126];
    /* 0x5EC */ CCardSetEntry backup[126];
    /* 0xBD4 */ u8 unkBD4_[0x4];
    /* 0xBD8 */ s32 deckMax;
    /* 0xBDC */ u8 unkBDC_[0x4];
    /* 0xBE0 */ s32 deckCount;
    /* 0xBE4 */ s32 stockCount;
    /* 0xBE8 */ s32 backupCounts[3];
    /* 0xBF4 */ s32 stockList[126];
    /* 0xDEC */ s32 deckList[1024];
    /* 0x1DEC */ s32 backupStockList[126];
    /* 0x1FE4 */ s32 backupDeckList[1024];
    /* 0x2FE4 */ s32 viewIds[126];
    /* 0x31DC */ s32 viewIndex[126];
    /* 0x33D4 */ s32 viewCount;
    /* 0x33D8 */ u8 unk33D8_[0xC];
    /* 0x33E4 */ s32 categoryCount[4];
    /* 0x33F4 */ u8 source;
    /* 0x33F5 */ u8 filter;
    /* 0x33F6 */ u8 unk33F6_[0x2];
} CCardSet; /* size 0x33F8 */

typedef struct CCardListPanel {
    /* 0x0 */ u8 unk0_[0x1F0];
    /* 0x1F0 */ u8 slots[0xb20];  /* 4 slots of 0x2c8 bytes */
    /* 0xD10 */ u8 unkD10_[0x68];
    /* 0xD78 */ s32 tabCount[4];
    /* 0xD88 */ u8 unkD88_[0x38];
    /* 0xDC0 */ const char * tabNames[4];
    /* 0xDD0 */ u8 unkDD0;
    /* 0xDD1 */ u8 unkDD1;
    /* 0xDD2 */ s16 unkDD2;
    /* 0xDD4 */ Vec3f scale;
    /* 0xDE0 */ void * res;
} CCardListPanel; /* size 0xDE4 */

typedef struct CCardShop {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 done;
    /* 0x2 */ u8 next;
    /* 0x3 */ u8 busy;
    /* 0x4 */ CCardSet * cardSet;
    /* 0x8 */ void * menuCommon;
    /* 0xC */ CCardListPanel * panel;
    /* 0x10 */ void * dialog;
    /* 0x14 */ void * shopList;
    /* 0x18 */ CScrollList * scrollList;
    /* 0x1C */ u8 tab;
    /* 0x1D */ u8 dialogCursor;
    /* 0x1E */ u8 unk1E_[0x2];
    /* 0x20 */ void * model;
    /* 0x24 */ void * pane;
    /* 0x28 */ void * panes;
    /* 0x2C */ void * detail;  /* CCardDetailPanel */
    /* 0x30 */ const char * unk30[2];
    /* 0x38 */ s32 money;
    /* 0x3C */ const char * unk3C[3];
    /* 0x48 */ void * button;
    /* 0x4C */ Vec3f scale;
    /* 0x58 */ void * res;
    /* 0x5C */ s32 nunchuk;
} CCardShop; /* size 0x60 */

typedef struct CDeckRecipe {
    /* 0x0 */ char name[0x42];  /* length of the text part not proven */
    /* 0x42 */ s16 cards[25];
    /* 0x74 */ s16 count;
    /* 0x76 */ u8 unk76_[0x4];
} CDeckRecipe; /* size 0x7A */

typedef struct CDekkiRecipeList {
    /* 0x0 */ u8 focus;
    /* 0x1 */ u8 unk1_[0x3];
    /* 0x4 */ CDeckRecipe * recipes;
    /* 0x8 */ void * list;
    /* 0xC */ void * deckView;
    /* 0x10 */ u8 cardCursorX;
    /* 0x11 */ u8 cardCursorY;
    /* 0x12 */ u8 count;
    /* 0x13 */ u8 unk13_[0x1];
    /* 0x14 */ s32 used[30];
    /* 0x8C */ u8 unk8C_[0x28C];
    /* 0x318 */ void * unk318;
    /* 0x31C */ void * unk31C;
    /* 0x320 */ s16 focusCard;
    /* 0x322 */ u8 unk322_[0x2];
} CDekkiRecipeList; /* size 0x324 */

typedef struct CCardDetailPanel {
    /* 0x0 */ void * menuCommon;
    /* 0x4 */ void * res;
    /* 0x8 */ void * frameModel;
    /* 0xC */ Vec3f framePos;
    /* 0x18 */ void * frame2Model;
    /* 0x1C */ Vec3f frame2Pos;
    /* 0x28 */ u8 icons[0x54];  /* 3 parts of 0x1c: model, pos vec3, anims, count */
    /* 0x7C */ void * newMark;
    /* 0x80 */ CCardThumb * thumb;
    /* 0x84 */ u8 unk84;  /* starts 0xff */
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 unk86_[0x6];
    /* 0x8C */ CTextPane * pane8C;
    /* 0x90 */ u8 unk90_[0x4];
    /* 0x94 */ CTextPane * pane94;
    /* 0x98 */ u8 unk98_[0x4];
    /* 0x9C */ CTextPane * pane9C;
    /* 0xA0 */ u8 unkA0_[0x4];
    /* 0xA4 */ CTextPane * paneA4;
    /* 0xA8 */ u8 unkA8_[0x4];
    /* 0xAC */ CTextPane * paneAC;
    /* 0xB0 */ u8 unkB0_[0x4];
    /* 0xB4 */ CTextPane * paneB4;
    /* 0xB8 */ u8 unkB8_[0x4];
    /* 0xBC */ CTextPane * paneBC;
    /* 0xC0 */ u8 unkC0_[0x8];
    /* 0xC8 */ Vec3f thumbOffset;
    /* 0xD4 */ Vec3f scale;  /* x 0.75 in widescreen */
} CCardDetailPanel; /* size 0xE0 */

typedef struct CNewMark {
    /* 0x0 */ Vec3f scale;
    /* 0xC */ Vec3f pos;
    /* 0x18 */ Vec3f offset;
    /* 0x24 */ void * model;
    /* 0x28 */ void * * anims;
    /* 0x2C */ s32 animCount;
    /* 0x30 */ void * res;
} CNewMark; /* size 0x34 */

typedef struct CButtonGuide {
    /* 0x0 */ void * models[2];  /* Remote, Nunchuk */
    /* 0x8 */ Vec3f pos;
    /* 0x14 */ u8 modelIndex;
    /* 0x15 */ u8 unk15_[0x3];
    /* 0x18 */ s32 pad;
    /* 0x1C */ void * res;
    /* 0x20 */ Vec3f scale;
} CButtonGuide; /* size 0x2C */

typedef struct CErrorWindow {
    /* 0x0 */ void * models[5];
    /* 0x14 */ void * anims[6];  /* from m32_02 */
    /* 0x2C */ void * layoutModel;  /* Model1 */
    /* 0x30 */ void * panes[4];
    /* 0x40 */ Vec3f pos[5];  /* node positions of the layout model */
    /* 0x7C */ Vec3f scale;
    /* 0x88 */ s32 buttonCount;
    /* 0x8C */ const char * buttonText[2];
    /* 0x94 */ const char * message;
    /* 0x98 */ s32 cursor;
    /* 0x9C */ s32 unk9C;
} CErrorWindow; /* size not known */

typedef struct CPadErrTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ u8 unk14_[0x4];
    /* 0x18 */ CErrorWindow * window;
    /* 0x1C */ u8 unk1C_[0x4];
    /* 0x20 */ s32 unk20;  /* set to 1 for a lost connection */
    /* 0x24 */ u8 unk24_[0x1];
    /* 0x25 */ u8 watch[4];
    /* 0x29 */ u8 needConnect[4];
    /* 0x2D */ u8 unk2D[4];
    /* 0x31 */ u8 unk31[4];
    /* 0x35 */ u8 unk35_[0x3];
} CPadErrTask; /* size 0x38 */

typedef struct CFileDeleteTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ void * files[20];
    /* 0x64 */ void * buffers[20];
} CFileDeleteTask; /* size 0xB4 */

typedef struct CSaveLoadTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ u8 unk14_[0x4];
    /* 0x18 */ u8 done;
    /* 0x19 */ u8 result;
    /* 0x1A */ u8 unk1A_[0x2];
    /* 0x1C */ s32 mode;  /* 0 save when dirty, 1 save, 2 load, 3 create, 4 error */
    /* 0x20 */ u8 unk20_[0x4];
    /* 0x24 */ s32 status;  /* SaveDataManager_GetStatus */
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29_[0x3];
    /* 0x2C */ s32 step;
    /* 0x30 */ u8 unk30_[0x4];
} CSaveLoadTask; /* size 0x34 */

typedef struct CNowLoadingTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ u8 unk14_[0x4];
    /* 0x18 */ void * file;
    /* 0x1C */ void * modelNL;  /* H_NL */
    /* 0x20 */ void * modelH6000;  /* H6000 */
    /* 0x24 */ void * anim;
    /* 0x28 */ f32 mtx[12];
    /* 0x58 */ u8 visible;
} CNowLoadingTask; /* size not known */

typedef struct DsLink {
    /* 0x0 */ s32 state;
    /* 0x4 */ s32 unk4;  /* argument of the send call */
    /* 0x8 */ u8 thread[0x318];  /* thread object, real size not proven */
    /* 0x320 */ const void * data;
    /* 0x324 */ u32 dataSize;
} DsLink; /* size 0x328 */

typedef struct CKeybord {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ s32 result;
    /* 0x14 */ u8 unk14_[0x10];
} CKeybord; /* size 0x24 */

typedef struct CKeyboardWindow {
    /* 0x0 */ void * keyModels[150];  /* 75 keys, 2 models each */
    /* 0x258 */ void * keyAnims[146];
    /* 0x4A0 */ u8 unk4A0_[0x4];
    /* 0x4A4 */ void * confirmDialog;
    /* 0x4A8 */ void * messageDialog;
    /* 0x4AC */ u8 unk4AC_[0x38C];
    /* 0x838 */ s32 keyState[73];
    /* 0x95C */ s32 cursor;
    /* 0x960 */ u8 unk960_[0xB74];
    /* 0x14D4 */ char text[0x80];  /* buffer length not proven */
    /* 0x1554 */ s32 textLength;
    /* 0x1558 */ u8 unk1558;
    /* 0x1559 */ u8 confirmOpen;
    /* 0x155A */ u8 messageOpen;
    /* 0x155B */ u8 unk155B_[0x1];
    /* 0x155C */ s32 charWidth[17];  /* 1 or 2 bytes per letter */
    /* 0x15A0 */ s32 unk15A0;
    /* 0x15A4 */ u8 unk15A4_[0xC];
    /* 0x15B0 */ u8 unk15B0;
    /* 0x15B1 */ u8 unk15B1_[0x3];
    /* 0x15B4 */ s32 unk15B4;
} CKeyboardWindow; /* size 0x15B8 */

typedef struct CRaceCameraReplayBox {
    /* 0x0 */ Vec3f pos;
    /* 0xC */ Vec3f boxMin;
    /* 0x18 */ Vec3f boxMax;
    /* 0x24 */ Vec3f rot;
    /* 0x30 */ Vec3f cameraPos;
    /* 0x3C */ u8 unk3C_[0xC];
    /* 0x48 */ s32 type;
} CRaceCameraReplayBox; /* size 0x4C */

typedef struct CRaceCameraReplay {
    /* 0x0 */ void * vtable;
    /* 0x4 */ void * course;
    /* 0x8 */ void * racer;
    /* 0xC */ Vec3f eye;
    /* 0x18 */ Vec3f target;
    /* 0x24 */ u8 unk24_[0x54];
    /* 0x78 */ s32 mode;  /* 0 anim, other box cameras */
    /* 0x7C */ s32 cameraType;
    /* 0x80 */ s32 frame;
    /* 0x84 */ s32 boxIndex;  /* -1 none */
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
    /* 0x8A */ u8 unk8A_[0x2];
    /* 0x8C */ s32 boxCount;
    /* 0x90 */ CRaceCameraReplayBox * boxes;
    /* 0x94 */ void * res;
    /* 0x98 */ void * model;
    /* 0x9C */ void * unk9C;
    /* 0xA0 */ u8 unkA0;
    /* 0xA1 */ u8 unkA1;
    /* 0xA2 */ u8 unkA2_[0x2];
    /* 0xA4 */ u32 mtState[624];  /* MT19937 */
    /* 0xA64 */ s32 mtLeft;
    /* 0xA68 */ s32 mtSeeded;
    /* 0xA6C */ s32 unkA6C;
    /* 0xA70 */ s32 unkA70;
} CRaceCameraReplay; /* size 0xA74 */

typedef struct CRaceCameraSummon {
    /* 0x0 */ void * vtable;
    /* 0x4 */ void * course;
    /* 0x8 */ void * racer;
    /* 0xC */ Vec3f eye;
    /* 0x18 */ Vec3f target;
    /* 0x24 */ u8 unk24_[0x24];
    /* 0x48 */ void * res;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 frame;
    /* 0x54 */ s32 type;  /* 0..0x1f */
} CRaceCameraSummon; /* size not known */

typedef struct CRaceCameraBack {
    /* 0x0 */ void * vtable;
    /* 0x4 */ void * course;
    /* 0x8 */ void * racer;
    /* 0xC */ Vec3f eye;
    /* 0x18 */ Vec3f target;
    /* 0x24 */ u8 unk24_[0x24];
    /* 0x48 */ Vec3f eyeOffset[2];
    /* 0x60 */ Vec3f targetOffset[2];
    /* 0x78 */ Vec3f eyeVel;  /* smoothed value */
    /* 0x84 */ Vec3f targetVel;  /* smoothed value */
    /* 0x90 */ Vec3f racerPos;
    /* 0x9C */ u8 unk9C_[0xC];
    /* 0xA8 */ u8 reset;
    /* 0xA9 */ u8 unkA9_[0x7];
    /* 0xB0 */ Vec3f prevEye;
    /* 0xBC */ s32 offsetIndex;
} CRaceCameraBack; /* size not known */

typedef struct AIDifficulty {
    /* 0x0 */ u8 records[8][0x9c];
    /* 0x4E0 */ s32 levelId[8];  /* -1 none */
    /* 0x500 */ s32 recordIndex[8];  /* -1 none */
} AIDifficulty; /* size 0x520 */

typedef struct RaceAIData {
    /* 0x0 */ void * cardData;  /* AICardData, 0x11c */
    /* 0x4 */ AIDifficulty * difficulty;
    /* 0x8 */ u8 unk8;
} RaceAIData; /* size not known */

typedef struct RacerStatusHud4P {
    /* 0x0 */ void * res;
    /* 0x4 */ void * panelModels[4];
    /* 0x14 */ void * rankModels[4];
    /* 0x24 */ void * frameModel;
    /* 0x28 */ void * panelAnims[4];
    /* 0x38 */ void * rankAnims[4];
    /* 0x48 */ s32 visible;
    /* 0x4C */ u8 unk4C_[0xC];
    /* 0x58 */ s32 panelOn[4];
    /* 0x68 */ s32 racerCount;
    /* 0x6C */ Vec3f panelPos[4];
    /* 0x9C */ Vec3f rankPos[4];
    /* 0xCC */ Vec3f framePos;
    /* 0xD8 */ Vec3f scale;
} RacerStatusHud4P; /* size 0xE4 */

#endif
