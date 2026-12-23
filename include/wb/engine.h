#include "types.h"
#include "m2c_macros.h"
/* Main program range 0x80013260-0x80040000: system, scene, racer and card duel.
 * Offsets come from the disassembly. unkXX arrays are gaps nobody has explained yet.
 * u8 u16 u32 s8 s16 s32 f32 f64 are defined elsewhere. Pointers are 4 bytes. */
#ifndef DOCS_STRUCTS_ENGINE_H
#define DOCS_STRUCTS_ENGINE_H

typedef struct Vec3f Vec3f;
typedef struct Quatf Quatf;
typedef struct Mtx34f Mtx34f;
typedef struct Bezier Bezier;
typedef struct ColorRGBA ColorRGBA;
typedef struct MemBlock MemBlock;
typedef struct MemHeap MemHeap;
typedef struct CLwTask CLwTask;
typedef struct TaskManager TaskManager;
typedef struct GameSystem GameSystem;
typedef struct CLwGraphics CLwGraphics;
typedef struct SceneLayer SceneLayer;
typedef struct SceneManager SceneManager;
typedef struct DebugFontEntry DebugFontEntry;
typedef struct DebugFont DebugFont;
typedef struct File File;
typedef struct FileRequest FileRequest;
typedef struct FileEntry FileEntry;
typedef struct FileManager FileManager;
typedef struct Pad Pad;
typedef struct PadManager PadManager;
typedef struct ScreenFilter ScreenFilter;
typedef struct Effect Effect;
typedef struct EffectManager EffectManager;
typedef struct Model Model;
typedef struct Motion Motion;
typedef struct DuelEffect DuelEffect;
typedef struct RacerDuel RacerDuel;
typedef struct Racer Racer;
typedef struct RaceCamera RaceCamera;
typedef struct RaceRacerSetup RaceRacerSetup;
typedef struct RaceSetup RaceSetup;
typedef struct RaceManager RaceManager;

struct Vec3f { /* size 0xC */
    /* 0x000 */ f32 x;
    /* 0x004 */ f32 y;
    /* 0x008 */ f32 z;
};

struct Quatf { /* size 0x10 */
    /* 0x000 */ f32 x;
    /* 0x004 */ f32 y;
    /* 0x008 */ f32 z;
    /* 0x00C */ f32 w;
};

struct Mtx34f { /* size 0x30 */
    /* 0x000 */ f32 m[3][4];
};

struct Bezier { /* size 0x30 */
    /* 0x000 */ Vec3f points[4];
};

struct ColorRGBA { /* size 0x4 */
    /* 0x000 */ u8 r;
    /* 0x001 */ u8 g;
    /* 0x002 */ u8 b;
    /* 0x003 */ u8 a;
};

/* block header, user data follows; the word before user data points back here */
struct MemBlock { /* size 0x94 */
    /* 0x000 */ MemBlock *left;
    /* 0x004 */ MemBlock *right;
    /* 0x008 */ MemBlock *parent;
    /* 0x00C */ u8 color;
    /* 0x00D */ u8 unkD[0x3];
    /* 0x010 */ u32 key; /* size used for the tree order */
    /* 0x014 */ u32 magic; /* 0x1E240 */
    /* 0x018 */ s32 state; /* 0 free, 2 waiting to be freed */
    /* 0x01C */ u32 size;
    /* 0x020 */ u8 unk20[0x4];
    /* 0x024 */ void *data;
    /* 0x028 */ MemBlock *prev;
    /* 0x02C */ MemBlock *next;
    /* 0x030 */ MemBlock *nextPending;
    /* 0x034 */ u8 unk34[0x4];
    /* 0x038 */ char name[0x40];
    /* 0x078 */ u8 unk78[0x4];
    /* 0x07C */ s32 heapId;
    /* 0x080 */ u8 unk80[0x10];
    /* 0x090 */ MemBlock *self;
};

/* two of these at 802A4D8C (id 1000) and 802A4DBC (id 2000) */
struct MemHeap { /* size 0x30 */
    /* 0x000 */ void *start;
    /* 0x004 */ u32 size;
    /* 0x008 */ u8 unk8[0x4];
    /* 0x00C */ MemBlock *pendingFree;
    /* 0x010 */ s32 blockCount;
    /* 0x014 */ u32 usedBytes;
    /* 0x018 */ s32 defaultAlign;
    /* 0x01C */ MemBlock *treeRoot;
    /* 0x020 */ s32 heapId;
    /* 0x024 */ u8 unk24[0xC];
};

/* vtable 802675F0; the base of about 46 game tasks */
struct CLwTask { /* size 0x14 */
    /* 0x000 */ s32 state; /* see docs/regions/engine.md */
    /* 0x004 */ s32 priority; /* list 0-3 */
    /* 0x008 */ CLwTask *next;
    /* 0x00C */ CLwTask *prev;
    /* 0x010 */ void **vtable;
};

/* 803B1E88 */
struct TaskManager { /* size 0x20 */
    /* 0x000 */ CLwTask *heads[4];
    /* 0x010 */ CLwTask *tails[4];
};

/* 803B1E90 */
struct GameSystem { /* size 0x1C */
    /* 0x000 */ u8 running;
    /* 0x001 */ u8 pauseMode1;
    /* 0x002 */ u8 pauseMode2;
    /* 0x003 */ u8 unk3[0x5];
    /* 0x008 */ s32 exitMode; /* 0 reset, 1 Wii menu, 2 power off, 3 other */
    /* 0x00C */ s32 exitPhase; /* 0 none, 3 final */
    /* 0x010 */ u8 unk10[0x1];
    /* 0x011 */ u8 homeWasOpen;
    /* 0x012 */ u8 unk12[0x2];
    /* 0x014 */ s32 homeCounter; /* set to 0x12, counts down */
    /* 0x018 */ u8 exitDisabled;
    /* 0x019 */ u8 unk19[0x3];
};

/* 803B1E98 */
struct CLwGraphics { /* size 0x38 */
    /* 0x000 */ u8 unk0[0x4];
    /* 0x004 */ void *xfb[2];
    /* 0x00C */ void *fifo;
    /* 0x010 */ s32 tvFormat;
    /* 0x014 */ u32 xfbSize;
    /* 0x018 */ u8 widescreen;
    /* 0x019 */ u8 unk19[0x1];
    /* 0x01A */ u16 width;
    /* 0x01C */ u16 height;
    /* 0x01E */ u8 unk1E[0x4];
    /* 0x022 */ ColorRGBA clearColor;
    /* 0x026 */ u8 clearChanged;
    /* 0x027 */ u8 unk27[0x1];
    /* 0x028 */ u32 lastRetrace;
    /* 0x02C */ u8 halfRate; /* 30 fps */
    /* 0x02D */ u8 thirdRate; /* 20 fps */
    /* 0x02E */ u8 unk2E[0xA];
};

/* 28 layers in SceneManager */
struct SceneLayer { /* size 0x110 */
    /* 0x000 */ s32 index;
    /* 0x004 */ s32 viewportX;
    /* 0x008 */ s32 viewportY;
    /* 0x00C */ s32 viewportW;
    /* 0x010 */ s32 viewportH;
    /* 0x014 */ s32 scissorX;
    /* 0x018 */ s32 scissorY;
    /* 0x01C */ s32 scissorW;
    /* 0x020 */ s32 scissorH;
    /* 0x024 */ Vec3f cameraPos;
    /* 0x030 */ Vec3f cameraTarget;
    /* 0x03C */ Vec3f cameraUp;
    /* 0x048 */ f32 fovy;
    /* 0x04C */ f32 aspect;
    /* 0x050 */ f32 nearZ;
    /* 0x054 */ f32 farZ;
    /* 0x058 */ f32 twist;
    /* 0x05C */ u8 useTwist;
    /* 0x05D */ u8 ortho;
    /* 0x05E */ u8 unk5E[0x2];
    /* 0x060 */ f32 orthoWidth;
    /* 0x064 */ f32 orthoHeight;
    /* 0x068 */ s32 cameraIndex;
    /* 0x06C */ ColorRGBA lightColor;
    /* 0x070 */ Vec3f lightPos;
    /* 0x07C */ ColorRGBA ambientColor;
    /* 0x080 */ Mtx34f viewMtx;
    /* 0x0B0 */ f32 projMtx[4][4];
    /* 0x0F0 */ void *scnRoot; /* nw4r g3d ScnRoot */
    /* 0x0F4 */ s32 objectMax;
    /* 0x0F8 */ s32 objectCount;
    /* 0x0FC */ void **objects;
    /* 0x100 */ u8 unk100[0x4];
    /* 0x104 */ u32 flags;
    /* 0x108 */ u8 fadeEnabled;
    /* 0x109 */ u8 fadeR;
    /* 0x10A */ u8 fadeG;
    /* 0x10B */ u8 fadeB;
    /* 0x10C */ u8 fadeA;
    /* 0x10D */ u8 unk10D[0x3];
};

/* 803B1EC0 */
struct SceneManager { /* size 0x40 */
    /* 0x000 */ SceneLayer *layers;
    /* 0x004 */ void *scnRoots[9];
    /* 0x028 */ ScreenFilter *filter;
    /* 0x02C */ u8 unk2C;
    /* 0x02D */ u8 homeOpen;
    /* 0x02E */ u8 fadeR;
    /* 0x02F */ u8 fadeG;
    /* 0x030 */ u8 fadeB;
    /* 0x031 */ u8 fadeA;
    /* 0x032 */ u8 fadeEnabled;
    /* 0x033 */ u8 calcEnabled;
    /* 0x034 */ void *preDrawCallback; /* void (*)(int layer, void* arg) */
    /* 0x038 */ void *preDrawArg;
    /* 0x03C */ u8 captureRequested;
    /* 0x03D */ u8 captureDraw;
    /* 0x03E */ u8 captureAlpha;
    /* 0x03F */ u8 unk3F[0x1];
};

struct DebugFontEntry { /* size 0x114 */
    /* 0x000 */ f32 x;
    /* 0x004 */ f32 y;
    /* 0x008 */ f32 z;
    /* 0x00C */ f32 scale;
    /* 0x010 */ u32 color;
    /* 0x014 */ char text[0x100];
};

/* 803B1EA0 */
struct DebugFont { /* size 0x2281C */
    /* 0x000 */ s32 count;
    /* 0x004 */ DebugFontEntry entries[512];
    /* 0x22804 */ u8 enabled;
    /* 0x22805 */ u8 unk22805[0x3];
    /* 0x22808 */ void *textWriter;
    /* 0x2280C */ void *font; /* nw4r ut ResFont */
    /* 0x22810 */ void *file;
    /* 0x22814 */ u8 ready;
    /* 0x22815 */ u8 unk22815[0x3];
    /* 0x22818 */ void *buffer;
};

struct File { /* size 0x10C */
    /* 0x000 */ char path[0x100];
    /* 0x100 */ s32 requestId;
    /* 0x104 */ s32 entryId; /* -1 until the read has finished */
    /* 0x108 */ u8 byRequestId; /* find the entry by request id, not by path */
    /* 0x109 */ u8 unk109[0x3];
};

struct FileRequest { /* size 0x11C */
    /* 0x000 */ s32 id; /* -1 free */
    /* 0x004 */ char path[0x100];
    /* 0x104 */ s8 priority; /* smaller first */
    /* 0x105 */ u8 unk105[0x3];
    /* 0x108 */ FileRequest *prev;
    /* 0x10C */ FileRequest *next;
    /* 0x110 */ u8 unk110[0x4];
    /* 0x114 */ void *buffer;
    /* 0x118 */ u8 unk118[0x4];
};

struct FileEntry { /* size 0x118 */
    /* 0x000 */ s32 id; /* -1 free */
    /* 0x004 */ s32 requestId;
    /* 0x008 */ char path[0x100];
    /* 0x108 */ void *data;
    /* 0x10C */ s32 size;
    /* 0x110 */ s32 refCount;
    /* 0x114 */ s32 ownsData;
};

/* 803B1EA8 */
struct FileManager { /* size 0x4FB58 */
    /* 0x000 */ s32 nextRequestId;
    /* 0x004 */ s32 nextEntryId;
    /* 0x008 */ s32 requestCount;
    /* 0x00C */ s32 entryCount;
    /* 0x010 */ u8 dvdFileInfo[0x3C];
    /* 0x04C */ u8 fileOpen;
    /* 0x04D */ u8 unk4D[0x3];
    /* 0x050 */ FileRequest current;
    /* 0x16C */ u8 unk16C[0x8];
    /* 0x174 */ FileRequest requests[512];
    /* 0x23974 */ FileEntry entries[640];
    /* 0x4F574 */ FileRequest *requestHead;
    /* 0x4F578 */ u8 unk4F578[0x4];
    /* 0x4F57C */ s32 driveState;
    /* 0x4F580 */ s32 archiveCount;
    /* 0x4F584 */ u8 unk4F584[0x280];
    /* 0x4F804 */ void *readBuffer0; /* 0x8000 bytes */
    /* 0x4F808 */ void *readBuffer1; /* 0x8000 bytes */
    /* 0x4F80C */ u8 unk4F80C[0x34];
    /* 0x4F840 */ u8 thread[0x318]; /* OSThread */
};

struct Pad { /* size 0x90 */
    /* 0x000 */ s32 probeResult;
    /* 0x004 */ s32 deviceState; /* 0 core, 1 nunchuk, 2 classic, 0xFD none */
    /* 0x008 */ s32 connectTimer;
    /* 0x00C */ u32 hold; /* KPADStatus starts here */
    /* 0x010 */ u32 trig;
    /* 0x014 */ u32 release;
    /* 0x018 */ Vec3f acc;
    /* 0x024 */ u8 unk24[0x44];
    /* 0x068 */ u8 devType;
    /* 0x069 */ s8 remoteError;
    /* 0x06A */ u8 unk6A[0x1];
    /* 0x06B */ u8 dataFormat;
    /* 0x06C */ u8 unk6C[0x24];
};

/* 803B1EB8 */
struct PadManager { /* size 0x3F90 */
    /* 0x000 */ Pad pads[4];
    /* 0x240 */ u8 ready;
    /* 0x241 */ u8 unk241[0x2B];
    /* 0x26C */ s32 motionMode;
    /* 0x270 */ u8 enabled[4];
    /* 0x274 */ u8 unk274[0x4];
    /* 0x278 */ s32 gameDataResult[4];
    /* 0x288 */ s32 gameDataError[4];
    /* 0x298 */ s32 gameDataState[4]; /* 1 check read, 2 read, 3 write, 4 verify read, 5 done */
    /* 0x2A8 */ s32 gameDataRetry[4];
    /* 0x2B8 */ u8 gameDataCheck[4][0xF30];
    /* 0x3F78 */ void *gameDataBuffer[4];
    /* 0x3F88 */ u16 gameDataSize[4];
};

struct ScreenFilter { /* size 0xC */
    /* 0x000 */ void *outlineTexture;
    /* 0x004 */ void *captureTexture;
    /* 0x008 */ u8 unk8[0x4];
};

struct Effect { /* size 0x64 */
    /* 0x000 */ void *instance; /* bpc effect instance */
    /* 0x004 */ void *textures;
    /* 0x008 */ s32 textureCount;
    /* 0x00C */ u32 flags; /* 1 use mtx */
    /* 0x010 */ Vec3f pos;
    /* 0x01C */ Vec3f scale;
    /* 0x028 */ Vec3f rot;
    /* 0x034 */ Mtx34f mtx;
};

/* 803B1EE8 */
struct EffectManager { /* size 0x9E8 */
    /* 0x000 */ void *workBuffer; /* 0x4BD640 bytes */
    /* 0x004 */ void *device;
    /* 0x008 */ void *renderer;
    /* 0x00C */ void *files[100];
    /* 0x19C */ s32 fileCount;
    /* 0x1A0 */ Effect *drawList[512];
    /* 0x9A0 */ s32 drawCount;
    /* 0x9A4 */ Effect *drawList2D[16];
    /* 0x9E4 */ s32 drawCount2D;
};

struct Model { /* size 0x34 */
    /* 0x000 */ void *resFile;
    /* 0x004 */ void *scnMdl; /* nw4r g3d ScnMdl */
    /* 0x008 */ void *resMdl;
    /* 0x00C */ Vec3f pos;
    /* 0x018 */ Vec3f rot;
    /* 0x024 */ Vec3f scale;
    /* 0x030 */ u32 flags; /* 1 owns the resource, 0x10000000 not found */
};

struct Motion { /* size 0x14 */
    /* 0x000 */ void *resFile;
    /* 0x004 */ void *anmObj; /* nw4r g3d AnmObjChrRes */
    /* 0x008 */ u32 flags;
    /* 0x00C */ s32 frameCount;
    /* 0x010 */ f32 rate;
};

/* active card effect */
struct DuelEffect { /* size 0xC */
    /* 0x000 */ s16 type; /* effect id, 0 free */
    /* 0x002 */ s16 value;
    /* 0x004 */ s16 value2;
    /* 0x006 */ s16 time; /* frames */
    /* 0x008 */ s32 id;
};

/* card game state of one racer */
struct RacerDuel { /* size 0x490 */
    /* 0x000 */ void *resource;
    /* 0x004 */ void *telop; /* 800A3908 object */
    /* 0x008 */ Racer *racer;
    /* 0x00C */ void *monster;
    /* 0x010 */ RaceManager *raceManager;
    /* 0x014 */ u8 unk14[0x4];
    /* 0x018 */ void *modelEffect;
    /* 0x01C */ void *magicEffects[2];
    /* 0x024 */ u8 unk24[0x8];
    /* 0x02C */ Effect *effect;
    /* 0x030 */ u8 unk30[0xC];
    /* 0x03C */ s32 barrierTypes[2];
    /* 0x044 */ void *barrierModels[2];
    /* 0x04C */ u8 unk4C[0x4];
    /* 0x050 */ s16 deck[25];
    /* 0x082 */ s16 deckCount;
    /* 0x084 */ s16 deckPos;
    /* 0x086 */ s16 handCount;
    /* 0x088 */ s16 hand[6];
    /* 0x094 */ u32 handFlags[6]; /* bit 0 cannot be played, 0x10000 being removed */
    /* 0x0AC */ s16 handState[6];
    /* 0x0B8 */ s16 handTimer[6];
    /* 0x0C4 */ u8 unkC4[0x2];
    /* 0x0C6 */ s16 discardCount;
    /* 0x0C8 */ u8 unkC8[0x2];
    /* 0x0CA */ s16 setCount;
    /* 0x0CC */ s16 setCards[3];
    /* 0x0D2 */ u8 unkD2[0x2];
    /* 0x0D4 */ u32 setFlags[3];
    /* 0x0E0 */ s16 setState[3];
    /* 0x0E6 */ s16 setTimer[3];
    /* 0x0EC */ u8 unkEC[0x2];
    /* 0x0EE */ s16 usedCards[25];
    /* 0x120 */ s16 usedCount;
    /* 0x122 */ s16 lifePoints; /* 0-9999, start 4000 */
    /* 0x124 */ s16 prevLifePoints;
    /* 0x126 */ s16 dCounter; /* 0-12 */
    /* 0x128 */ s16 dGauge; /* 1000 gives one counter */
    /* 0x12A */ s16 gaugeRate;
    /* 0x12C */ s16 unk12C;
    /* 0x12E */ u8 hudEnabled;
    /* 0x12F */ u8 unk12F[0x1];
    /* 0x130 */ u32 flags;
    /* 0x134 */ s16 racerIndex;
    /* 0x136 */ s16 unk136;
    /* 0x138 */ s16 effect48Value;
    /* 0x13A */ u8 unk13A[0x2];
    /* 0x13C */ s32 nextEffectId;
    /* 0x140 */ s32 effectId; /* id given to effects of the current card */
    /* 0x144 */ DuelEffect effects[20];
    /* 0x234 */ s16 lastTrap;
    /* 0x236 */ s16 effect6Value;
    /* 0x238 */ u8 unk238[0x2];
    /* 0x23A */ s16 costModifierA;
    /* 0x23C */ s16 costModifierB;
    /* 0x23E */ s16 handCursor;
    /* 0x240 */ s16 prevHandCursor;
    /* 0x242 */ u8 unk242[0x2];
    /* 0x244 */ s16 fieldMonster; /* card number, -1 none */
    /* 0x246 */ s16 pendingCard;
    /* 0x248 */ s16 pendingHandSlot;
    /* 0x24A */ u8 attackRequest;
    /* 0x24B */ u8 unk24B[0x1];
    /* 0x24C */ s16 busyCard;
    /* 0x24E */ s16 lastCount; /* result used by value kind 11 */
    /* 0x250 */ u8 unk250[0xC];
    /* 0x25C */ s32 lastValue; /* result used by value kinds 9 and 12 */
    /* 0x260 */ u8 unk260[0x4];
    /* 0x264 */ s16 effect49Value;
    /* 0x266 */ u8 unk266[0x2];
    /* 0x268 */ u32 usedTrapBits[4]; /* once per lap */
    /* 0x278 */ s32 timer278;
    /* 0x27C */ u8 destinyDrawUsed;
    /* 0x27D */ u8 affected[8];
    /* 0x285 */ u8 unk285[0x7];
    /* 0x28C */ u32 statusBits;
    /* 0x290 */ u8 unk290[0x2];
    /* 0x292 */ s16 effect36Count;
    /* 0x294 */ s16 barrierCount;
    /* 0x296 */ s16 logCount;
    /* 0x298 */ s16 logCards[10];
    /* 0x2AC */ s16 logSources[10];
    /* 0x2C0 */ s32 logTypes[5];
    /* 0x2D4 */ u8 unk2D4[0x24];
    /* 0x2F8 */ u8 lifeChanged;
    /* 0x2F9 */ u8 unk2F9[0x3];
    /* 0x2FC */ Mtx34f mtx2FC;
    /* 0x32C */ Mtx34f mtx32C;
    /* 0x35C */ Mtx34f mtx35C;
    /* 0x38C */ Mtx34f barrierMtx[2];
    /* 0x3EC */ u8 unk3EC[0x4];
    /* 0x3F0 */ s32 showMessages[4]; /* -1 free */
    /* 0x400 */ s32 hideMessages[4]; /* -1 free */
    /* 0x410 */ u8 unk410[0x4];
    /* 0x414 */ s32 activationType;
    /* 0x418 */ s32 activationTimer;
    /* 0x41C */ s16 *eventData;
    /* 0x420 */ s16 eventValue;
    /* 0x422 */ u8 finishMessageShown;
    /* 0x423 */ u8 unk423[0x1];
    /* 0x424 */ s32 statMonstersLost;
    /* 0x428 */ s32 stat428;
    /* 0x42C */ s32 statMonsterDamage;
    /* 0x430 */ u8 unk430[0x8];
    /* 0x438 */ s32 statTrapsUsed;
    /* 0x43C */ u8 unk43C[0x54];
};

struct Racer { /* size 0x5CC */
    /* 0x000 */ void *controller; /* active one of the three below */
    /* 0x004 */ void *playerCtrl; /* CRacePlayerCtrl */
    /* 0x008 */ void *aiCtrl; /* CRaceAICtrl */
    /* 0x00C */ void *tutorialCtrl; /* CRaceTutorialCtrl */
    /* 0x010 */ RacerDuel *duel;
    /* 0x014 */ void *monster;
    /* 0x018 */ u8 unk18[0x4];
    /* 0x01C */ void *telop;
    /* 0x020 */ void *stage;
    /* 0x024 */ RaceManager *raceManager;
    /* 0x028 */ void *resource;
    /* 0x02C */ s32 index;
    /* 0x030 */ u8 isHuman;
    /* 0x031 */ u8 unk31[0x7];
    /* 0x038 */ void *effect38;
    /* 0x03C */ void *effect3C;
    /* 0x040 */ Model *models40[2];
    /* 0x048 */ void *models48[2];
    /* 0x050 */ void *resources50[2];
    /* 0x058 */ u8 unk58[0x10];
    /* 0x068 */ void *anims68[2];
    /* 0x070 */ u8 unk70[0x4];
    /* 0x074 */ void *effect74;
    /* 0x078 */ u8 unk78[0x8];
    /* 0x080 */ Model *models80[2];
    /* 0x088 */ u8 unk88[0x14];
    /* 0x09C */ Motion *motion9C;
    /* 0x0A0 */ u8 unkA0[0x18];
    /* 0x0B8 */ void *motionBlend;
    /* 0x0BC */ u8 unkBC[0x4];
    /* 0x0C0 */ void *anims[2];
    /* 0x0C8 */ u8 unkC8[0x4];
    /* 0x0CC */ s32 resultMotionA;
    /* 0x0D0 */ u8 unkD0[0x4];
    /* 0x0D4 */ s32 resultMotionB;
    /* 0x0D8 */ u8 unkD8[0xA0];
    /* 0x178 */ Model *models178[5];
    /* 0x18C */ Mtx34f mtx18C[5];
    /* 0x27C */ s16 tireEffectType[3];
    /* 0x282 */ u8 unk282[0x2];
    /* 0x284 */ Effect *tireEffects[3];
    /* 0x290 */ s32 tireEffectTime[3];
    /* 0x29C */ Effect *effects29C[7];
    /* 0x2B8 */ Vec3f monsterPos;
    /* 0x2C4 */ Vec3f followOffset;
    /* 0x2D0 */ u8 unk2D0[0x8];
    /* 0x2D8 */ Vec3f boxSize;
    /* 0x2E4 */ u8 unk2E4[0x8];
    /* 0x2EC */ f32 maxSteer;
    /* 0x2F0 */ Vec3f startPos;
    /* 0x2FC */ f32 startAngle;
    /* 0x300 */ u8 unk300[0x8];
    /* 0x308 */ f32 angleY; /* radians */
    /* 0x30C */ Mtx34f worldMtx;
    /* 0x33C */ Mtx34f mtx33C;
    /* 0x36C */ Mtx34f bodyMtx;
    /* 0x39C */ Mtx34f headingMtx;
    /* 0x3CC */ Mtx34f mtx3CC;
    /* 0x3FC */ Mtx34f mtx3FC;
    /* 0x42C */ Vec3f pos;
    /* 0x438 */ Vec3f velocity;
    /* 0x444 */ u8 unk444[0x24];
    /* 0x468 */ u8 steerLocked;
    /* 0x469 */ u8 unk469[0x7];
    /* 0x470 */ void *surface;
    /* 0x474 */ u8 unk474;
    /* 0x475 */ u8 unk475[0x7];
    /* 0x47C */ f32 accel;
    /* 0x480 */ f32 brake;
    /* 0x484 */ f32 steer;
    /* 0x488 */ u8 reverse;
    /* 0x489 */ u8 unk489[0x3];
    /* 0x48C */ f32 steerSmooth;
    /* 0x490 */ f32 steerAngle;
    /* 0x494 */ u8 unk494[0x34];
    /* 0x4C8 */ void *modelParam;
    /* 0x4CC */ void *bikeParam;
    /* 0x4D0 */ void *rigidBody;
    /* 0x4D4 */ void *engine;
    /* 0x4D8 */ void *wheels[2];
    /* 0x4E0 */ f32 tilt;
    /* 0x4E4 */ void *collision;
    /* 0x4E8 */ void *collision2;
    /* 0x4EC */ void *contacts; /* 3 records of 0x48 */
    /* 0x4F0 */ void *contacts2; /* 5 records of 0x48 */
    /* 0x4F4 */ s32 speedLevel;
    /* 0x4F8 */ s32 accelLevel;
    /* 0x4FC */ s32 handlingLevel;
    /* 0x500 */ u8 wheelContact[2];
    /* 0x502 */ u8 unk502[0x2];
    /* 0x504 */ s32 rank;
    /* 0x508 */ u32 flags;
    /* 0x50C */ s16 downTimer;
    /* 0x50E */ s16 turnTimer; /* half turn animation, 30 frames */
    /* 0x510 */ u8 unk510[0x2];
    /* 0x512 */ s16 lap;
    /* 0x514 */ s16 maxLap;
    /* 0x516 */ s16 invincibleTimer;
    /* 0x518 */ s16 downCount;
    /* 0x51A */ u8 unk51A[0x6];
    /* 0x520 */ s32 timer520;
    /* 0x524 */ s32 rankAtLap;
    /* 0x528 */ s32 sound528;
    /* 0x52C */ f32 engineVolume;
    /* 0x530 */ f32 enginePitch;
    /* 0x534 */ f32 enginePitchExp;
    /* 0x538 */ f32 enginePitchStep;
    /* 0x53C */ f32 engineFade;
    /* 0x540 */ s32 engineSoundState;
    /* 0x544 */ s32 sound544;
    /* 0x548 */ s32 soundBoost;
    /* 0x54C */ s32 sound54C;
    /* 0x550 */ s32 sound550;
    /* 0x554 */ s32 soundSkid;
    /* 0x558 */ s32 sound558;
    /* 0x55C */ s32 sound55C;
    /* 0x560 */ u8 inTunnel;
    /* 0x561 */ u8 unk561[0x7];
    /* 0x568 */ u8 soundEnabled;
    /* 0x569 */ u8 unk569[0x7];
    /* 0x570 */ s32 blinkCounter;
    /* 0x574 */ s32 blinkInterval;
    /* 0x578 */ u8 blinkOn;
    /* 0x579 */ u8 unk579[0x1];
    /* 0x57A */ u8 modelEffectOn;
    /* 0x57B */ u8 unk57B[0x1];
    /* 0x57C */ void *modelEffect;
    /* 0x580 */ u8 spinning;
    /* 0x581 */ u8 unk581[0x3];
    /* 0x584 */ s32 spinTimer;
    /* 0x588 */ s32 noAccelTimer;
    /* 0x58C */ f32 speedLimit;
    /* 0x590 */ s32 hitSpinTimer;
    /* 0x594 */ u8 unk594[0xC];
    /* 0x5A0 */ u32 eventBits; /* 1 card gate, 2 counter gate, 4 card used, 8 trap used */
    /* 0x5A4 */ s32 timer5A4;
    /* 0x5A8 */ s16 finishState;
    /* 0x5AA */ u8 unk5AA[0x12];
    /* 0x5BC */ s32 retireState; /* 0 none, 1 started, 2 retiring, 3 retired */
    /* 0x5C0 */ s32 retireTimer;
    /* 0x5C4 */ u8 unk5C4[0x8];
};

struct RaceCamera { /* size 0x3C */
    /* 0x000 */ void *current;
    /* 0x004 */ void *behind; /* CRaceCameraBehind, mode 0 */
    /* 0x008 */ void *round; /* CRaceCameraRound */
    /* 0x00C */ void *replay; /* CRaceCameraReplay */
    /* 0x010 */ void *summon; /* CRaceCameraSummon */
    /* 0x014 */ void *course; /* CRaceCameraCourse */
    /* 0x018 */ void *back; /* CRaceCameraBack, mode 6 */
    /* 0x01C */ s32 mode;
    /* 0x020 */ s32 requestedMode; /* -1 none */
    /* 0x024 */ u8 lookBack;
    /* 0x025 */ u8 unk25[0x3];
    /* 0x028 */ Racer *target;
    /* 0x02C */ void *ranking;
    /* 0x030 */ Vec3f up;
};

/* one racer in RaceSetup */
struct RaceRacerSetup { /* size 0x34 */
    /* 0x000 */ u8 unk0[0x4];
    /* 0x004 */ s32 characterId;
    /* 0x008 */ u8 unk8[0x8];
    /* 0x010 */ s32 startPosition;
    /* 0x014 */ s32 pad;
    /* 0x018 */ void *deck;
    /* 0x01C */ s32 type; /* 1 CPU */
    /* 0x020 */ u8 unk20[0x14];
};

struct RaceSetup { /* size 0x1CC */
    /* 0x000 */ s32 mode; /* first state choice: 1, 2, 3, 4 */
    /* 0x004 */ s32 unk4;
    /* 0x008 */ u8 unk8[0x4];
    /* 0x00C */ s32 lapCount;
    /* 0x010 */ s32 racerCount;
    /* 0x014 */ s32 stageId;
    /* 0x018 */ u8 unk18[0x8];
    /* 0x020 */ s32 raceMode;
    /* 0x024 */ u8 unk24[0x8];
    /* 0x02C */ RaceRacerSetup racers[8];
};

/* size is a lower bound */
struct RaceManager { /* size 0x41C */
    /* 0x000 */ RaceSetup *setup;
    /* 0x004 */ void *resource;
    /* 0x008 */ Racer *racers[8];
    /* 0x028 */ void *stage;
    /* 0x02C */ void *ranking;
    /* 0x030 */ RaceCamera *cameras[4];
    /* 0x040 */ void *object40;
    /* 0x044 */ void *projectiles; /* 50 records of 0x140 */
    /* 0x048 */ void *telop;
    /* 0x04C */ void *collisionManager;
    /* 0x050 */ void *hud;
    /* 0x054 */ u8 unk54[0x4];
    /* 0x058 */ void *object58;
    /* 0x05C */ void *object5C;
    /* 0x060 */ Model *model60;
    /* 0x064 */ u8 unk64[0x4];
    /* 0x068 */ void *anim68;
    /* 0x06C */ u8 unk6C[0x4];
    /* 0x070 */ Vec3f skyCameraPos;
    /* 0x07C */ Vec3f skyCameraTarget;
    /* 0x088 */ u8 unk88[0x40];
    /* 0x0C8 */ s32 state; /* 0-15, jump table 802680D0 */
    /* 0x0CC */ u8 unkCC[0x4];
    /* 0x0D0 */ s32 prevState;
    /* 0x0D4 */ u8 unkD4[0x4];
    /* 0x0D8 */ s32 viewCountCopy;
    /* 0x0DC */ s32 racerCount;
    /* 0x0E0 */ s32 viewCount;
    /* 0x0E4 */ s32 countdown; /* 220 down to 0 */
    /* 0x0E8 */ u8 unkE8[0x4];
    /* 0x0EC */ s32 humanCount;
    /* 0x0F0 */ u8 unkF0[0x4];
    /* 0x0F4 */ s32 finishCount;
    /* 0x0F8 */ u8 unkF8[0x4];
    /* 0x0FC */ u8 unkFC;
    /* 0x0FD */ u8 unkFD[0x13];
    /* 0x110 */ void *debugMenu;
    /* 0x114 */ u8 unk114[0x4];
    /* 0x118 */ s32 bgmHandle;
    /* 0x11C */ u8 unk11C[0x1B0];
    /* 0x2CC */ s32 fadeState;
    /* 0x2D0 */ u8 fadeOut;
    /* 0x2D1 */ u8 unk2D1[0x3];
    /* 0x2D4 */ s32 fadeFrames;
    /* 0x2D8 */ s32 fadeCounter;
    /* 0x2DC */ u8 fadeAlpha;
    /* 0x2DD */ u8 fadeCleared;
    /* 0x2DE */ u8 unk2DE[0x1A];
    /* 0x2F8 */ s32 stepsPerFrame; /* 1 to 3 */
    /* 0x2FC */ u8 unk2FC[0x1C];
    /* 0x318 */ u8 pausedSound;
    /* 0x319 */ u8 paused;
    /* 0x31A */ u8 unk31A[0x1];
    /* 0x31B */ u8 hudStarted;
    /* 0x31C */ u8 unk31C[0xFC];
    /* 0x418 */ u8 soundEnabled;
    /* 0x419 */ u8 unk419[0x3];
};

#endif
