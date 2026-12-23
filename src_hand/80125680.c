/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OS.c; settings of the whole system library */
typedef struct OSIOSRev {
    u8 reserved;
    u8 major;
    u8 minor;
    u8 micro;
    u8 month;
    u8 date;
    u16 year;
} OSIOSRev;

#define OSPhysicalToCached(address) ((void *)((u32)(address) + 0x80000000))
#define OSPhysicalToUncached(address) ((void *)((u32)(address) + 0xC0000000))

u32 OSGetConsoleType(void);
u32 OSGetConsoleSimulatedMem1Size(void);
u32 OSGetConsoleSimulatedMem2Size(void);
void *OSGetMEM1ArenaHi(void);
void *OSGetMEM1ArenaLo(void);
void *OSGetMEM2ArenaHi(void);
void *OSGetMEM2ArenaLo(void);
void OSReport(const char *format, ...);

const char *__OSVersion = "<< RVL_SDK - OS \trelease build: Jan 30 2008 01:38:43 (0x4199_60831) >>";

static inline void __OSGetIOSRev(OSIOSRev* rev) {
    u32 iosVer, iosBuild;
    iosVer = *(u32*)OSPhysicalToUncached(0x3140);
    iosBuild = *(u32*)OSPhysicalToUncached(0x3144);

    rev->reserved = ((iosVer >> 24) & 0xFF);
    rev->major = ((iosVer >> 16) & 0xFF);
    rev->minor = ((iosVer >> 8) & 0xFF);
    rev->micro = (iosVer & 0xFF);

    rev->month = (((iosBuild >> 20) & 0xF) * 10 + ((iosBuild >> 16) & 0xF));
    rev->date = (((iosBuild >> 12) & 0xF) * 10 + ((iosBuild >> 8) & 0xF));
    rev->year = (((iosBuild >> 4) & 0xF) * 10 + (iosBuild & 0xF) + 2000);
}

/* Prints the start-up report of the system: build date, type of console, firmware version, memory size and the
 * free memory areas. */
void ReportOSInfo(void) {
    u32 consoleType;
    u32 sysMemSize;
    OSIOSRev ios;
    void* MEM1Hi;
    void* MEM1Lo;
    void* MEM2Hi;
    void* MEM2Lo;

    OSReport("\nRevolution OS\n");
     OSReport("Kernel built : %s %s\n", "Jan 30 2008", "01:38:43");
    OSReport("Console Type : " );

    consoleType = OSGetConsoleType();

    /* the top four bits tell the kind of machine: 0 console, 1 development hardware or emulator, 2 TDEV */
    switch (consoleType & 0xF0000000) {
        case 0:
            switch (consoleType) {
                case 0x11:
                    OSReport("Pre-production board 1\n");
                    break;
                case 0x12:
                    OSReport("Pre-production board 2-1\n");
                    break;
                case 0x20:
                    OSReport("Pre-production board 2-2\n");
                    break;
                case 0x100:
                    OSReport("RVA 1\n");
                    break;
                default:
                    OSReport("Retail %d\n", consoleType);
                    break;
            }

            break;

        case 0x10000000:
            switch (consoleType) {
                case 0x10000021:
                    OSReport("NDEV 2.1\n");
                    break;
                case 0x10000020:
                    OSReport("NDEV 2.0\n");
                    break;
                case 0x10000012:
                    OSReport("NDEV 1.2\n");
                    break;
                case 0x10000011:
                    OSReport("NDEV 1.1\n");
                    break;
                case 0x10000010:
                    OSReport("NDEV 1.0\n");
                    break;
                case 0x10000008:
                    OSReport("Revolution Emulator\n");
                    break;
                default:
                    OSReport("Emulation platform (%08x)\n", consoleType);
                    break;
            }

            break;

        case 0x20000000:
            OSReport("TDEV-based emulation HW%d\n", (consoleType & ~0xF0000000) - 3);
            break;
        default:
            OSReport("%08x\n", consoleType);
            break;
    }


    /* version and date of the firmware (IOS) */
    __OSGetIOSRev(&ios);
    OSReport("Firmware     : %d.%d.%d ", ios.major, ios.minor, ios.micro);
    OSReport("(%d/%d/%d)\n", ios.month, ios.date, ios.year);
    sysMemSize = (OSGetConsoleSimulatedMem1Size() + OSGetConsoleSimulatedMem2Size());
    OSReport("Memory %d MB\n", sysMemSize/(1024*1024));

    /* free areas of the two memories */
    MEM1Hi = OSGetMEM1ArenaHi();
    MEM1Lo = OSGetMEM1ArenaLo();
    OSReport("MEM1 Arena : 0x%x - 0x%x\n", MEM1Lo, MEM1Hi);
    MEM2Hi = OSGetMEM2ArenaHi();
    MEM2Lo = OSGetMEM2ArenaLo();
    OSReport("MEM2 Arena : 0x%x - 0x%x\n", MEM2Lo, MEM2Hi);
}
