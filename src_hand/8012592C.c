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

typedef struct {
    s32 valid;
    u32 restartCode;
    u32 bootDol;
    void* regionStart;
    void* regionEnd;
    s32 argsUseDefault;
    void* argsAddr;
} OSExecParams;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[14];
    u32 rvlMagic;
    u32 gcMagic;
} DVDDiskID;

typedef struct DVDDriveInfo {
    u16 revisionLevel;
    u16 deviceCode;
    u32 releaseDate;
    u8 pad[24];
} DVDDriveInfo;

typedef struct OSBootInfo_s {
    DVDDiskID diskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void* arenaLo;
    void* arenaHi;
    void* FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

typedef s64 OSTime;

#define OSIsMEM1Region(address) (((u32)(address) & 0x30000000) == 0x00000000)
#define OSIsMEM2Region(address) (((u32)(address) & 0x30000000) == 0x10000000)
#define OSRoundUp32B(x) (((u32)(x) + 32 - 1) & ~(32 - 1))
u32 OSGetConsoleType(void);
u32 OSGetConsoleSimulatedMem1Size(void);
u32 OSGetConsoleSimulatedMem2Size(void);
void *OSGetMEM1ArenaHi(void);
void *OSGetMEM1ArenaLo(void);
void *OSGetMEM2ArenaHi(void);
void *OSGetMEM2ArenaLo(void);
void OSReport(const char *format, ...);

void ClearArena(void);
void ClearMEM2Arena(void);
void DVDInit(void);
void EXIInit(void);
void EnableMetroTRKInterrupts(void);
void IPCCltInit(void);
void OSDisableInterrupts(void);
void OSEnableInterrupts(void);
void OSExceptionInit(void);
void OSReturnToMenu(void);
void PPCDisableSpeculation(void);
void PPCSetFpNonIEEEMode(void);
u32 SCCheckStatus(void);
void SCInit(void);
void SIInit(void);
u32 __DVDCheckDevice(void);
void __OSCacheInit(void);
void __OSContextInit(void);
OSTime __OSGetSystemTime(void);
void __OSInitAlarm(void);
void __OSInitAudioSystem(void);
void __OSInitIPCBuffer(void);
void __OSInitMemoryProtection(void);
void __OSInitNet(void);
void __OSInitPlayTime(void);
void __OSInitSTM(void);
void __OSInitSram(void);
void __OSInitSystemCall(void);
void __OSInterruptInit(void);
void __OSModuleInit(void);
void __OSStartPlayRecord(void);
void __OSThreadInit(void);
void __OSGetExecParams(OSExecParams *params);
void PPCMtmmcr0(u32 value);
void PPCMtmmcr1(u32 value);
void PPCMtpmc1(u32 value);
void PPCMtpmc2(u32 value);
void PPCMtpmc3(u32 value);
void PPCMtpmc4(u32 value);
void PPCMthid2(u32 value);
void PPCMthid4(u32 value);
u32 PPCMfhid2(void);
void OSSetMEM1ArenaLo(void *address);
void OSSetMEM1ArenaHi(void *address);
void OSSetMEM2ArenaLo(void *address);
void OSSetMEM2ArenaHi(void *address);
void OSPanic(const char *file, int line, const char *format, ...);
void DCInvalidateRange(void *address, u32 size);
s32 DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo *info, void (*callback)(s32 result, DVDCommandBlock *block));
void InquiryCallback(s32 result, DVDCommandBlock *block);

static DVDDriveInfo DriveInfo;
static DVDCommandBlock DriveBlock;
s32 __OSInIPL = 0;
s32 __OSInNandBoot = 0;
__declspec(weak) s32 __OSIsGcam = 0;
OSTime __OSStartTime;
extern s32 __OSInReboot;

static OSBootInfo *volatile BootInfo;
static u32 *BI2DebugFlag;
static u32 BI2DebugFlagHolder;

volatile u16 __OSDeviceCode : 0x800030E6;

/* the linker script makes these three; symbols.txt does not list them, so they carry their address */
#define __ArenaHi __ArenaHi_81700000
#define __ArenaLo __ArenaLo_803C86A0
#define _stack_addr _stack_addr_803C66A0
extern u8 __ArenaHi[];
extern u8 __ArenaLo[];
extern u8 _stack_addr[];
extern u32 __DVDLongFileNameFlag;
extern u32 __PADSpec;
static s32 AreWeInitialized = 0;
OSExecParams __OSRebootParams;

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

static inline u8 OSGetAppType(void) {
    if (__OSInIPL) {
        return 0x40;
    }

    return *((u8*)OSPhysicalToCached(0x3184));
}

static inline void OSRegisterVersion(const char *id) {
    OSReport("%s\n", id);
}

static inline void CheckTargets(void) {
    switch (*(u8*)OSPhysicalToCached(0x315C)) {
        case 0x80:
            break;
        case 0x81:
            OSReport("OS ERROR: boot program is not for RVL target. Please use correct boot program.\n");
            OSPanic("OS.c", 0x47E, "Failed to run app");
            break;
        default:
            break;
    }

    switch (*(u8*)OSPhysicalToCached(0x315D)) {
        case 0x80:
            break;
        case 0x81:
            OSReport("OS ERROR: apploader[D].img is not for RVL target. Please use correct apploader[D].img.\n");
            OSPanic("OS.c", 0x490, "Failed to run app");
            break;
        default:
            break;
    }
}

static inline void DisableWriteGatherPipe(void) {
    u32 hid2 = PPCMfhid2();
    hid2 &= 0xBFFFFFFF;
    PPCMthid2(hid2);
}

static void ReportOSInfo(void) {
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


    __OSGetIOSRev(&ios);
    OSReport("Firmware     : %d.%d.%d ", ios.major, ios.minor, ios.micro);
    OSReport("(%d/%d/%d)\n", ios.month, ios.date, ios.year);
    sysMemSize = (OSGetConsoleSimulatedMem1Size() + OSGetConsoleSimulatedMem2Size());
    OSReport("Memory %d MB\n", sysMemSize/(1024*1024));

    MEM1Hi = OSGetMEM1ArenaHi();
    MEM1Lo = OSGetMEM1ArenaLo();
    OSReport("MEM1 Arena : 0x%x - 0x%x\n", MEM1Lo, MEM1Hi);
    MEM2Hi = OSGetMEM2ArenaHi();
    MEM2Lo = OSGetMEM2ArenaLo();
    OSReport("MEM2 Arena : 0x%x - 0x%x\n", MEM2Lo, MEM2Hi);
}

/* Starts the operating system. It runs once before the game: it sets up the processor, finds the free memory
 * areas, and starts all the parts of the system and the disc drive. */
void OSInit(void) {
    void* bi2StartAddr;
    void* arenaAddr;

    if (AreWeInitialized != 0) {
        return;
    }

    /* run only once */
    AreWeInitialized = 1;
    __OSStartTime = __OSGetSystemTime();
    OSDisableInterrupts();
    __OSGetExecParams(&__OSRebootParams);

    /* switch off the performance counters and set the processor modes */
    PPCMtmmcr0(0);
    PPCMtmmcr1(0);
    PPCMtpmc1(0);
    PPCMtpmc2(0);
    PPCMtpmc3(0);
    PPCMtpmc4(0);
    PPCMthid4(0x83900000);
    PPCDisableSpeculation();
    PPCSetFpNonIEEEMode();

    BootInfo = (OSBootInfo*)OSPhysicalToCached(0);
    BI2DebugFlag = 0;
    __DVDLongFileNameFlag = 0;

    /* debug settings from the disc (bi2); a copy is kept at 0x30E8 for programs started later */
    bi2StartAddr = *(void**)OSPhysicalToCached(0xF4);

    if (bi2StartAddr != 0) {
        BI2DebugFlag = (u32*)((u32)bi2StartAddr + 0xC);
        __PADSpec = *(u32*)((u32)bi2StartAddr + 0x24);

        *(u8*)OSPhysicalToCached(0x30E8) = (u8)*BI2DebugFlag;
        *(u8*)OSPhysicalToCached(0x30E9) = (u8)__PADSpec;
    }
    else {
        if (((OSBootInfo*)OSPhysicalToCached(0))->arenaHi != NULL) {
            BI2DebugFlagHolder = (u32)*(u8*)OSPhysicalToCached(0x30E8);
            BI2DebugFlag = &BI2DebugFlagHolder;
            __PADSpec = (u32)*(u8*)OSPhysicalToCached(0x30E9);
        }
    }

    __DVDLongFileNameFlag = 1;

    /* start of the free MEM1 area: a value given by the loader, or the end of the program */
    arenaAddr = (void*)*(u32*)OSPhysicalToCached(0x310C);

    if (arenaAddr == NULL) {
        if (OSIsMEM1Region((void*)__ArenaLo)) {
            void* tmp = BootInfo->arenaLo;
            arenaAddr = tmp == NULL ? (void*)__ArenaLo : tmp;
        
            if (!BootInfo->arenaLo&& (BI2DebugFlag && (*(BI2DebugFlag) < 2))) {
                arenaAddr = (void*)OSRoundUp32B(_stack_addr);
            }
        }
        else {
            arenaAddr = (void*)0x80004000;
        }
    }

    OSSetMEM1ArenaLo(arenaAddr);

    /* end of the free MEM1 area */
    arenaAddr = (void*)*(u32*)OSPhysicalToCached(0x3110);

    if (arenaAddr == NULL) {
        void* tmp = BootInfo->arenaHi;
        arenaAddr = tmp == NULL ? (void*)__ArenaHi : tmp;
    }

    OSSetMEM1ArenaHi(arenaAddr);

    /* start of the free MEM2 area */
    arenaAddr = (void*)*(u32*)OSPhysicalToCached(0x3124);

    if (arenaAddr != 0) {
        if (OSIsMEM2Region((void*)__ArenaLo)) {
            arenaAddr = (void*)__ArenaLo;

            if ((BI2DebugFlag && (*(BI2DebugFlag) < 2))) {
                arenaAddr = (void*)OSRoundUp32B(_stack_addr);
            }
        }
        else {
            if ((u32)arenaAddr >= 0x90000000 && (u32)arenaAddr < 0x90000800) {
                arenaAddr = (void*)0x90000800;
            }
        }

        OSSetMEM2ArenaLo(arenaAddr);
    }


    /* end of the free MEM2 area */
    arenaAddr = (void*)*(u32*)OSPhysicalToCached(0x3128);

    if (arenaAddr != 0) {
        OSSetMEM2ArenaHi(arenaAddr);
    }

    /* start the parts of the system one after the other */
    __OSInitIPCBuffer();
    OSExceptionInit();
    __OSInitSystemCall();
    __OSInitAlarm();
    __OSModuleInit();
    __OSInterruptInit();
    __OSContextInit();
    __OSCacheInit();
    EXIInit();
    SIInit();
    __OSInitSram();
    __OSThreadInit();
    __OSInitAudioSystem();
    DisableWriteGatherPipe();

    if (!__OSInIPL) {
        __OSInitMemoryProtection();
    }

    ReportOSInfo();
    OSRegisterVersion(__OSVersion);

    /* a debugger is attached */
    if (BI2DebugFlag && (*(BI2DebugFlag) >= 2)) {
        EnableMetroTRKInterrupts();
    }

    /* clear the free memory on a normal start */
    if (!__OSInNandBoot && !__OSInReboot) {
        ClearArena();
        ClearMEM2Arena();
    }

    OSEnableInterrupts();
    /* from here on the system can talk to the firmware */
    IPCCltInit();

    if (!__OSInNandBoot && !__OSInReboot) {
        __OSInitSTM();

        SCInit();

        /* do nothing until SC is not busy */
        while (SCCheckStatus() == 1) {

        }

        __OSInitNet();
    }

    if (!__OSInIPL) {
        /* start the disc drive and ask what kind of drive it is */
        CheckTargets();
        DVDInit();

        if (__OSIsGcam) {
            __OSDeviceCode = (u16)(0x8000 | 0x1000);
        }
        else if (!__OSDeviceCode) {
            DCInvalidateRange(&DriveInfo, sizeof(DriveInfo));
            DVDInquiryAsync(&DriveBlock, &DriveInfo, InquiryCallback);
        }

        /* a disc program without a readable disc: back to the Wii Menu */
        if (OSGetAppType() == 0x80 && !__OSInReboot) {
            if (!__DVDCheckDevice()) {
                OSReturnToMenu();
            }
        }
    }

    if (!__OSInIPL && !__OSInNandBoot) {
        __OSInitPlayTime();
    }

    if (!__OSInIPL && !__OSInNandBoot && !__OSInReboot) {
        /* start the play time record */
        __OSStartPlayRecord();
    }
}
