/* game/race1/race_bike_param.c  0x80070180-0x80070408. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void BikeParam_SplitLine(const char *line, char *key, char *value);
BikeParam *BikeParam_ctor(BikeParam *self);
s32 BikeParam_dtor(BikeParam *self, s32 arg1);
void __dl__FPv(s32 arg0);
void *memset(void *dst, s32 value, u32 size);
u32 strlen(const char *str);

/* 80070180 size 0x11C proven: splits "key: value", skips spaces */
/* splits "key:value"; spaces are dropped from the key and from the start of the value */
void BikeParam_SplitLine(const char *line, char *key, char *value) {
    s32 length = strlen(line);
    s32 n = 0;
    s32 part = 0;
    s32 i;

    for (i = 0; i < length; i++, line++) {
        if (part == 0) {
            if (*line == '\0') {
                key[n] = '\0';
                value[0] = '\0';
                break;
            }
            if (*line == ':') {
                key[n] = '\0';
                part = 1;
                n = 0;
            } else if (*line != ' ') {
                key[n] = *line;
                n++;
            }
        } else {
            if (*line == '\0' || *line == '\n') {
                value[n] = '\0';
                break;
            }
            if (*line == ' ') {
                if (n != 0) {
                    value[n] = *line;
                    n++;
                }
            } else {
                value[n] = *line;
                n++;
            }
        }
    }
    if (part == 0) {
        key[n] = '\0';
    } else if (part == 1) {
        value[n] = '\0';
    }
}

/* 8007029C size 0x12C proven: clears 0x320 bytes and sets default values */
/* Constructor of the bike settings. Everything is 0 except a few default values, which stay when the text file
 * does not give them. */
BikeParam *BikeParam_ctor(BikeParam *self) {
    RaceVec3 backPos0;
    RaceVec3 backPos1;
    RaceVec3 backInt0;
    RaceVec3 backInt1;
    RaceVec3 backPos0Rev;
    RaceVec3 backPos1Rev;
    RaceVec3 backInt0Rev;
    RaceVec3 backInt1Rev;

    memset(self, 0, sizeof(BikeParam));
    self->scale = 1.0f;
    self->turoboSize = 1.0f;
    /* Tyre slip damping, front and rear. */
    self->tireSlipDumpF = 0.3f;
    self->tireSlipDumpR = 0.3f;
    /* Default start and end points of the back positions and back interest points; the "Rev" ones are the second set. */
    backPos0.x = 0.35f;
    backPos0.y = 0.0f;
    backPos0.z = 1.1f;
    self->backPos0.x = backPos0.x;
    self->backPos0.y = backPos0.y;
    self->backPos0.z = backPos0.z;
    backPos1.x = 0.35f;
    backPos1.y = 0.0f;
    backPos1.z = 1.1f;
    self->backPos1.x = backPos1.x;
    self->backPos1.y = backPos1.y;
    self->backPos1.z = backPos1.z;
    backInt0.x = 0.2f;
    backInt0.y = 0.0f;
    backInt0.z = 0.0f;
    self->backInt0.x = backInt0.x;
    self->backInt0.y = backInt0.y;
    self->backInt0.z = backInt0.z;
    backInt1.x = 0.2f;
    backInt1.y = 0.0f;
    backInt1.z = 0.0f;
    self->backInt1.x = backInt1.x;
    self->backInt1.y = backInt1.y;
    self->backInt1.z = backInt1.z;
    backPos0Rev.x = -0.4f;
    backPos0Rev.y = 0.0f;
    backPos0Rev.z = -1.5f;
    self->backPos0Rev.x = backPos0Rev.x;
    self->backPos0Rev.y = backPos0Rev.y;
    self->backPos0Rev.z = backPos0Rev.z;
    backPos1Rev.x = -0.4f;
    backPos1Rev.y = 0.0f;
    backPos1Rev.z = -1.5f;
    self->backPos1Rev.x = backPos1Rev.x;
    self->backPos1Rev.y = backPos1Rev.y;
    self->backPos1Rev.z = backPos1Rev.z;
    backInt0Rev.x = -0.3f;
    backInt0Rev.y = 0.0f;
    backInt0Rev.z = 0.0f;
    self->backInt0Rev.x = backInt0Rev.x;
    self->backInt0Rev.y = backInt0Rev.y;
    self->backInt0Rev.z = backInt0Rev.z;
    backInt1Rev.x = -0.3f;
    backInt1Rev.y = 0.0f;
    backInt1Rev.z = 0.0f;
    self->backInt1Rev.x = backInt1Rev.x;
    self->backInt1Rev.y = backInt1Rev.y;
    self->backInt1Rev.z = backInt1Rev.z;
    return self;
}

/* 800703C8 size 0x40 proven: deletes itself */
s32 BikeParam_dtor(BikeParam *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}
