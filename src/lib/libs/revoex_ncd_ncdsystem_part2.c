/* lib/libs/revoex_ncd_ncdsystem_part2.c  0x801F58A8-0x801F59A0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 fn_801F5998(void);
extern s32 lbl_803B1DE8;

/* 801F58A8 size 0xF0 likely: device path string */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern u32 *ncdCommonBuffer;
extern u32 lbl_803B2860;            /* bit 0: initialized */
extern const char *lbl_803B1DE0;    /* version text */
extern const char lbl_802A2DBC[];   /* source file */
extern const char lbl_802A2DC8[];   /* message: no memory */

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memset(void *dst, s32 value, u32 size);
void OSRegisterVersion(const char *version);
void OSInitMutex(OSMutex *mutex);
void OSLockMutex(OSMutex *mutex);
void OSPanic(const char *file, s32 line, const char *format, ...);
void *IPCGetBufferLo(void);
void *IPCGetBufferHi(void);
void IPCSetBufferLo(void *address);

/* one block from 0x803779A0 on */
static OSMutex ncdMutex __attribute__((aligned(32)));
static NCDResult ncdResult __attribute__((aligned(32)));
static IOSVector ncdVectors[4] __attribute__((aligned(32)));

/* takes the buffer from the memory for the other processor; leaves the mutex locked */
void NCDi_Init(void) {
    s32 enabled = OSDisableInterrupts();

    if (!(lbl_803B2860 & 1)) {
        u32 buffer;

        OSRegisterVersion(lbl_803B1DE0);
        OSInitMutex(&ncdMutex);
        buffer = ((u32)IPCGetBufferLo() + 31) & ~31;
        if ((u32)IPCGetBufferHi() - buffer < NCD_BUFFER_SIZE) {
            OSPanic(lbl_802A2DBC, 1457, lbl_802A2DC8);
        }
        IPCSetBufferLo((void *)(buffer + NCD_BUFFER_SIZE));
        ncdCommonBuffer = (u32 *)buffer;
        memset((void *)buffer, 0, NCD_BUFFER_SIZE);
        memset(&ncdResult, 0, sizeof(ncdResult));
        memset(ncdVectors, 0, sizeof(ncdVectors));
        lbl_803B2860 |= 1;
    }
    OSRestoreInterrupts(enabled);
    OSLockMutex(&ncdMutex);
}

/* 801F5998 size 0x8 none:  */
s32 fn_801F5998(void) {
    return lbl_803B1DE8;
}
