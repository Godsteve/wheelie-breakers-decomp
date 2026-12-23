/* lib/sdk/rvl_os_oslaunch.c  0x80131FFC-0x8013217C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80131FFC size 0x180 likely: copy of the OSExec argument packer */
#pragma use_lmw_stmw off
void *memset(void *dst, int value, unsigned long size);
unsigned long strlen(const char *str);
char *strcpy(char *dst, const char *src);

/* first bytes of the boot information (bi2) */
typedef struct BootInfo2 { /* size 0x2000, the arguments are stored from the end */
    /* 0x0000 */ u32 unk00[2];
    /* 0x0008 */ u32 argOffset;
    /* 0x000C */ u8 unk0C[0x1FF4];
} BootInfo2;

/* packs the arguments of the next program into the boot information, from its end downwards; pointers become
 * offsets */
s32 OSLaunch_PackArgs(void *addr, s32 argc, char **argv) {
    s32 numArgs;
    char *base;
    char *arg;
    char *ptr;
    char **list;
    u32 i;

    base = (char *)addr;
    memset(base, 0, sizeof(BootInfo2));
    if (argc == 0) {
        ((BootInfo2 *)base)->argOffset = 0;
    } else {
        numArgs = argc;
        ptr = base + sizeof(BootInfo2);
        while (--argc >= 0) {
            arg = argv[argc];
            ptr -= strlen(arg) + 1;
            strcpy(ptr, arg);
            argv[argc] = (char *)(ptr - base);
        }
        ptr = base + ((ptr - base) & ~3);
        ptr -= sizeof(char *) * (numArgs + 1);
        list = (char **)ptr;
        for (i = 0; i < numArgs + 1; i++) {
            list[i] = argv[i];
        }
        ptr -= sizeof(s32);
        *(s32 *)ptr = numArgs;
        ((BootInfo2 *)base)->argOffset = ptr - base;
    }
    return 1;
}
