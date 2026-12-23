/* game/story/story_scriptresource_part2.c  0x800A2E60-0x800A3124. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *File_GetData(void *file);
s32 File_IsLoaded(void *file);
void *File_ctorPriority(void *self, const char *path, u8 useMEM2, s8 priority);
void *ScriptResource_GetBgData(ScriptResource *self, u8 id);
void *ScriptResource_GetBgSolidData(ScriptResource *self, u8 id);
void *ScriptResource_GetChrData(ScriptResource *self, u8 id);
void *ScriptResource_GetPosData(ScriptResource *self);
void ScriptResource_GetWindowData(ScriptResource *self);
u32 ScriptResource_IsLoaded(ScriptResource *self, u8 id, s32 kind);
s32 ScriptResource_IsReady(s32 *arg0);
void ScriptResource_LoadCommon(ScriptResource *self);
void ScriptResource_Update(ScriptResource *self);
extern char lbl_80254B20[];
extern char *lbl_803B12E0;
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
char *strcat(char *dst, const char *src);
char *strcpy(char *dst, const char *src);

/* 800A2E60 size 0x94 tested: file-ready test for type 0 chr, 1 bg, 2 bg solid | live: memory of the resource object and off/on in the story talk */
/* Returns 1 when a file is loaded. kind: 0 character, 1 background, 2 hologram background. A hologram
 * background that does not exist also counts as loaded. */
u32 ScriptResource_IsLoaded(ScriptResource *self, u8 id, s32 kind) {
    switch (kind) {
    case 0:
        if (id < 22 && self->chrFiles[id] != NULL) {
            return File_IsLoaded(self->chrFiles[id]);
        }
        break;
    case 1:
        if (id < 14 && self->bgFiles[id] != NULL) {
            return File_IsLoaded(self->bgFiles[id]);
        }
        break;
    case 2:
        if (id < 14) {
            if (self->bgSolidFiles[id] != NULL) {
                return File_IsLoaded(self->bgSolidFiles[id]);
            }
            return 1;
        }
        break;
    }
    return 0;
}

/* 800A2EF4 size 0x10C tested: loads /story_window.brres | live: memory of the resource object and off/on in the story talk */
/* Starts loading the two files that every story scene needs: positions and message window. */
void ScriptResource_LoadCommon(ScriptResource *self) {
    char path[0x200];
    void *file;

    memset(path, 0, sizeof(path));
    if (self->commonFileB == NULL) {
        strcpy(path, lbl_803B12E0);
        strcat(path, lbl_80254B20);
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, path, 1, 1);
        }
        self->commonFileB = file;
        self->loadCount++;
    }
    memset(path, 0, sizeof(path));
    if (self->commonFileA == NULL) {
        strcpy(path, lbl_803B12E0);
        strcat(path, lbl_80254B20 + 0x14);
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, path, 1, 1);
        }
        self->commonFileA = file;
        self->loadCount++;
    }
    self->state = 1;
}

/* 800A3000 size 0x70 tested: waits for the common files | live: memory of the resource object and off/on in the story talk */
#define File_IsLoaded ((u8 (*)(void *file))File_IsLoaded)
/* Waits for the two common files; when both are loaded the state becomes 2 (ready). */
void ScriptResource_Update(ScriptResource *self) {
    if (self->state == 1) {
        s32 loaded = 0;

        loaded += File_IsLoaded(self->commonFileA);
        loaded += File_IsLoaded(self->commonFileB);
        if ((u8)loaded == self->loadCount) {
            self->state = 2;
        }
    }
}
#undef File_IsLoaded

/* 800A3070 size 0x14 tested: tests state | live: memory of the resource object and off/on in the story talk */
s32 ScriptResource_IsReady(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 800A3084 size 0x30 proven: data of chr file +2C[id] */
/* Returns the loaded file of a character, or NULL. */
void *ScriptResource_GetChrData(ScriptResource *self, u8 id) {
    if (id >= 22) {
        return NULL;
    }
    if (self->chrFiles[id] != NULL) {
        return File_GetData(self->chrFiles[id]);
    }
    return NULL;
}

/* 800A30B4 size 0x30 proven: data of bg file +84[id] */
/* Returns the loaded file of a background, or NULL. */
void *ScriptResource_GetBgData(ScriptResource *self, u8 id) {
    if (id >= 14) {
        return NULL;
    }
    if (self->bgFiles[id] != NULL) {
        return File_GetData(self->bgFiles[id]);
    }
    return NULL;
}

/* 800A30E4 size 0x30 proven: data of bg solid file +BC[id] */
/* Returns the loaded file of a hologram background, or NULL. */
void *ScriptResource_GetBgSolidData(ScriptResource *self, u8 id) {
    if (id >= 14) {
        return NULL;
    }
    if (self->bgSolidFiles[id] != NULL) {
        return File_GetData(self->bgSolidFiles[id]);
    }
    return NULL;
}

/* 800A3114 size 0x8 tested: live test: Code: it returns commonFileB, which ScriptResource_LoadCommon loads from '/story_window.brres'. The present owner of the name, 800A311C, returns '/story_pos.brres'. Rename that one first, f */
#define File_GetData ((s32 (*)(void *arg0))File_GetData)
void ScriptResource_GetWindowData(ScriptResource *self) {
    File_GetData(self->commonFileB);
}
#undef File_GetData

/* 800A311C size 0x8 tested: live test: Repeated live: the file object at +F4 has the path /Menu/Story/story_pos.brres. The file at +F8 is story_window.brres, so 800A3114 (GetWindowData2) should become ScriptResource_GetWindowDat */
#define File_GetData ((s32 (*)(void *arg0))File_GetData)
void *ScriptResource_GetPosData(ScriptResource *self) {
    return File_GetData(self->commonFileA);
}
#undef File_GetData
