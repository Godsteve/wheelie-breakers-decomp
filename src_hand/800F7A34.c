#pragma cplusplus on
class TaskBase {
public:
    s32 state_;           /* 0x0 */
    s32 priority;         /* 0x4 */
    TaskBase *next;       /* 0x8 */
    TaskBase *prev;       /* 0xC */
    virtual ~TaskBase();  /* vtable at 0x10 */
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual s32 f2C();  /* true when the task is finished */
};

class ScreenTask : public TaskBase {
public:
    typedef s32 (ScreenTask::*Func)();

    void *raceSettings; /* 0x14 */
    void *entry;        /* 0x18 */
    void *opponentSelect; /* 0x1C */
    void *mainCpuSelect;  /* 0x20 */
    void *recipeSelect2P; /* 0x24 */
    void *recipeSelect; /* 0x28 */
    u8 unk2C_[8];
    void *runnerSelect; /* 0x34 */
    void *child;          /* 0x38 */
    u8 isRunning;         /* 0x3C */
    s32 entryStep;        /* 0x40 */
    s32 playerCount;      /* 0x44 */
    s32 isLoading;        /* 0x48 */
    Func initFunc;        /* 0x4C */
    Func execFunc;        /* 0x58 */
    Func drawFunc;        /* 0x64 */
    s32 InitEntry();
    s32 DrawEntry();
    s32 ExecEntry();
};


extern "C" {
void MatchUpEntry_ClearSelection(void);
}

/* Starts the match-up menus: clears the choices of all players and makes the entry screen (players join) the
 * current screen. Always returns 0. */
extern "C" s32 CMatchUpTask_Init(ScreenTask *self) {
    MatchUpEntry_ClearSelection();
    /* a screen is a set of three functions: init (load), exec (every frame) and draw */
    self->initFunc = &ScreenTask::InitEntry;
    {
        ScreenTask::Func exec;
        ScreenTask::Func draw;

        draw = &ScreenTask::DrawEntry;
        exec = &ScreenTask::ExecEntry;
        self->isRunning = 1;
        self->execFunc = exec;
        self->drawFunc = draw;
    }
    self->isLoading = 0;
    return 0;
}
#pragma cplusplus reset
