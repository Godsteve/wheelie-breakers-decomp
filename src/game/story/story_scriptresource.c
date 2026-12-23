/* game/story/story_scriptresource.c  0x800A2A58-0x800A2C64. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *File_dtor(void *arg0, s32 arg1);
void ScriptResource_Release(ScriptResource *self);
void *ScriptResource_ctor(void *arg0);
s32 ScriptResource_dtor(ScriptResource *self, s32 arg1);
void __dl__FPv(s32 arg0);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

/* 800A2A58 size 0x98 tested: clears request flags and file pointers | live: created once per screen, fields set in fresh memory */
void *ScriptResource_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    memset(arg0 + 0x2C, 0, 0x58);
    memset(arg0 + 0x84, 0, 0x38);
    memset(arg0 + 0xBC, 0, 0x38);
    M2C_FIELD(arg0, s32 *, 0xF4) = 0;
    M2C_FIELD(arg0, s32 *, 0xF8) = 0;
    memset(arg0 + 4, 0, 0x16);
    memset(arg0 + 0x1A, 0, 0xE);
    M2C_FIELD(arg0, s8 *, 0x28) = 0;
    return arg0;
}

/* 800A2AF0 size 0x54 tested: Release then delete | live: deleted once with its owner, same address */
s32 ScriptResource_dtor(ScriptResource *self, s32 arg1) {
    if (self != NULL) {
        ScriptResource_Release(self);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 800A2B44 size 0x120 tested: deletes all async files | live: memory of the resource object and off/on in the story talk */
/* Deletes all files of the story scene: the two common ones, 22 characters, 14 backgrounds and 14 hologram
 * backgrounds. */
void ScriptResource_Release(ScriptResource *self) {
    ScriptResource *chrSlot;
    ScriptResource *bgSlot;
    ScriptResource *solidSlot;
    s32 chrNo;
    s32 bgNo;
    s32 solidNo;
    void *oldCommonA;
    void *oldCommonB;
    void *chrFile;
    void *bgFile;
    void *solidFile;

    oldCommonA = self->commonFileA;
    if (oldCommonA != NULL) {
        File_dtor(oldCommonA, 1);
        self->commonFileA = NULL;
    }
    oldCommonB = self->commonFileB;
    if (oldCommonB != NULL) {
        File_dtor(oldCommonB, 1);
        self->commonFileB = NULL;
    }
    /* The files of the characters. The pointer moves on by 4 bytes each round. */
    chrSlot = self;
    chrNo = 0;
    do {
        chrFile = chrSlot->chrFiles[0];
        if (chrFile != NULL) {
            File_dtor(chrFile, 1);
            chrSlot->chrFiles[0] = NULL;
        }
        chrNo += 1;
        chrSlot = (ScriptResource *)((s8 *)chrSlot + 4);
    } while (chrNo < 0x16);
    /* The files of the backgrounds. */
    bgSlot = self;
    bgNo = 0;
    do {
        bgFile = bgSlot->bgFiles[0];
        if (bgFile != NULL) {
            File_dtor(bgFile, 1);
            bgSlot->bgFiles[0] = NULL;
        }
        bgNo += 1;
        bgSlot = (ScriptResource *)((s8 *)bgSlot + 4);
    } while (bgNo < 0xE);
    /* The files of the hologram backgrounds. */
    solidSlot = self;
    solidNo = 0;
    do {
        solidFile = solidSlot->bgSolidFiles[0];
        if (solidFile != NULL) {
            File_dtor(solidFile, 1);
            solidSlot->bgSolidFiles[0] = NULL;
        }
        solidNo += 1;
        solidSlot = (ScriptResource *)((s8 *)solidSlot + 4);
    } while (solidNo < 0xE);
    self->state = 0;
}
