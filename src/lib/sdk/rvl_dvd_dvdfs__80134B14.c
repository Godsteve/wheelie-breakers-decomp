/* lib/sdk/rvl_dvd_dvdfs__80134B14.c: DVDChangeDir. Belongs to lib/sdk/rvl_dvd_dvdfs.c, kept apart because its declarations differ from its neighbours'. */
/* 80134B14 size 0x4C proven: sets currentDirectory when the entry is a directory */
#include "wb/sdk.h"

/* wb-flags: -ipa file -use_lmw_stmw off -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* one line of the disc's file table */
typedef struct FSTEntry {
    u32 typeAndName;        /* top byte: 1 for a folder; the rest: where the name is */
    u32 parentOrPosition;
    u32 nextOrLength;
} FSTEntry;

#define IS_FOLDER(index) ((FstStart_803B2208[index].typeAndName & 0xFF000000) != 0)

extern FSTEntry *FstStart_803B2208;
extern u32 currentDirectory;
s32 DVDConvertPathToEntrynum(const char *path);

/* Makes a folder of the disc the starting point for relative paths.
   Returns 1 on success, 0 when the path does not exist or names a file. */
s32 DVDChangeDir(const char *path) {
    s32 entry = DVDConvertPathToEntrynum(path);

    if (entry < 0 || !IS_FOLDER(entry)) {
        return 0;
    }
    currentDirectory = entry;
    return 1;
}
