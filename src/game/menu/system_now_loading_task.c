/* game/menu/system_now_loading_task.c  0x80106A5C-0x80106DF0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
s32 CNowLoadingTask_Draw(CNowLoadingTask *self);
s32 CNowLoadingTask_Exec(void);
s32 CNowLoadingTask_ExecChild(void);
s32 CNowLoadingTask_ExecPause(void);
void CNowLoadingTask_Hide(CNowLoadingTask *self);
s32 CNowLoadingTask_Init(CNowLoadingTask *self);
void CNowLoadingTask_Show(CNowLoadingTask *self);
CNowLoadingTask *CNowLoadingTask_ctor(CNowLoadingTask *self, s32 priority);
s32 CNowLoadingTask_dtor(CNowLoadingTask *self, s32 arg1);
void *File_ctorPriority(void *self, const char *path, u8 type, s8 priority);
void Model_DrawMtx(void *arg0, s32 arg1, s32 arg2, void *arg3);
void Mtx34_ctor(f32 *mtx);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *__vt__CNowLoadingTask[];
extern s32 *g_sceneManager;
extern char lbl_8025B390[];
void *operator_new(u32 size, s32 heap);

/* 80106A5C size 0x44 proven: writes RTTI vtable of CNowLoadingTask */
/* Constructor of the task that shows the "Now Loading" picture. priority is passed on to CLwTask. */
CNowLoadingTask *CNowLoadingTask_ctor(CNowLoadingTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CNowLoadingTask;
    Mtx34_ctor(self->mtx);
    return self;
}

/* 80106AA0 size 0x68 proven: vtable slot +08 of RTTI class CNowLoadingTask */
s32 CNowLoadingTask_dtor(CNowLoadingTask *self, s32 arg1) {
    if (self != NULL) {
        Mtx34_dtor((s32) self->mtx, -1);
        CLwTask_dtor(self, 0);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 80106B08 size 0x60 proven: vtable slot +30 of RTTI class CNowLoadingTask */
/* Starts loading the file with the "Now Loading" picture. The picture stays hidden for now. Always returns 0. */
s32 CNowLoadingTask_Init(CNowLoadingTask *self) {
    void *file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorPriority(file, lbl_8025B390, 1, 1);
    }
    self->file = file;
    self->visible = 0;
    return 0;
}

/* 80106B68 size 0x1F4 proven: vtable slot +34 of RTTI class CNowLoadingTask */
#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ Vec3f scale;
    /* 0x2C */ Vec3f rotate;
    /* 0x38 */ Vec3f translate;
    /* 0x44 */ u8 unk44[0x1C];
    /* 0x60 */ s32 toChild;
} ResNodeData;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1718[4]; /* "ptr" */

typedef ResNodeData *ResNode;

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1718);
    }
    return *self;
}

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

class NowLoadingTask {
public:
    void *next;
    void *prev;
    s32 unk8;
    s32 unkC;
    /* the virtual table is at 0x10 */
    virtual void Init();
    virtual void WaitLoad();
    virtual void Main();
    virtual void Exit();
    virtual void Dispose();
    virtual void OnLoaded();

    u8 unk14[4];
    void *file;             /* 0x18 */
    void *modelNL;          /* 0x1C the turning letters */
    void *modelText;        /* 0x20 the text beside them */
    void *anim;             /* 0x24 */
    Mtx34 mtx;              /* 0x28 */
    u8 visible;             /* 0x58 */
};

typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;
} Graphics;

typedef struct GameDataTasks {
    u8 unk0[0x7B30];
    NowLoadingTask *nowLoading; /* 0x7B30 */
} GameDataTasks;

extern char lbl_8025B390[]; /* file name, then "H_NL" at 0x1D, "H6000" at 0x22, "Model0" at 0x28 */
extern Graphics *g_graphics;
extern GameDataTasks *gGameData;
s32 File_IsLoaded(void *self);
void *File_GetData(void *self);
void *operator_new(u32 size, s32 heap);
void *Model_ctorFileByName(void *self, void *file, const char *name);
void *AnmSet_ctorIndex(void *self, void *file, void *model, s32 index, s32 loop);
s32 Model_IsValid(void *self);
s32 Model_FindNode(void *self, const char *name, ResNode *out);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34 *self, const Vec3f *scale);

/* Waits for the "Now Loading" file. When it is there, makes both models and their animation, places the text,
 * and stores this task in the game data so that others can show the picture. Always returns 0. */
s32 CNowLoadingTask_WaitLoad(NowLoadingTask *self) {
    if (File_IsLoaded(self->file)) {
        void *data = File_GetData(self->file);
        /* first model with its animation */
        void *model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFileByName(model, data, lbl_8025B390 + 0x1D);
        }
        self->modelNL = model;
        void *anim = operator_new(0x28, 1);
        if (anim != NULL) {
            anim = AnmSet_ctorIndex(anim, data, self->modelNL, 0, 1);
        }
        self->anim = anim;

        /* second model, probably the text */
        s32 isWide = 0;
        if (g_graphics->isWide) {
            isWide = 1;
        }
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFileByName(model, data, lbl_8025B390 + 0x22);
        }
        self->modelText = model;
        if (Model_IsValid(model)) {
            ResNode node = NULL;

            if (Model_FindNode(self->modelText, lbl_8025B390 + 0x28, &node)) {
                /* place it by one of its nodes, always at height 7 */
                Vec3f pos = ResNode_ref(&node)->translate;

                pos.y = 7.0f;
                if (isWide) {
                    Vec3f scale;

                    /* wide screen: narrower, around the middle of the screen (x = 320) */
                    pos.x = 0.75f * (pos.x - 320.0f) + 320.0f;
                    Mtx34_SetTrans(&self->mtx, &pos);
                    scale.x = 0.75f;
                    scale.y = 1.0f;
                    scale.z = 1.0f;
                    Mtx34_Scale(&self->mtx, &scale);
                } else {
                    Mtx34_SetTrans(&self->mtx, &pos);
                }
            }
        }
        /* loading is finished: the task may run */
        gGameData->nowLoading = self;
        self->OnLoaded();
    }
    return 0;
}
}
#pragma cplusplus reset
#pragma pop

/* 80106D5C size 0x8 proven: vtable slot +44 of RTTI class CNowLoadingTask */
s32 CNowLoadingTask_Exec(void) {
    return 0;
}

/* 80106D64 size 0x8 proven: vtable slot +48 of RTTI class CNowLoadingTask */
s32 CNowLoadingTask_ExecPause(void) {
    return 0;
}

/* 80106D6C size 0x64 proven: vtable slot +68 of RTTI class CNowLoadingTask */
s32 CNowLoadingTask_Draw(CNowLoadingTask *self) {
    if (((void *) self->modelNL != NULL) && ((s32) self->visible != 0)) {
        Model_DrawMtx(self->modelNL, SceneManager_GetLayer(g_sceneManager, 0x12), (s32) self->mtx, NULL);
    }
    return 0;
}

/* 80106DD0 size 0x8 proven: vtable slot +70 of RTTI class CNowLoadingTask */
s32 CNowLoadingTask_ExecChild(void) {
    return 0;
}

/* 80106DD8 size 0xC proven: flag +58 = 1 */
void CNowLoadingTask_Show(CNowLoadingTask *self) {
    self->visible = 1;
}

/* 80106DE4 size 0xC proven: flag +58 = 0 */
void CNowLoadingTask_Hide(CNowLoadingTask *self) {
    self->visible = 0;
}
