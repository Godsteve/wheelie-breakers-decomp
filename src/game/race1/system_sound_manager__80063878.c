/* game/race1/system_sound_manager__80063878.c: SoundManager_FindSoundArea. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80063878 size 0x1B0 likely: tests a point against the areas | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
/* box in which a sound can be heard */
typedef struct SoundAreaDef {
    u8 unk0[0x10];
    RaceVec3 pos; /* 0x10 */
    RaceVec3 rot; /* 0x1C */
    RaceVec3 scale; /* 0x28 */
    RaceVec3 min; /* 0x34 */
    RaceVec3 max; /* 0x40 */
} SoundAreaDef; /* size not known, at least 0x4C */
typedef struct SoundAreaSet {
    s32 unk0; /* 0x0 */
    u8 active; /* 0x4 */
    f32 volume; /* 0x8 */
    s32 areaCount; /* 0xC */
    SoundAreaDef *areas[32]; /* 0x10 */
} SoundAreaSet; /* size 0x90 */
typedef struct SoundAreaListener {
    u8 used; /* 0x0 */
    RaceVec3 pos; /* 0x4 */
} SoundAreaListener; /* size 0x10 */
typedef struct SoundManagerAreas {
    u8 unk0[0xB1C];
    SoundAreaSet sets[2]; /* 0xB1C */
    s32 listenerCount; /* 0xC3C */
    SoundAreaListener listeners[4]; /* 0xC40 */
} SoundManagerAreas;

void *Mtx34_ctor(Mtx34f *self);
void Mtx34_dtor(Mtx34f *self, s32 mode);
void Mtx34_SetTrans(Mtx34f *self, RaceVec3 *trans);
void Mtx34_RotateXYZ(Mtx34f *self, RaceVec3 *rot);
void Mtx34_Scale(Mtx34f *self, RaceVec3 *scale);
void Mtx34_Inverse(Mtx34f *self);
void Mtx34_MultVec(RaceVec3 *out, Mtx34f *self, RaceVec3 *vec);

/* number of the area that holds one of the listeners, -1 for none */
s32 SoundManager_FindSoundArea(SoundManagerAreas *self, s32 setNo) {
    Mtx34f mtx;
    RaceVec3 local;
    RaceVec3 min;
    RaceVec3 max;
    RaceVec3 result;
    SoundAreaSet *set;
    s32 listenerCount;
    s32 areaCount;
    s32 i;
    s32 j;

    Mtx34_ctor(&mtx);
    set = &self->sets[setNo];
    areaCount = set->areaCount;
    listenerCount = self->listenerCount;
    for (i = 0; i < areaCount; i++) {
        Mtx34_SetTrans(&mtx, &set->areas[i]->pos);
        Mtx34_RotateXYZ(&mtx, &set->areas[i]->rot);
        Mtx34_Scale(&mtx, &set->areas[i]->scale);
        Mtx34_Inverse(&mtx);
        min.x = set->areas[i]->min.x;
        min.y = set->areas[i]->min.y;
        min.z = set->areas[i]->min.z;
        max.x = set->areas[i]->max.x;
        max.y = set->areas[i]->max.y;
        max.z = set->areas[i]->max.z;
        for (j = 0; j < listenerCount; j++) {
            if (self->listeners[j].used) {
                Mtx34_MultVec(&result, &mtx, &self->listeners[j].pos);
                local.x = result.x;
                local.y = result.y;
                local.z = result.z;
                if (max.x >= local.x && local.x >= min.x && max.y >= local.y && local.y >= min.y && max.z >= local.z && local.z >= min.z) {
                    Mtx34_dtor(&mtx, -1);
                    return i;
                }
            }
        }
    }
    Mtx34_dtor(&mtx, -1);
    return -1;
}
