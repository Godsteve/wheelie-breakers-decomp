/* game/menu/race_race_ai_data.c  0x80124134-0x80124270. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void AICardData_Load(void *arg0, s32 arg1);
s32 AICardData_ctor(void *arg0);
void *AICardData_dtor(void *arg0, s32 arg1);
void AIDifficulty_Load(AIDifficulty *self, s32 arg1, s32 arg2);
AIDifficulty *AIDifficulty_ctor(AIDifficulty *self);
s32 AIDifficulty_dtor(AIDifficulty *self, s32 arg1);
void RaceAIData_ClearFlag8_A(RaceAIData *self);
void RaceAIData_ClearFlag8_B(RaceAIData *self);
void RaceAIData_Load(RaceAIData *self, s32 arg1, s32 arg2);
RaceAIData *RaceAIData_ctor(RaceAIData *self);
void *RaceAIData_dtor(RaceAIData *self, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 80124134 size 0x10 proven: two pointers */
RaceAIData *RaceAIData_ctor(RaceAIData *self) {
    self->cardData = NULL;
    self->difficulty = NULL;
    return self;
}

/* 80124144 size 0x88 proven: frees AICardData and AIDifficulty */
void *RaceAIData_dtor(RaceAIData *self, s32 arg1) {
    AIDifficulty *temp_r3_2;
    void *temp_r3;

    if (self != NULL) {
        temp_r3 = self->cardData;
        if (temp_r3 != NULL) {
            AICardData_dtor(temp_r3, 1);
            self->cardData = NULL;
        }
        temp_r3_2 = self->difficulty;
        if (temp_r3_2 != NULL) {
            AIDifficulty_dtor(temp_r3_2, 1);
            self->difficulty = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 801241CC size 0x8C proven: creates both */
void RaceAIData_Load(RaceAIData *self, s32 arg1, s32 arg2) {
    s32 var_r3;
    s32 var_r3_2;

    var_r3 = operator_new(0x11C, 1);
    if (var_r3 != 0) {
        var_r3 = AICardData_ctor((void *) var_r3);
    }
    self->cardData = (void *) var_r3;
    AICardData_Load((void *) var_r3, arg1);
    var_r3_2 = operator_new(0x520, 1);
    if (var_r3_2 != 0) {
        var_r3_2 = AIDifficulty_ctor((AIDifficulty *) var_r3_2);
    }
    self->difficulty = (AIDifficulty *) var_r3_2;
    AIDifficulty_Load((AIDifficulty *) var_r3_2, arg1, arg2);
}

/* 80124258 size 0xC guess: stores 0 to byte +8, called at 8004414C | live: ran only where expected */
void RaceAIData_ClearFlag8_A(RaceAIData *self) {
    self->unk8 = 0;
}

/* 80124264 size 0xC guess: stores 0 to byte +8, identical body, called at 800417EC | live: ran only where expected */
void RaceAIData_ClearFlag8_B(RaceAIData *self) {
    self->unk8 = 0;
}
