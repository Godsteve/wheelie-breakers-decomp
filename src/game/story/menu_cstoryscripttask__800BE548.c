/* game/story/menu_cstoryscripttask__800BE548.c: CStoryScriptTask_ScanScriptDir. Belongs to game/story/menu_cstoryscripttask.c, kept apart because its declarations differ from its neighbours'. */
/* 800BE548 size 0x188 tested: opens /Script, keeps names ending in dat in the +1C list | live: normal: list of 25 st_*.dat names is filled; off: list stays empty */
#include "wb/story.h"

typedef struct ScriptFile {
    u8 isDir;               /* 1 for the way back to the parent folder */
    char name[0x200];
} ScriptFile; /* size 0x201 */
typedef struct ScriptBrowser {
    /* 0x0000 */ u8 unk0[0x1C];
    /* 0x001C */ ScriptFile files[100];
    /* 0xC880 */ s32 fileCount;
    /* 0xC884 */ char dirPath[0x200];
    /* 0xCA84 */ s32 cursor;
    /* 0xCA88 */ s32 scroll;
    /* 0xCA8C */ s32 depth;
} ScriptBrowser;
typedef struct DVDDir {
    u32 entryNum;
    u32 location;
    u32 next;
} DVDDir;
typedef struct DVDDirEntry {
    u32 entryNum;
    s32 isDir;
    char *name;
} DVDDirEntry;
typedef struct ScriptTaskText {
    char title[0x14];
    char rootDir[2];        /* 0x14: "/" */
    char scriptDir[8];      /* 0x16: "/Script" */
    char thisDir[2];        /* 0x1E: "." */
    char parentDir[3];      /* 0x20: ".." */
    char extension[4];      /* 0x23: "dat" */
} ScriptTaskText;
extern const ScriptTaskText lbl_802563E4;
s32 DVDOpenDir(const char *path, DVDDir *dir);
s32 DVDReadDir(DVDDir *dir, DVDDirEntry *entry);
s32 DVDCloseDir(DVDDir *dir);
char *strcpy(char *dst, const char *src);
u32 strlen(const char *text);
int stricmp(const char *a, const char *b);

/* Lists the script files of a folder on the disc, at most 100. Below the top folder the first entry leads back
 * to the folder above. If the folder cannot be opened the list is empty. */
void CStoryScriptTask_ScanScriptDir(ScriptBrowser *self) {
    DVDDir dir;
    DVDDirEntry entry;

    if (DVDOpenDir(self->dirPath, &dir) == 0) {
        self->fileCount = 0;
        return;
    }
    /* In a sub folder the first entry is '..'. */
    if (self->depth == 0) {
        self->fileCount = 0;
    } else {
        self->fileCount = 1;
        self->files[0].isDir = 1;
        strcpy(self->files[0].name, lbl_802563E4.parentDir);
    }
    while (self->fileCount < 100) {
        s32 i;
        const char *extension;

        if (DVDReadDir(&dir, &entry) == 0) {
            break;
        }
        strcpy(self->files[self->fileCount].name, entry.name);
        /* Look for the last dot to find the ending of the name. */
        i = strlen(entry.name) - 2;
        extension = NULL;
        for (; i >= 0; i--) {
            if (entry.name[i] == '.') {
                extension = &entry.name[i + 1];
                break;
            }
        }
        /* Only files with the ending 'dat' are kept. Others are overwritten by the next name. */
        if (stricmp(extension, lbl_802563E4.extension) == 0) {
            self->files[self->fileCount].isDir = 0;
            self->fileCount++;
        }
    }
    DVDCloseDir(&dir);
    /* Start at the top of the list. */
    self->cursor = 0;
    self->scroll = 0;
}
