/* lib/sdk/trk_dolphin_trk_glue_2__8016593C.c: InitMetroTRKCommTable. Belongs to lib/sdk/trk_dolphin_trk_glue_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8016593C size 0x1D4 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-cc: GC/2.7 */
/* wb-flags: -inline on,deferred,auto -str readonly -sdata 0 -sdata2 0 -Cpp_exceptions off */

typedef void (*InterruptHandler)(s16 interrupt, OSContext *context);

/* functions of the connection to the PC */
typedef struct DBCommTable {
    int (*initialize_func)(void *inputPendingPtr, InterruptHandler handler);
    int (*init_interrupts_func)(void);
    int (*shutdown_func)(void);
    int (*peek_func)(void);
    int (*read_func)(u8 *dst, int size);
    int (*write_func)(const u8 *src, int size);
    int (*open_func)(void);
    int (*close_func)(void);
    int (*pre_continue_func)(void);
    int (*post_stop_func)(void);
} DBCommTable;                  /* size 0x28 */

extern u8 TRK_Use_BBA;
extern DBCommTable gDBCommTable;

void OSReport(const char *format, ...);
void PPCHalt(void);
static void TRK_board_display(char *text);
static void InitializeProgramEndTrap(void);
void *TRK_memcpy(void *dst, const void *src, u32 size);
void ICInvalidateRange(void *start, u32 size);
void DCFlushRange(void *start, u32 size);
int udp_cc_initialize(void *inputPendingPtr, InterruptHandler handler);
int udp_cc_shutdown(void);
int udp_cc_open(void);
int udp_cc_close(void);
int udp_cc_read(u8 *dst, int size);
int udp_cc_write(const u8 *src, int size);
int udp_cc_peek(void);
int udp_cc_pre_continue(void);
int udp_cc_post_stop(void);
int gdev_cc_initialize(void *inputPendingPtr, InterruptHandler handler);
int gdev_cc_shutdown(void);
int gdev_cc_open(void);
int gdev_cc_close(void);
int gdev_cc_read(u8 *dst, int size);
int gdev_cc_write(const u8 *src, int size);
int gdev_cc_peek(void);
int gdev_cc_pre_continue(void);
int gdev_cc_post_stop(void);
int gdev_cc_initinterrupts(void);

int InitMetroTRKCommTable(int hwId) {
    int result = 1;
    OSReport("Devkit set to : %ld\n", hwId);
    OSReport("MetroTRK : Sizeof Reply - %ld bytes\n", 64);
    TRK_Use_BBA = 0;

    if (hwId == 2) {  // BBA hardware
        OSReport("MetroTRK : Set to BBA\n");
        // Initialize gDBCommTable
        TRK_Use_BBA = 1;
        gDBCommTable.initialize_func = udp_cc_initialize;
        gDBCommTable.open_func = udp_cc_open;
        gDBCommTable.close_func = udp_cc_close;
        gDBCommTable.read_func = udp_cc_read;
        gDBCommTable.write_func = udp_cc_write;
        gDBCommTable.shutdown_func = udp_cc_shutdown;
        gDBCommTable.peek_func = udp_cc_peek;
        gDBCommTable.pre_continue_func = udp_cc_pre_continue;
        gDBCommTable.post_stop_func = udp_cc_post_stop;
        gDBCommTable.init_interrupts_func = NULL;
        return 0;
    } else if (hwId == 1) {  // NDEV hardware
        OSReport("MetroTRK : Set to NDEV hardware\n");
        // Initialize gDBCommTable
        gDBCommTable.initialize_func = gdev_cc_initialize;
        gDBCommTable.open_func = gdev_cc_open;
        gDBCommTable.close_func = gdev_cc_close;
        gDBCommTable.read_func = gdev_cc_read;
        gDBCommTable.write_func = gdev_cc_write;
        gDBCommTable.shutdown_func = gdev_cc_shutdown;
        gDBCommTable.peek_func = gdev_cc_peek;
        gDBCommTable.pre_continue_func = gdev_cc_pre_continue;
        gDBCommTable.post_stop_func = gdev_cc_post_stop;
        gDBCommTable.init_interrupts_func = gdev_cc_initinterrupts;
        return 0;
    } else {  // unknown hardware
        OSReport("MetroTRK : Set to UNKNOWN hardware. (%ld)\n", hwId);
        OSReport("MetroTRK : Invalid hardware ID passed from OS\n");
        OSReport("MetroTRK : Defaulting to GDEV Hardware\n");
        return 1;
    }
}

/* Two later functions of the original file. The compiler writes them first, so their constants stand in front of the texts above and shift them by 8. */
#pragma push
#pragma force_active on
static void TRK_board_display(char *text) {
    OSReport("%s\n", text);
}

/* Writes the letters END into the second instruction of PPCHalt. They are no real instruction, so the debugger
 * is called when the program gets there. Then the caches are updated. */
static void InitializeProgramEndTrap(void) {
    static const u32 EndofProgramInstruction = 'END';

    TRK_memcpy((u8 *)PPCHalt + 4, &EndofProgramInstruction, 4);
    ICInvalidateRange((u8 *)PPCHalt + 4, 4);
    DCFlushRange((u8 *)PPCHalt + 4, 4);
}
#pragma pop
