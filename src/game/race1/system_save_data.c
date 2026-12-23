/* game/race1/system_save_data.c  0x800720BC-0x80072168. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void SaveDataManager_Create(void);
void SaveDataManager_Init(SaveDataManager *self);
void SaveDataManager_NandCallback(SaveDataManager *self, void **arg1);
extern s32 gSaveDataManager;
s32 operator_new(s32 arg0, s32 arg1);
s32 operator_new_array(s32 arg0, s32 arg1);

/* 800720BC size 0xC proven: stores the NAND result in +0x234 of the object in the user data */
void SaveDataManager_NandCallback(SaveDataManager *self, void **arg1) {
    M2C_FIELD(*arg1, SaveDataManager **, 0x234) = self;
}

/* 800720C8 size 0x48 proven: allocates 0x254 bytes and stores gSaveDataManager */
void SaveDataManager_Create(void) {
    s32 temp_r3;

    if ((s32) gSaveDataManager == 0) {
        temp_r3 = operator_new(0x254, 0);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s32 *, 0x24C) = 0;
        }
        gSaveDataManager = temp_r3;
    }
}

/* 80072110 size 0x58 proven: state 0, 0x4000 byte copy buffer */
void SaveDataManager_Init(SaveDataManager *self) {
    self->job = 0;
    self->status = 0;
    if ((void *) self->copyBuffer == NULL) {
        self->copyBuffer = operator_new_array(0x4000, 1);
        self->copyBufferSize = 0x4000;
    }
}
