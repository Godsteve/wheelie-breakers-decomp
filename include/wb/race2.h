#include "types.h"
#include "m2c_macros.h"
/* race2: 0x80078000-0x800A0000. Offsets are hexadecimal and were computed from the code.
 * Gaps are unkXX arrays. Pointer types to things outside this range stay void *. */
#ifndef RACE2_H
#define RACE2_H

typedef struct Vec3f {
    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
} Vec3f; /* size 0xC */

/* text writer slot, one per font kind */
typedef struct FontSlot {
    void *writer; /* 0x0 */
    void *resFont; /* 0x4 */
    void *file; /* 0x8 */
    void *buf; /* 0xC */
    u8 ready; /* 0x10 */
    u8 unk11[0x3];
} FontSlot; /* size 0x14 */

typedef struct FontClipRange {
    s32 end; /* 0x0 */
    s32 start; /* 0x4 */
    f32 x; /* 0x8 */
    f32 y; /* 0xC */
    f32 w; /* 0x10 */
    f32 h; /* 0x14 */
} FontClipRange; /* size 0x18 */

/* header of /Card/CardInfo.dat */
typedef struct CardInfoHeader {
    u8 unk0[0x6];
    s16 cardCount; /* 0x6 */
    s16 monsterCount; /* 0x8 */
    s16 magicCount; /* 0xA */
    s16 trapCount; /* 0xC */
    s16 shotCount; /* 0xE */
    s16 deckCount; /* 0x10 */
} CardInfoHeader; /* size 0x12 */

/* text ids are group*1000000 + sub*10000 + id (see CardInfo_GetCardText*) */
typedef struct CardRecord {
    u8 unk0[0x2];
    u16 type; /* 0x2 0 monster, 1 magic, 2 trap */
    s16 subIndex; /* 0x4 index in monster/magic/trap table */
    s16 rarity; /* 0x6 0..3 */
    u32 textId08; /* 0x8 */
    u32 nameTextId; /* 0xC */
    u32 textId10; /* 0x10 */
    u8 unk14[0x4];
    u32 textId18; /* 0x18 */
    u32 textId1C; /* 0x1C */
    u32 textId20; /* 0x20 */
    u32 descriptionTextId; /* 0x24 */
    u8 unk28[0x4];
} CardRecord; /* size 0x2C */

typedef struct ShotRecord {
    u8 unk0[0x4];
    s16 moveType; /* 0x4 0,5 course; 1 thrown; 2 hit then area; 3 box; 4 cone */
    u8 unk6[0x4];
    s16 areaLifetime; /* 0xA */
    s16 areaHitFrame; /* 0xC */
    s16 homingLevel; /* 0xE index in turn rate tables */
    s16 loopSeId; /* 0x10 */
    u8 unk12[0x2];
    f32 homingLookAhead; /* 0x14 0 = no homing */
    u8 unk18[0x4];
    f32 areaSpeed; /* 0x1C copied to Shot.speed */
    f32 coneAngleDeg; /* 0x20 */
    f32 range; /* 0x24 */
    s16 modelIndex[2]; /* 0x28 per phase, -1 none */
    f32 modelScale[2]; /* 0x2C x 0.1 */
    s16 effectIndex[2]; /* 0x34 per phase, -1 none */
    f32 effectScale[2]; /* 0x38 x 0.1 */
    u8 unk40[0x4];
} ShotRecord; /* size 0x44 */

typedef struct PlayerDeck {
    char name[0x40]; /* 0x0 */
    s16 id; /* 0x40 */
    s16 cards[25]; /* 0x42 */
    s16 cardCount; /* 0x74 */
    s16 unk76; /* 0x76 */
    s16 unk78; /* 0x78 -1 */
} PlayerDeck; /* size 0x7A */

/* gCardInfo */
typedef struct CardInfo {
    u8 parsed; /* 0x0 */
    u8 unk1[0x3];
    void *file; /* 0x4 */
    CardInfoHeader *header; /* 0x8 */
    CardRecord *cards; /* 0xC */
    void *monsters; /* 0x10 0x40 each */
    void *magics; /* 0x14 0x20 each */
    void *traps; /* 0x18 0x2C each */
    ShotRecord *shots; /* 0x1C */
    void *decks; /* 0x20 0x4C each */
    PlayerDeck *playerDecks; /* 0x24 21 */
} CardInfo; /* size 0x28 */

/* all animation kinds of one resource */
typedef struct AnmSet {
    void *res; /* 0x0 G3dRes */
    void *anmObj[6]; /* 0x4 chr, clr, shp, texsrt, texpat, vis */
    s32 ownsRes; /* 0x1C */
    s32 maxFrame; /* 0x20 */
    f32 rate; /* 0x24 */
} AnmSet; /* size 0x28 */

/* one animation of one kind */
typedef struct Anm {
    void *res; /* 0x0 G3dRes */
    void *anmObj[5]; /* 0x4 */
    s32 ownsRes; /* 0x18 */
    s32 kind; /* 0x1C 0 chr, 1 clr, 2 texsrt, 3 texpat, 4 vis */
    s32 maxFrame; /* 0x20 */
    f32 rate; /* 0x24 */
} Anm; /* size 0x28 */

typedef struct AnmBlend {
    void *chr; /* 0x0 */
    s32 unk4; /* 0x4 */
    void *texpat; /* 0x8 */
    void *texsrt; /* 0xC */
    void *vis; /* 0x10 */
    u8 unk14[0x4];
    s32 kind; /* 0x18 */
    s32 max; /* 0x1C */
    s32 count; /* 0x20 */
} AnmBlend; /* size 0x24 */

typedef struct RaceCardHud {
    void *file0[6]; /* 0x0 */
    void *file18[3]; /* 0x18 */
    void *file24; /* 0x24 */
    void *file28[3]; /* 0x28 */
    void *file34[3]; /* 0x34 */
    void *file40[3]; /* 0x40 */
    void *file4C[6]; /* 0x4C */
    void *file64[3]; /* 0x64 */
    void *file70; /* 0x70 */
    void *res74; /* 0x74 */
    void *res78; /* 0x78 */
    void *handModel[6]; /* 0x7C */
    void *setModel[3]; /* 0x94 */
    void *noticeModel; /* 0xA0 */
    void *modelA4[3]; /* 0xA4 */
    void *modelB0[3]; /* 0xB0 */
    void *modelBC[3]; /* 0xBC */
    void *modelC8[6]; /* 0xC8 */
    void *modelE0[3]; /* 0xE0 */
    void *handOverlayModel[6]; /* 0xEC */
    void *model104[3]; /* 0x104 */
    void *model110; /* 0x110 */
    void *model114; /* 0x114 */
    Anm *handAnm[6][25]; /* 0x118 */
    Anm *setAnm[3][7]; /* 0x370 */
    Anm *noticeAnm[5]; /* 0x3C4 */
    Anm *anm3D8[3][2]; /* 0x3D8 */
    s32 unk3F0; /* 0x3F0 */
    u8 unk3F4[0x14];
    s32 unk408; /* 0x408 */
    u8 unk40C[0x8];
    s32 unk414; /* 0x414 */
    u8 unk418[0x2C];
    s32 unk444; /* 0x444 */
    u8 unk448[0x14];
    AnmBlend *handBlend[6]; /* 0x45C */
    s32 layoutKind; /* 0x474 0 1P, 1 2P, 2 3-4P */
    s32 visible; /* 0x478 */
    s32 handState[6]; /* 0x47C */
    s32 setState[3]; /* 0x494 */
    s32 noticeState; /* 0x4A0 0 none, 1 in, 2 out */
    s32 handAnmIndex[6]; /* 0x4A4 */
    u8 unk4BC[0x30];
    s32 handTimer[6]; /* 0x4EC */
    s32 handOverlayOn[6]; /* 0x504 */
    s32 unk51C[3]; /* 0x51C */
    Vec3f handPos[6]; /* 0x528 */
    Vec3f handBasePos[6]; /* 0x570 */
    Vec3f setPos[3]; /* 0x5B8 */
    Vec3f noticePos; /* 0x5DC */
    Vec3f scale; /* 0x5E8 */
    Vec3f unk5F4; /* 0x5F4 */
    s32 textState; /* 0x600 */
    s32 textCard; /* 0x604 */
    s32 unk608; /* 0x608 */
    s32 unk60C; /* 0x60C */
    f32 textWait; /* 0x610 */
    f32 unk614; /* 0x614 */
    f32 textScroll; /* 0x618 */
    s32 unk61C; /* 0x61C */
    void *nameText; /* 0x620 */
    void *noticeName; /* 0x624 */
    u8 textBuf[0x200]; /* 0x628 description text built here */
    void *layout828; /* 0x828 */
    void *layout82C; /* 0x82C */
    void *layout830; /* 0x830 */
} RaceCardHud; /* size 0x834 */

typedef struct RaceGaugeHud {
    void *file0[15]; /* 0x0 */
    void *model3C; /* 0x3C */
    void *model40; /* 0x40 */
    void *counterModel[12]; /* 0x44 */
    void *chargeModel; /* 0x74 */
    void *model78; /* 0x78 */
    void *flagLampModel; /* 0x7C */
    void *model80; /* 0x80 */
    void *model84; /* 0x84 */
    Anm *anm88[2]; /* 0x88 */
    Anm *anm90; /* 0x90 */
    Anm *counterAnm[12][2]; /* 0x94 */
    Anm *chargeAnm; /* 0xF4 frame 0..99 */
    Anm *anmF8; /* 0xF8 */
    Anm *flagLampAnm; /* 0xFC */
    Anm *anm100; /* 0x100 */
    Anm *anm104[2]; /* 0x104 */
    s32 layoutKind; /* 0x10C */
    s32 unk110; /* 0x110 */
    s32 state114; /* 0x114 1 visible, 2 hidden */
    s32 state118; /* 0x118 1 visible, 2 hidden */
    s32 counterOn[12]; /* 0x11C */
    s32 unk14C; /* 0x14C */
    s32 flagLampOn; /* 0x150 */
    s32 unk154; /* 0x154 */
    s32 counterCount; /* 0x158 */
    s32 speedLevel; /* 0x15C 0..19 */
    Vec3f pos160; /* 0x160 */
    Vec3f pos16C; /* 0x16C */
    Vec3f counterPos[12]; /* 0x178 */
    Vec3f counterRot[12]; /* 0x208 */
    Vec3f scale; /* 0x298 */
} RaceGaugeHud; /* size 0x2A4 */

typedef struct RaceLifeHud {
    void *file0; /* 0x0 */
    void *file4[4]; /* 0x4 */
    void *res14; /* 0x14 */
    void *res18; /* 0x18 */
    void *baseModel; /* 0x1C */
    void *digitModel[4]; /* 0x20 */
    void *model30; /* 0x30 */
    Anm *anm34[5]; /* 0x34 */
    Anm *digitAnm[4][7]; /* 0x48 */
    Anm *anmB8; /* 0xB8 */
    s32 layoutKind; /* 0xBC */
    s32 visible; /* 0xC0 */
    s32 state; /* 0xC4 0..3 */
    s32 digitState[4]; /* 0xC8 */
    s32 unkD8; /* 0xD8 */
    Vec3f pos; /* 0xDC */
    Vec3f digitPos[4]; /* 0xE8 */
    Vec3f scale; /* 0x118 */
    f32 prevFrame; /* 0x124 */
    s32 targetValue; /* 0x128 */
    s32 startValue; /* 0x12C */
    s32 shownValue; /* 0x130 */
    u8 flag134[4]; /* 0x134 */
} RaceLifeHud; /* size 0x138 */

typedef struct RacerStatusHud {
    void *impl2P; /* 0x0 size 0x1EBC, up to 2 players */
    void *impl4P; /* 0x4 size 0xE4, 3 or more players */
} RacerStatusHud; /* size 0x8 */

typedef struct RaceResultRow {
    u8 used; /* 0x0 */
    s8 anmState; /* 0x1 */
    u8 unk2[0x3];
    u8 unk5; /* 0x5 */
    u8 unk6[0x6];
    f32 time; /* 0xC */
    s32 points; /* 0x10 */
    s32 addPoints; /* 0x14 */
    char timeText[0x20]; /* 0x18 */
    char pointsText[0x20]; /* 0x38 */
    char totalText[0x20]; /* 0x58 */
    void *text; /* 0x78 */
    void *name; /* 0x7C */
} RaceResultRow; /* size 0x80 */

typedef struct RaceResultHud {
    void *unk0[4]; /* 0x0 */
    u8 unk10[0xC];
    void *unk1C; /* 0x1C */
    u8 unk20[0x1C];
    void *unk3C; /* 0x3C */
    u8 unk40[0x1C];
    void *unk5C; /* 0x5C */
    void *titleModel[3]; /* 0x60 */
    void *rowModel[2][8]; /* 0x6C */
    void *modelAC; /* 0xAC */
    void *modelB0; /* 0xB0 */
    void *modelB4; /* 0xB4 */
    void *buttonModel[4]; /* 0xB8 */
    void *rewardModel; /* 0xC8 */
    Anm *anmCC; /* 0xCC */
    Anm *anmD0; /* 0xD0 */
    u8 unkD4[0x14];
    Anm *anmE8; /* 0xE8 */
    u8 unkEC[0x1E0];
    Anm *anm2CC; /* 0x2CC */
    Anm *buttonAnm[4][6]; /* 0x2D0 */
    Anm *anm330; /* 0x330 */
    u8 unk334[0x3C];
    RaceResultRow rows[8]; /* 0x370 */
    s32 state; /* 0x770 0..15 */
    s32 nextState; /* 0x774 */
    s32 menuOpen; /* 0x778 */
    s32 unk77C; /* 0x77C -1 at open */
    s32 mode; /* 0x780 1 GP, 2 no ranking */
    s32 visible; /* 0x784 */
    s32 cursor; /* 0x788 */
    s32 buttonCount; /* 0x78C */
    s32 rowCount; /* 0x790 */
    s32 hasReward; /* 0x794 */
    Vec3f pos798; /* 0x798 */
    Vec3f pos7A4; /* 0x7A4 */
    u8 unk7B0[0x54];
    Vec3f pos804; /* 0x804 */
    Vec3f pos810; /* 0x810 */
    Vec3f pos81C; /* 0x81C */
    u8 unk828[0x24];
    Vec3f scale; /* 0x84C */
    void *text858; /* 0x858 */
    void *text85C; /* 0x85C */
    void *text860; /* 0x860 */
    void *racerNames[8]; /* 0x864 */
    u8 unk884[0x20];
    void *helpText[4]; /* 0x8A4 */
    void *buttonText[4]; /* 0x8B4 */
    void *rewardLabel[10]; /* 0x8C4 */
    void *unitText; /* 0x8EC */
    char rewardText[9][0x10]; /* 0x8F0 */
    void *rowLayout[8]; /* 0x980 */
    void *layout9A0; /* 0x9A0 */
    void *buttonLayout[4]; /* 0x9A4 */
    void *layout9B4; /* 0x9B4 */
} RaceResultHud; /* size 0x9B8 */

typedef struct TitleFiles {
    s32 state; /* 0x0 1 loading, 2 ready */
    void *bgFile; /* 0x4 Menu/titlebg.brres */
    void *posFile; /* 0x8 Menu/titlebg_pos.brres */
    void *iconFile; /* 0xC Menu/titleicon.brres */
} TitleFiles; /* size 0x10 */

typedef struct StrapFiles {
    s32 state; /* 0x0 1 loading, 2 ready */
    void *file[2]; /* 0x4 */
} StrapFiles; /* size 0xC */

typedef struct SaveSlot {
    s16 id; /* 0x0 */
    u8 used; /* 0x2 */
    u8 unk3[0x1];
    char name[0x20]; /* 0x4 */
    char bikeName[0x20]; /* 0x24 */
    s32 character; /* 0x44 */
    s16 unk48; /* 0x48 */
    u8 unk4A[0x2];
    u32 ownedBikes; /* 0x4C */
    s16 unk50; /* 0x50 */
    s16 parts[5]; /* 0x52 */
    s16 partSets[0x50]; /* 0x5C */
    s16 bikeParam[5]; /* 0xFC */
    u8 unk106[0x12E];
    s32 unk234; /* 0x234 */
    u8 unk238[0x12C];
    s16 deck[0x1D]; /* 0x364 */
    u8 unk39E[0x2];
    s32 unk3A0; /* 0x3A0 */
    s16 helmet; /* 0x3A4 */
    s16 suit; /* 0x3A6 */
    u8 unk3A8[0x4C4];
    s32 checksum; /* 0x86C sum over the 0x868 profile bytes from +4 */
    u8 unk870; /* 0x870 */
    u8 unk871[0x3];
    u32 playTime; /* 0x874 seconds, cap 0x36EE7F */
    s32 dp; /* 0x878 */
    s32 unk87C; /* 0x87C */
    u32 progressFlags; /* 0x880 */
    u32 cardFlags[8]; /* 0x884 */
    u8 unk8A4[0x6C];
    s16 volume[3]; /* 0x910 0..10 */
    u8 option916; /* 0x916 */
    u8 option917; /* 0x917 */
    s16 grandPrixProgress[4]; /* 0x918 */
    s16 grandPrixPoints[4][8]; /* 0x920 */
    s16 unk960; /* 0x960 */
    u8 unk962[0x26];
    s16 storyProgress; /* 0x988 */
    s16 unk98A; /* 0x98A */
    s16 unk98C[10]; /* 0x98C cleared together by InitSlot */
    s16 unk9A0; /* 0x9A0 */
    s16 unk9A2; /* 0x9A2 */
    u8 unk9A4[0x4];
    u32 saveTimeHi; /* 0x9A8 */
    u32 saveTimeLo; /* 0x9AC */
    u8 unk9B0[0x50];
} SaveSlot; /* size 0xA00 */

/* gGameData */
typedef struct GameData {
    SaveSlot slots[5]; /* 0x0 */
    SaveSlot *activeSlot; /* 0x3200 */
    s32 mode; /* 0x3204 0 story, 1 GP, 2 versus, 3 tutorial, 4 time attack? */
    s32 unk3208; /* 0x3208 */
    s32 lapCount; /* 0x320C */
    s32 racerCount; /* 0x3210 */
    s32 playerCount; /* 0x3214 */
    s16 racerChar[8]; /* 0x3218 */
    s16 racerBike[8]; /* 0x3228 */
    s16 racerHelmet[8]; /* 0x3238 */
    s16 racerSuit[8]; /* 0x3248 */
    s16 racerDeck[8][0x1D]; /* 0x3258 */
    s16 racerBikeParam[8][5]; /* 0x3428 speed, accel, handling, LP bonus, slots */
    s32 startRank[8]; /* 0x3478 */
    s16 unk3498[8]; /* 0x3498 */
    s16 course; /* 0x34A8 */
    u8 unk34AA[0x2];
    s32 bgm; /* 0x34AC */
    s32 gameMode; /* 0x34B0 */
    s32 raceIndex; /* 0x34B4 */
    s32 playerPad[8]; /* 0x34B8 */
    void *racerName[8]; /* 0x34D8 */
    void *bikeName[8]; /* 0x34F8 */
    s32 resultRank[8]; /* 0x3518 */
    s32 grandPrix; /* 0x3538 */
    s32 unk353C; /* 0x353C */
    s32 menuCursor[4]; /* 0x3540 */
    s32 unk3550; /* 0x3550 */
    s32 unlockCount; /* 0x3554 */
    s32 unlockList[0x1F]; /* 0x3558 */
    u8 profile[4][0x86C]; /* 0x35D4 */
    u8 profileValid[4]; /* 0x5784 */
    PlayerDeck playerDeck[4]; /* 0x5788 */
    s32 unk5970[4]; /* 0x5970 */
    u8 remoteProfile[4][0x86C]; /* 0x5980 */
    void *unk7B30; /* 0x7B30 object passed to 80106DD8/80106DE4 while menu data loads */
    u8 flag7B34[4]; /* 0x7B34 */
    s32 mainPad; /* 0x7B38 */
    u8 unk7B3C[0x4];
    u32 clockHi; /* 0x7B40 */
    u32 clockLo; /* 0x7B44 */
    u8 textBuf[0x200]; /* 0x7B48 */
    void *unk7D48; /* 0x7D48 */
    u8 unk7D4C; /* 0x7D4C */
    u8 unk7D4D[0x3];
} GameData; /* size 0x7D50 */

/* common part of CRaceCameraBehind and CRaceCameraRound; true size not known */
typedef struct RaceCamera {
    void **vtable; /* 0x0 */
    u8 unk4[0x4];
    void *target; /* 0x8 racer */
    Vec3f pos; /* 0xC */
    Vec3f lookAt; /* 0x18 */
    u8 unk24[0x24];
    f32 mtx[3][4]; /* 0x48 */
    f32 param78; /* 0x78 behind: height; round: distance */
    f32 param7C; /* 0x7C */
    f32 param80; /* 0x80 */
    f32 param84; /* 0x84 */
    Vec3f dir; /* 0x88 */
    Vec3f up; /* 0x94 */
} RaceCamera; /* size 0xA0 */

/* /Card/EffectList.dat */
typedef struct EffectList {
    void *file; /* 0x0 */
    void *data; /* 0x4 count A at +6, count B at +8 */
    void *effectRecords; /* 0x8 0x90 each: s16 id, name +2, path +10 */
    void *modelRecords; /* 0xC 0x90 each: path +10 */
    void *recordsC; /* 0x10 0x4C each */
} EffectList; /* size 0x14 */

/* /Card/MonsterInfo.dat */
typedef struct MonsterInfo {
    void *file; /* 0x0 */
    void *data; /* 0x4 count at +6 */
    void *actionRecords; /* 0x8 0x114 each */
    void *racerEffectRecords; /* 0xC 0x104 each */
} MonsterInfo; /* size 0x10 */

typedef struct MonsterActionRecord {
    u8 unk0[0x4];
    s16 lastFrame; /* 0x4 */
    s16 hitFrame[10]; /* 0x6 */
    s16 cancelFrame; /* 0x1A */
    u8 unk1C[0xEC];
    s16 fadeInStart; /* 0x108 -1 none */
    s16 fadeInFrames; /* 0x10A */
    s16 fadeOutStart; /* 0x10C -1 none */
    s16 fadeOutFrames; /* 0x10E */
    u32 flags; /* 0x110 */
} MonsterActionRecord; /* size 0x114 */

typedef struct MonsterAction {
    void *files; /* 0x0 RaceFiles */
    MonsterActionRecord *record; /* 0x4 */
    void *effect[2]; /* 0x8 */
    void *model; /* 0x10 */
    AnmSet *anmSet; /* 0x14 */
    f32 mtx[3][4]; /* 0x18 */
    s32 frame; /* 0x48 */
    Vec3f unk4C; /* 0x4C */
    f32 unk58; /* 0x58 */
    u8 unk5C[2]; /* 0x5C */
    u8 unk5E[0x2];
    s32 seHandle[6]; /* 0x60 */
} MonsterAction; /* size 0x78 */

/* 50 in the race object at +0x44 */
typedef struct Shot {
    void *buf; /* 0x0 */
    void *res; /* 0x4 G3dRes */
    void *model; /* 0x8 */
    AnmSet *anmSet; /* 0xC */
    void *effect; /* 0x10 */
    ShotRecord *record; /* 0x14 */
    Vec3f pos; /* 0x18 */
    Vec3f vel; /* 0x24 */
    f32 mtx[3][4]; /* 0x30 position only */
    f32 drawMtx[3][4]; /* 0x60 position and yaw */
    Vec3f modelScale; /* 0x90 */
    Vec3f effectScale; /* 0x9C */
    f32 effectScaleBase; /* 0xA8 */
    s32 lifetime; /* 0xAC */
    u8 followsCourse; /* 0xB0 */
    s8 courseDir; /* 0xB1 1 forward, 0 backward */
    u8 unkB2[0x2];
    s32 pathIndex; /* 0xB4 */
    f32 pathT; /* 0xB8 */
    f32 pathDist; /* 0xBC */
    f32 pathLength; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 turnWait; /* 0xC8 */
    f32 boxHalf[3]; /* 0xCC */
    Vec3f up; /* 0xD8 */
    f32 speed; /* 0xE4 radius in the box test */
    f32 dt; /* 0xE8 1/60 */
    f32 yaw; /* 0xEC */
    s32 phase; /* 0xF0 0 flying, 1 area */
    s32 phaseFrame; /* 0xF4 */
    f32 groundHeight; /* 0xF8 added to the ground hit height */
    void *owner; /* 0xFC racer */
    void *files; /* 0x100 RaceFiles */
    void *course; /* 0x104 collision */
    void *race; /* 0x108 */
    void *target; /* 0x10C racer */
    u32 state; /* 0x110 1 free, 2 active, 10 pierces, 100 loop SE, 10000 drawable */
    s16 damage[4]; /* 0x114 */
    u32 damageFlags; /* 0x11C */
    u8 unk120[0x2];
    s16 unk122; /* 0x122 */
    s16 hitCount; /* 0x124 */
    s16 hitRacer[8]; /* 0x126 */
    u8 unk136[0x2];
    s32 seHandle; /* 0x138 */
    u8 canHitOwner; /* 0x13C */
    u8 unk13D[0x3];
} Shot; /* size 0x140 */

/* used on all three levels */
typedef struct TextGroup {
    s32 id; /* 0x0 */
    s32 count; /* 0x4 */
    void *children; /* 0x8 */
} TextGroup; /* size 0xC */

/* gTextData */
typedef struct TextData {
    void *file; /* 0x0 */
    void *data; /* 0x4 count +10, TextGroup* +14 */
    u8 parsed; /* 0x8 */
    u8 unk9[0x3];
    TextGroup *unkC; /* 0xC */
    void *unk10; /* 0x10 */
    TextGroup *groups; /* 0x14 */
} TextData; /* size 0x18 */

/* gMenuData */
typedef struct MenuData {
    s32 state; /* 0x0 0 none, 1 request, 2 loading, 3 ready */
    void *file[2]; /* 0x4 */
    void *frame; /* 0xC 0xD0 object made by fn_800AB6A0 */
    u8 flag10; /* 0x10 */
    u8 unk11[0x3];
    s32 bgmHandle; /* 0x14 */
    u8 bgmKind; /* 0x18 0 SE id 5, 1 SE id 6 */
    u8 unk19[0x3];
} MenuData; /* size 0x1C */

/* used by bike and racer */
typedef struct RacerEffect {
    void *files; /* 0x0 RaceFiles */
    void *record; /* 0x4 */
    void *effect[2]; /* 0x8 */
    void *model; /* 0x10 */
    s32 frame; /* 0x14 */
    u8 unk18[0x10];
    u8 effectOn[2]; /* 0x28 */
    u8 playSe; /* 0x2A */
    u8 unk2B[0x1];
    s32 seHandle; /* 0x2C */
} RacerEffect; /* size 0x30 */

typedef struct CScriptBg {
    void **vtable; /* 0x0 */
    void *res; /* 0x4 */
    void *model; /* 0x8 */
    Vec3f pos; /* 0xC */
    u8 moveState; /* 0x18 */
    u8 unk19[0x1];
    u8 visible; /* 0x1A */
    u8 hasAnm; /* 0x1B */
    u8 useVisAnm; /* 0x1C */
    u8 unk1D[0x3];
    Anm *anm; /* 0x20 */
} CScriptBg; /* size 0x24 */

typedef struct CScriptBgSolid {
    void **vtable; /* 0x0 */
    void *res; /* 0x4 */
    void *model; /* 0x8 */
    Vec3f pos; /* 0xC */
    u8 moveState; /* 0x18 */
    u8 unk19[0x1];
    u8 visible; /* 0x1A */
    u8 hasAnm; /* 0x1B */
    u8 useVisAnm; /* 0x1C */
    u8 unk1D[0x3];
    Anm *anm; /* 0x20 */
    Anm *anmV[2]; /* 0x24 */
} CScriptBgSolid; /* size 0x2C */

/* per-character table entry, true size not known */
typedef struct ScriptChrData {
    u8 unk0[0x8];
    void *faceAnmName; /* 0x8 */
    u8 faceFrame[18]; /* 0xC FF = no such face */
    u8 unk1E[0x2];
    void *visAnmName[18]; /* 0x20 */
    u8 hasSpecialAnm; /* 0x68 */
} ScriptChrData; /* size 0x69 */

typedef struct CScriptChr {
    void **vtable; /* 0x0 */
    void *res; /* 0x4 */
    void *model; /* 0x8 */
    Vec3f pos; /* 0xC */
    u8 moving; /* 0x18 */
    u8 unk19[0x1];
    u8 visible; /* 0x1A */
    u8 unk1B[0x1];
    Vec3f moveFrom; /* 0x1C */
    Vec3f moveTo; /* 0x28 */
    u8 moveFrames; /* 0x34 */
    u8 moveCount; /* 0x35 */
    u8 unk36[0x2];
    f32 moveRatio; /* 0x38 */
    u8 place; /* 0x3C */
    u8 face; /* 0x3D */
    u8 highlight; /* 0x3E 0 face, 1 off, 2 on */
    u8 unk3F[0x1];
    ScriptChrData *chrData; /* 0x40 */
    Anm *anm[3]; /* 0x44 face, evc_on, evc_off */
    Anm *faceVisAnm[18]; /* 0x50 */
    Anm *indinAnm[2]; /* 0x98 */
    Anm *indwaitAnm; /* 0xA0 */
    u8 specialPlaying; /* 0xA4 */
    u8 unkA5[0x3];
} CScriptChr; /* size 0xA8 */

typedef struct ScriptReader {
    void *file; /* 0x0 */
    u8 *next; /* 0x4 */
    u8 *current; /* 0x8 */
    void *data; /* 0xC */
    u32 offset; /* 0x10 */
    void *header; /* 0x14 size at +8, ops start at +C */
} ScriptReader; /* size 0x18 */

/* true size at least 0x194 */
typedef struct StoryScript {
    u8 op; /* 0x0 */
    u8 step; /* 0x1 */
    u8 unk2[0x1F];
    u8 unk21; /* 0x21 */
    u8 unk22[0xA];
    void *chr; /* 0x2C CScriptChr *[22] */
    void *bg; /* 0x30 CScriptBg *[14] */
    void *curBg; /* 0x34 */
    void *nextBg; /* 0x38 */
    void *table3C; /* 0x3C 14 pointers */
    void *unk40; /* 0x40 */
    ScriptReader *reader; /* 0x44 */
    void *files; /* 0x48 */
    Vec3f basePos[5]; /* 0x4C nodes Model0, 3, 1, 2, 4 */
    void *unk88; /* 0x88 2 x 0x24 */
    void *layout; /* 0x8C */
    void *unk90; /* 0x90 */
    u8 textBuf[0x100]; /* 0x94 */
} StoryScript; /* size 0x194 */

#endif
