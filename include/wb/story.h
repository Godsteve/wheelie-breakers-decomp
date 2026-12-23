#include "types.h"
#include "m2c_macros.h"
/* Wheelie Breakers (RYOEA4): structs of 0x800A0000-0x800C8000.
 * Class names from RTTI: every C...Task, CScriptTextWindow, CScriptObjBase,
 * CRaceTutorialCtrl. All other struct names are descriptive.
 * Pointers to types from other areas are void *. Layout: 32-bit PowerPC. */
#ifndef STORY_H
#define STORY_H

typedef struct StoryVec3 {
    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
} StoryVec3;

/* ---- task base (constructor 80014EB0, outside this range) ---- */
typedef struct CLwTask {
    s32 state;             /* 0x00 */
    s32 priority;          /* 0x04 */
    struct CLwTask *next;  /* 0x08 */
    struct CLwTask *prev;  /* 0x0C */
    void *vtable;          /* 0x10 */
    struct CLwTask *child; /* 0x14: task that is waited for */
    s32 step;              /* 0x18: used by the derived class */
} CLwTask;

/* CProfileSelect, COption, CTuneUp, CStorySelect, CStoryInter,
 * CStoryTitle and CGrandprix tasks */
typedef struct MenuTask {
    CLwTask base;   /* 0x00 */
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
} MenuTask;

typedef struct CProfileDataTask {
    CLwTask base;   /* 0x00 */
    s8 mode;        /* 0x1C */
    s8 fromTitle;   /* 0x1D */
    u8 unk1E[0x2];
    void *ctrl;     /* 0x20 */
    void *menuBase; /* 0x24 */
} CProfileDataTask;

typedef struct CStoryTask {
    CLwTask base;   /* 0x00 */
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
    void *loader;   /* 0x24 */
} CStoryTask;

typedef struct CTutorialMenuTask {
    CLwTask base;   /* 0x00 */
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
    u8 saveFlag;    /* 0x24 */
    u8 unk25[0x3];
} CTutorialMenuTask;

/* ---- story script ---- */
typedef struct ScriptSeEntry {
    void *handle; /* 0x0 */
    s32 soundId;  /* 0x4 */
    s32 delay;    /* 0x8 */
    u8 active;    /* 0xC */
    u8 unkD[0x3];
} ScriptSeEntry;

typedef struct ScriptTextLine {
    void *text;      /* 0x00 */
    u8 r;            /* 0x04 */
    u8 g;            /* 0x05 */
    u8 b;            /* 0x06 */
    u8 a;            /* 0x07 */
    u8 unk8[0x8];
    f32 unk10;       /* 0x10 */
    s32 length;      /* 0x14 */
    void *unk18;     /* 0x18: passed to the text draw */
    u8 used;         /* 0x1C */
    u8 typing;       /* 0x1D */
    u8 unk1E[0x2];
    s32 shownLength; /* 0x20 */
} ScriptTextLine;

typedef struct CScriptObjBase {
    void *vtable;  /* 0x00 */
    void *res;     /* 0x04 */
    void *model;   /* 0x08 */
    StoryVec3 pos; /* 0x0C */
    u8 state;      /* 0x18 */
    u8 unk19;
    u8 visible;    /* 0x1A */
    u8 unk1B;
} CScriptObjBase;

typedef struct CScriptTextWindow {
    CScriptObjBase base;   /* 0x00 */
    u8 unk1C[0x4];
    u8 unk20;              /* 0x20 */
    u8 lineCount;          /* 0x21 */
    u8 opened;             /* 0x22 */
    u8 unk23;
    ScriptTextLine *lines; /* 0x24: two lines */
    void *anims[2];        /* 0x28: evm_on, evm_off */
} CScriptTextWindow;

typedef struct ScriptResource {
    s32 state;                /* 0x00: 1 loading, 2 ready */
    u8 chrRequested[22];      /* 0x04 */
    u8 bgRequested[14];       /* 0x1A */
    u8 loadCount;             /* 0x28 */
    u8 unk29[0x3];
    void *chrFiles[22];       /* 0x2C */
    void *bgFiles[14];        /* 0x84 */
    void *bgSolidFiles[14];   /* 0xBC */
    void *commonFileA;        /* 0xF4 */
    void *commonFileB;        /* 0xF8 */
} ScriptResource;

typedef struct StoryScript {
    u8 state;                  /* 0x00 */
    u8 cmdStep;                /* 0x01: step of the running op */
    u8 cmdWork[0x1F];          /* 0x02: per-op work */
    u8 cmdIndex;               /* 0x21 */
    u8 unk22[0x2];
    f32 fade;                  /* 0x24 */
    f32 fadeStep;              /* 0x28 */
    void **chrs;               /* 0x2C: 22 CScriptChr pointers */
    void **bgs;                /* 0x30: 14 CScriptBg pointers */
    CScriptObjBase *curBg[2];  /* 0x34 */
    void **bgSolids;           /* 0x3C: 14 CScriptBgSolid pointers */
    CScriptTextWindow *window; /* 0x40 */
    void *reader;              /* 0x44 */
    ScriptResource *resource;  /* 0x48 */
    StoryVec3 bgPos;           /* 0x4C */
    StoryVec3 slotRight;       /* 0x58: +300 x is off screen */
    StoryVec3 slotCenter;      /* 0x64 */
    StoryVec3 slotLeft;        /* 0x70: -300 x is off screen */
    StoryVec3 bgInitPos;       /* 0x7C */
    ScriptTextLine *textLines; /* 0x88: two lines */
    void *textData;            /* 0x8C */
    void *bgmHandle;           /* 0x90 */
    ScriptSeEntry seQueue[16]; /* 0x94 */
} StoryScript;

typedef struct ScriptBgInfo {
    void *name; /* 0x0 */
    void *file; /* 0x4 */
} ScriptBgInfo;

typedef struct ScriptFileEntry {
    u8 isParent;    /* 0x000: 1 for the parent folder line */
    s8 name[0x200]; /* 0x001 */
} ScriptFileEntry;

typedef struct CStoryScriptTask {
    CLwTask base;           /* 0x0000 */
    ScriptFileEntry files[100]; /* 0x001C: names found in /Script */
    s32 fileCount;          /* 0xC880 */
    u8 dirName[0x200];      /* 0xC884 */
    s32 cursor;             /* 0xCA84 */
    s32 cursorTop;          /* 0xCA88 */
    s32 unkCA8C;            /* 0xCA8C */
    s32 stage;              /* 0xCA90 */
    s32 mode;               /* 0xCA94: 0 op, 2 win, 3 lose */
    StoryScript *script;    /* 0xCA98 */
} CStoryScriptTask;

/* ---- menu controllers and views ---- */
typedef struct MenuCtrl {
    void *menuBase; /* 0x00 */
    void *view;     /* 0x04 */
    void *dialog;   /* 0x08 */
    s32 state;      /* 0x0C: 1 active, 2 done */
    s32 unk10;      /* 0x10 */
    s32 cursor;     /* 0x14 */
    u8 unk18[0x4];
    void *title;    /* 0x1C */
    u8 unk20;       /* 0x20 */
    u8 deciding;    /* 0x21 */
    u8 unk22[0x2];
} MenuCtrl;

typedef struct OptionCtrl {
    void *menuBase;       /* 0x00 */
    void *topView;        /* 0x04 */
    void *soundView;      /* 0x08 */
    void *destinyView;    /* 0x0C */
    void *dataView;       /* 0x10: loaded, never drawn */
    void *editView;       /* 0x14 */
    void *dsLinkView;     /* 0x18 */
    u8 unk1C[0x4];
    void *cameraView;     /* 0x20: code at 80123000 */
    s32 state;            /* 0x24 */
    s32 page;             /* 0x28 */
    s32 cursor;           /* 0x2C */
    u8 unk30[0x4];
    void *title;          /* 0x34 */
    u8 topActive;         /* 0x38 */
    u8 unk39[0x7];
} OptionCtrl;

typedef struct TuneUpView {
    void *models[7];        /* 0x000 */
    void *dummyModels[7];   /* 0x01C */
    void *anims[36];        /* 0x038 */
    void *res;              /* 0x0C8 */
    StoryVec3 pos[6];       /* 0x0CC */
    StoryVec3 guidePos;     /* 0x114 */
    u8 unk120[0x8];
    s32 buttonState[6];     /* 0x128 */
    s32 cursor;             /* 0x140 */
    s32 ready;              /* 0x144 */
    StoryVec3 textPos[12];  /* 0x148 */
    StoryVec3 textSize[12]; /* 0x1D8 */
    s32 textFont[12];       /* 0x268 */
    s32 textAlign[12];      /* 0x298 */
    void *texts[12];        /* 0x2C8 */
    void *buttonGuide;      /* 0x2F8 */
    f32 wideScale;          /* 0x2FC */
    void *newMarks[3];      /* 0x300 */
    u8 newFlags[3];         /* 0x30C */
    u8 unk30F;
} TuneUpView;

/* ---- race voices ---- */
typedef struct RaceVoice {
    s16 riderChara[8];    /* 0x000: -1 none, 0 player without voice */
    u8 frontSpeaker[8];   /* 0x010: 1 plays without 3D position */
    s16 request[8];       /* 0x018: kind, 0 none */
    u8 requestFront[8];   /* 0x028 */
    void *handle[8];      /* 0x030 */
    u8 playingFront[8];   /* 0x050 */
    s32 requestTicket[8]; /* 0x058 */
    s32 playTicket[8];    /* 0x078 */
    s32 nextId[8][4];     /* 0x098: chained sound ids */
    u8 nextFront[8][4];   /* 0x118 */
    s32 unk138[8][4];     /* 0x138 */
    s32 naviIds[5];       /* 0x1B8 */
    void *naviHandle;     /* 0x1CC */
    void *preparedHandle; /* 0x1D0 */
    u8 prepared;          /* 0x1D4 */
    u8 unk1D5;
    s16 naviRequest;      /* 0x1D6 */
    s16 naviPlaying;      /* 0x1D8 */
    s16 naviArg0;         /* 0x1DA */
    s16 naviArg1;         /* 0x1DC */
    s16 naviArg2;         /* 0x1DE */
    void *raceManager;    /* 0x1E0 */
    u8 unk1E4;            /* 0x1E4 */
    u8 disabled;          /* 0x1E5 */
    u8 unk1E6[0x2];
    u8 blockRequests;     /* 0x1E8 */
    u8 unk1E9[0x3];
    s32 nextTicket;       /* 0x1EC */
    void *frontHandle;    /* 0x1F0 */
    s32 random1F4;        /* 0x1F4: 0-99 */
    s32 random1F8;        /* 0x1F8: 0-99 */
} RaceVoice;

/* ---- AI card tables ---- */
typedef struct AICondition {
    u8 unk0[0x2];
    u8 test;      /* 0x2: index in the test table 8026B688 */
    u8 unk3[0x7];
} AICondition;

typedef struct AIPriorityEntry {
    u16 card;        /* 0x0 */
    u16 baseScore;   /* 0x2 */
    u16 discardScore;/* 0x4 */
    u16 count;       /* 0x6 */
    u16 *conditions; /* 0x8 */
    u16 *scores;     /* 0xC */
} AIPriorityEntry;

typedef struct AIForbiddenEntry {
    u16 card;        /* 0x0 */
    u16 count;       /* 0x2 */
    u16 *conditions; /* 0x4 */
} AIForbiddenEntry;

typedef struct AICardData {
    void *priorities[21];            /* 0x000 */
    void *arqData;                   /* 0x054 */
    AICondition *conditions;         /* 0x058 */
    void *angData[3];                /* 0x05C */
    AIForbiddenEntry *forbidden[3];  /* 0x068 */
    void *aprData[21];               /* 0x074 */
    AIPriorityEntry *aprTables[21];  /* 0x0C8 */
} AICardData;

typedef struct AIPriority {
    AICardData *data;         /* 0x00 */
    AIPriorityEntry *entries; /* 0x04 */
    s32 entryCount;           /* 0x08 */
    void *owner[4];           /* 0x0C: +0x0C is passed to the tests */
    s32 unk1C;                /* 0x1C */
    s32 unk20;                /* 0x20 */
    void *targets[8];         /* 0x24 */
    s32 targetCount;          /* 0x44 */
    s32 unk48;                /* 0x48 */
    s32 unk4C;                /* 0x4C */
    f32 unk50[4];             /* 0x50 */
} AIPriority;

/* ---- others ---- */
typedef struct ModelGroup {
    void **models; /* 0x00 */
    void *group;   /* 0x04 */
    u8 unk8[0x28];
    s32 maxCount;  /* 0x30 */
    s32 count;     /* 0x34 */
} ModelGroup;

typedef struct CRaceTutorialCtrl {
    void *vtable;      /* 0x0 */
    void *raceManager; /* 0x4 */
    u8 unk8[0x4];
    s32 mode;          /* 0xC */
} CRaceTutorialCtrl;

typedef struct RaceMonsterHud {
    u8 unk0[0x30];
    void *plateModel;  /* 0x030 */
    u8 unk34[0x24];
    void *plateAnims[4]; /* 0x058 */
    u8 unk68[0x48];
    s32 visible;       /* 0x0B0 */
    u8 unkB4[0x6C];
    StoryVec3 pos;     /* 0x120 */
    u8 unk12C[0x10];
} RaceMonsterHud;

typedef struct RaceStatusHud {
    u8 unk0[0x24];
    s32 visible;  /* 0x24 */
    s32 icons[4]; /* 0x28 */
    u8 unk38[0x18];
} RaceStatusHud;

#endif
