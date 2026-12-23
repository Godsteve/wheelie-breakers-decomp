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
