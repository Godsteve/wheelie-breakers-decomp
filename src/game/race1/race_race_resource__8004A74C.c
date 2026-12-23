/* game/race1/race_race_resource__8004A74C.c: RaceResource_GetBikeParam. Belongs to game/race1/race_race_resource.c, kept apart because its declarations differ from its neighbours'. */
/* 8004A74C size 0x90 proven: creates and parses BikeParam%02d.txt on demand into gBikeParams */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
extern BikeParam *gBikeParams[8];
void *operator_new(u32 size, s32 heap);
BikeParam *BikeParam_ctor(BikeParam *self);
void BikeParam_Parse(BikeParam *self, const u8 *text, s32 size);
void *File_GetData(void *file);
s32 File_GetSize(void *file);

static inline u8 *GetBikeParamText(RaceResource *self, s32 racerNo) {
    return (u8 *)File_GetData(self->bikeParamText[racerNo]);
}

static inline s32 GetBikeParamTextSize(RaceResource *self, s32 racerNo) {
    return File_GetSize(self->bikeParamText[racerNo]);
}

static inline BikeParam *BikeParam_new(void) {
    BikeParam *param = (BikeParam *)operator_new(sizeof(BikeParam), 1);

    if (param != NULL) {
        param = BikeParam_ctor(param);
    }
    return param;
}

/* Parsed handling values of one racer's bike, read on first use. */
BikeParam *RaceResource_GetBikeParam(RaceResource *self, s32 racerNo) {
    if (gBikeParams[racerNo] == NULL) {
        gBikeParams[racerNo] = BikeParam_new();
        u8 *text = GetBikeParamText(self, racerNo);
        BikeParam_Parse(gBikeParams[racerNo], text, GetBikeParamTextSize(self, racerNo));
    }
    return gBikeParams[racerNo];
}
}
#pragma cplusplus reset
