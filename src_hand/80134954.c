/* wb-flags: -ipa file -use_lmw_stmw off -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/ipl/libs/RVL_SDK/src/dvd/dvdfs.c */
typedef struct FSTEntry {
    u32 isDirAndStringOff;  // 0x00
    union {
        struct {
            u32 parent;  // 0x04
            u32 next;    // 0x08
        } dir;
        struct {
            u32 position;  // 0x04
            u32 length;    // 0x08
        } file;
    };
} FSTEntry;

#define FILE_STRING_OFF(fstStart, i) ((fstStart)[i].isDirAndStringOff & 0x00FFFFFF)

extern FSTEntry *FstStart;
extern char *FstStringStart;

static u32 myStrncpy(char* dest, char* src, u32 maxlen) {
    u32 i = maxlen;

    while (i > 0 && *src != 0) {
        *dest++ = *src++;
        i--;
    }

    return (maxlen - i);
}

/* Writes the full path of a file or folder of the disc into path and returns its length. It calls itself for
 * the parent folder first. The text gets no end mark here. */
u32 entryToPath(u32 entry, char* path, u32 maxlen) {
    char* name;
    u32 loc;

    /* entry 0 is the root folder */
    if (entry == 0) {
        return 0;
    }

    /* all names stand in one block behind the file table */
    name = FstStringStart + FILE_STRING_OFF(FstStart, entry);
    loc = entryToPath(FstStart[entry].dir.parent, path, maxlen);

    /* no room left */
    if (loc == maxlen) {
        return loc;
    }

    *(path + loc++) = '/';
    loc += myStrncpy(path + loc, name, maxlen - loc);
    return loc;
}
