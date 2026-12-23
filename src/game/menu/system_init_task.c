/* game/menu/system_init_task.c  0x800EADE0-0x800EAED4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CInitTask_Init(void);
s32 CInitTask_dtor(s32 arg0, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
M2C_UNK CardInfo_Create(s32);
M2C_UNK CardInfo_LoadDefault(s32);
M2C_UNK LayoutText_CreateInstance();
M2C_UNK LayoutText_Empty(s32);
M2C_UNK Random_Seed(M2C_UNK);
M2C_UNK SaveDataManager_Create(s32);
M2C_UNK SaveDataManager_Init(s32);
M2C_UNK TextData_Create();
M2C_UNK TextData_Load(s32);
void __dl__FPv(s32 arg0);
extern s32 gCardInfo;
extern s32 gLayoutText;
extern s32 gSaveDataManager;
extern s32 gTextData;

/* 800EADE0 size 0x3C proven: writes RTTI vtable lbl_8026FC38 */
void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CInitTask[];

typedef struct CInitTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
} CInitTask;

/* Constructor of the start-up task, which creates the tasks that stay alive for the whole game. */
void *CInitTask_ctor(CInitTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = __vt__CInitTask;
    return self;
}

/* 800EAE1C size 0x58 proven: vtable slot +08 of RTTI class CInitTask */
s32 CInitTask_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CLwTask_dtor((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 800EAE74 size 0x60 proven: vtable slot +30 of RTTI class CInitTask */
s32 CInitTask_Init(void) {
    TextData_Create();
    TextData_Load(gTextData);
    CardInfo_Create(gCardInfo);
    CardInfo_LoadDefault(gCardInfo);
    LayoutText_CreateInstance();
    LayoutText_Empty(gLayoutText);
    SaveDataManager_Create(gSaveDataManager);
    SaveDataManager_Init(gSaveDataManager);
    Random_Seed(0);
    return 0;
}
