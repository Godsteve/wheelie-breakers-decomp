/* lib/sdk/rvl_os_osexec_2__80128DB4.c: OSExec_OpenGamePartition. Belongs to lib/sdk/rvl_os_osexec_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80128DB4 size 0x66C guess: reads the partition table, checks ticket and play time, opens the partition; string OSExec(): The specified game doesn't exist */
#include "wb/sdk.h"

/* wb-flags: -ipa file -use_lmw_stmw off -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSExec.c (branch VERSION == RMGK01) */
typedef u8 IOSCName[64];
typedef u8 IOSCSigDummy[60];
typedef u8 IOSCHash[20];

typedef u8 CSLOSEccPublicKey[60];
typedef u8 CSLOSRsaSig2048[256];

typedef u8 CSLOSAesKey[16];

typedef CSLOSEccPublicKey IOSCEccPublicKey;
typedef CSLOSRsaSig2048 IOSCRsaSig2048;

typedef CSLOSAesKey IOSCAesKey;

typedef enum {
    IOSC_SIG_RSA4096 = 0x00010000,
    IOSC_SIG_RSA2048,
    IOSC_SIG_ECC
} IOSCCertSigType;

typedef struct {
        IOSCCertSigType sigType;
        IOSCRsaSig2048 sig;
        IOSCSigDummy dummy;
        IOSCName issuer;
} IOSCSigRsa2048;

typedef u32 ESId;
typedef u32 ESContentId;
typedef u64 ESTitleId;
typedef u64 ESTicketId;
typedef u8 ESVersion;
typedef u16 ESTitleVersion;
typedef ESTitleId ESSysVersion;
typedef u32 ESTitleType;
typedef u16 ESContentType;
typedef u8 ESTmdReserved[62];
typedef u8 ESTicketReserved[48];
typedef u8 ESSysAccessMask[2];
typedef u8 ESCidxMask[64];

#pragma pack(push, 4)

typedef struct {
    ESVersion version;
    ESSysVersion sysVersion;
    ESTitleId titleId;
    ESTitleType type;
    u16 groupId;
    ESTmdReserved reserved;
    ESTitleVersion titleVersion;
    u16 numContents;
} ESTmdViewHeader;

typedef struct {
    ESContentId cid;
    u16 index;
    ESContentType type;
    u64 size;
} ESCmdView;

typedef struct {
    u32 code;
    u32 limit;
} ESLpEntry;

typedef struct {
    ESVersion version;
    ESTicketId ticketID;
    ESId devID;
    ESTitleId titleID;
    ESSysAccessMask sysAccessMask;
    u16 ticketVer;
    u32 accTitleID;
    u32 accTitleMask;
    u8 license;
    ESTicketReserved reserved;
    u8 audit;
    ESCidxMask cidxMask;
    ESLpEntry limits[8];
} ESTicketView;

typedef struct {
    ESTmdViewHeader head;
    ESCmdView contents[512];
} ESTmdView;

typedef struct {
    ESContentId cid;
    u16 index;
    ESContentType type;
    u64 size;
    IOSCHash hash;
} ESContentMeta;

typedef struct {
    ESVersion version;
    ESVersion caCrlVersion;
    ESVersion signerCrlVersion;
    ESSysVersion sysVersion;
    ESTitleId titleId;
    ESTitleType type;
    u16 groupId;
    ESTmdReserved reserved;
    u32 accessRights;
    ESTitleVersion titleVersion;
    u16 numContents;
    u16 bootIndex;
} ESTitleMetaHeader;

typedef struct {
    IOSCSigRsa2048 sig;
    ESTitleMetaHeader head;
    ESContentMeta contents[512];
} ESTitleMeta;

typedef struct {
    IOSCSigRsa2048 sig; 
    IOSCEccPublicKey serverPubKey;
    ESVersion version;
    ESVersion caCrlVersion;
    ESVersion signerCrlVersion;
    IOSCAesKey titleKey;
    ESTicketId ticketId;
    ESId deviceId;
    ESTitleId titleId;
    ESSysAccessMask sysAccessMask;
    u16 ticketVersion;
    u32 accessTitleId;
    u32 accessTitleMask;
    u8 licenseType;
    ESTicketReserved reserved;
    u8 audit;
    ESCidxMask cidxMask;
    ESLpEntry limits[8];
} ESTicket;
#pragma pack(pop)

typedef struct DVDGamePartition {
    ESTicket ticket;
    u32 tmdSize;
    ESTitleMeta* tmd;
    u32 certBlobSize;
    void* certBlob;
    u8* h3Hashes;
    u8* encryptedArea;
} DVDGamePartition;

typedef struct DVDPartitionInfo {
    DVDGamePartition* gamePartition;
    u32 type;
} DVDPartitionInfo;

typedef struct DVDGameTOC {
    u32 numGamePartitions;
    DVDPartitionInfo* partitionInfos;
} DVDGameTOC;

typedef enum {
    OSPLAYTIME_PERMANENT = 0,
    OSPLAYTIME_LIMITED = 1,
    OSPLAYTIME_LIMITED_LAUNCH = 4,
    OSPLAYTIME_OTHER = 9
} __OSPlayTimeType;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[22];
} DVDDiskID;

typedef void (*DVDLowCallback)(u32 intType);

#define OSPhysicalToCached(address) ((void *)((u32)(address) + 0x80000000))
#define OSRoundUp32B(x) (((u32)(x) + 32 - 1) & ~(32 - 1))

volatile u32 __OSLaunchPartitionType : 0x80003194;
volatile u8 __OSLockedFlag : 0x80003187;

extern volatile u32 DVDLowIntType;
extern u32 __OSNextPartitionType;
static DVDDiskID id __attribute__((aligned(32)));

void OSReport(const char *format, ...);
void *OSAllocFromMEM1ArenaLo(u32 size, u32 align);
s32 ESP_InitLib(void);
s32 ESP_CloseLib(void);
s32 ESP_LaunchTitle(ESTitleId titleId, ESTicketView *ticketView);
s32 ESP_GetTicketViews(ESTitleId titleId, ESTicketView *ticketViews, u32 *count);
s32 ESP_DiGetTicketView(const void *ticket, ESTicketView *ticketView);
s32 ESP_DiGetTmd(ESTitleMeta *tmd, u32 *size);
s32 OSPlayTimeIsLimited(void);
s32 __OSGetPlayTime(ESTicketView *ticketView, __OSPlayTimeType *type, u32 *remain);
void __OSWriteExpiredFlag(void);
void __OSReturnToMenuForError(void);
void __OSHotResetForError(void);
void __OSInitMemoryProtection(void);
void __OSInitIPCBuffer(void);
void IPCReInit(void);
s32 IPCCltReInit(void);
void DCStoreRange(void *address, u32 size);
void DCInvalidateRange(void *address, u32 size);
s32 DVDLowInit(void);
s32 DVDLowFinalize(void);
s32 DVDLowReadDiskID(DVDDiskID *diskId, DVDLowCallback done);
s32 DVDLowClosePartition(DVDLowCallback done);
s32 DVDLowUnencryptedRead(void *buffer, u32 length, u32 offset, DVDLowCallback done);
s32 DVDLowOpenPartition(u32 offset, const void *ticket, u32 certBytes, const u8 *certs, ESTitleMeta *tmd, DVDLowCallback done);
s32 DVDLowOpenPartitionWithTmdAndTicketView(u32 offset, const ESTicketView *ticketView, u32 tmdBytes, const ESTitleMeta *tmd, u32 certBytes, const u8 *certs, DVDLowCallback done);
void callback(u32 intType);

/* called __OSLaunchNextFirmware in the known source */
void OSExec_OpenGamePartition(void) {
    u8 i;
    s32 rc = -1;
    u32 ticketCnt = 1;
    ESTicketView *t, *t2;
    ESSysVersion version = 0x0000000100000003;
    u32 simGddr3Size;
    u32 gddrProtAddr;

    DVDGameTOC* gameToc;
    DVDPartitionInfo* partInfo;
    DVDPartitionInfo* bootGameInfo;
    ESTitleMeta* tmd;
    u32 numTmdBytes = 0;
    DVDPartitionInfo* partInfoPtr;

    gameToc = (DVDGameTOC*)OSAllocFromMEM1ArenaLo(OSRoundUp32B(sizeof(DVDGameTOC)), 32);
    partInfo = (DVDPartitionInfo*)OSAllocFromMEM1ArenaLo(OSRoundUp32B(sizeof(DVDPartitionInfo) * 256), 32);
    tmd = (ESTitleMeta*)OSAllocFromMEM1ArenaLo(OSRoundUp32B(sizeof(ESTitleMeta)), 64);
    t2 = (ESTicketView*)OSAllocFromMEM1ArenaLo(OSRoundUp32B(sizeof(ESTicketView)), 32);

    if (__OSNextPartitionType == __OSLaunchPartitionType && *(u32*)OSPhysicalToCached(0x3198)) {
        rc = ESP_InitLib();
        if (rc == 0) {
            rc = ESP_DiGetTicketView(0, t2);
        }
        if (rc == 0) {
            rc = ESP_DiGetTmd(0, &numTmdBytes);
        }
        if (rc == 0) {
            rc = ESP_DiGetTmd(tmd, &numTmdBytes);
        }
        ESP_CloseLib();

        if (OSPlayTimeIsLimited()) {
            __OSPlayTimeType type = OSPLAYTIME_PERMANENT;
            u32 remain = 0xffffffff;

            __OSGetPlayTime(t2, &type, &remain);

            if (remain == 0) {
                __OSWriteExpiredFlag();
                __OSReturnToMenuForError();
            }
        }
    }

    if (rc == 0) {
        bootGameInfo = partInfo;
        bootGameInfo->type = *((u32*)OSPhysicalToCached(0x3194));
        bootGameInfo->gamePartition = (DVDGamePartition*)*((u32*)OSPhysicalToCached(0x3198));
    } else {
        DVDLowIntType = 0;
        DVDLowClosePartition(callback);

        while (!DVDLowIntType) {
        }

        if (DVDLowIntType != 1) {
            OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x395);
            __OSReturnToMenuForError();
        }

        DVDLowIntType = 0;
        DVDLowUnencryptedRead(gameToc, OSRoundUp32B(sizeof(DVDGameTOC)), 0x40000 >> 2, callback);

        while (!DVDLowIntType) {
        }

        if (DVDLowIntType != 1) {
            OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x39F);
            __OSReturnToMenuForError();
        }

        DVDLowIntType = 0;
        DVDLowUnencryptedRead(partInfo, OSRoundUp32B(sizeof(DVDPartitionInfo) * 256), (u32)gameToc->partitionInfos, callback);

        while (!DVDLowIntType) {
        }

        if (DVDLowIntType != 1) {
            OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x3AB);
            __OSReturnToMenuForError();
        }

        bootGameInfo = 0;
        partInfoPtr = partInfo;
        for (i = 0; i < gameToc->numGamePartitions; i++) {
            if (partInfoPtr->type == __OSNextPartitionType) {
                bootGameInfo = partInfoPtr;
            }

            partInfoPtr++;
        }

        if (!bootGameInfo) {
            gameToc++;
            partInfoPtr = partInfo + 4;
            for (i = 0; i < gameToc->numGamePartitions; i++) {
                if (partInfoPtr->type == __OSNextPartitionType) {
                    bootGameInfo = partInfoPtr;
                }

                partInfoPtr++;
            }
        }

        if (!bootGameInfo) {
            OSReport("\nOSExec(): The specified game doesn't exist in the disc\n");
            __OSReturnToMenuForError();
        }

        *((u32*)OSPhysicalToCached(0x3194)) = bootGameInfo->type;
        *((u32*)OSPhysicalToCached(0x3198)) = (u32)bootGameInfo->gamePartition;

        DVDLowIntType = 0;
        if (__OSLockedFlag == 0x80) {
            DVDLowOpenPartitionWithTmdAndTicketView((u32)bootGameInfo->gamePartition, t2, numTmdBytes, tmd, 0, 0, callback);
        } else {
            DVDLowOpenPartition((u32)bootGameInfo->gamePartition, 0, 0, 0, tmd, callback);
        }

        while (!DVDLowIntType) {
        }

        if (DVDLowIntType != 1) {
            OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x3E8);
            __OSReturnToMenuForError();
        }

        DVDLowIntType = 0;
        DVDLowClosePartition(callback);

        while (!DVDLowIntType) {
        }

        if (DVDLowIntType != 1) {
            OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x3F2);
            __OSReturnToMenuForError();
        }
    }

    version = tmd->head.sysVersion;

    rc = ESP_InitLib();
    if (rc != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 0x3FD);
        __OSHotResetForError();
    }

    rc = ESP_GetTicketViews(version, 0, &ticketCnt);
    if (ticketCnt != 1 || rc != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 0x406);
        __OSHotResetForError();
    }

    t = (ESTicketView*)OSAllocFromMEM1ArenaLo(OSRoundUp32B(sizeof(ESTicketView) * ticketCnt), 32);
    rc = ESP_GetTicketViews(version, t, &ticketCnt);
    if (rc != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 0x40F);
        __OSHotResetForError();
    }

    DVDLowFinalize();

    simGddr3Size = *(u32*)OSPhysicalToCached(0x311C);
    gddrProtAddr = *(u32*)OSPhysicalToCached(0x3120);
    DCStoreRange(OSPhysicalToCached(0x3100), 0x100);

    rc = ESP_LaunchTitle(version, t);
    if (rc != 0) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", rc, 0x41F);
        __OSHotResetForError();
    }

    ESP_CloseLib();

    DCInvalidateRange(OSPhysicalToCached(0x3100), 0x100);

    if (simGddr3Size < *(u32*)OSPhysicalToCached(0x311C)) {
        *(u32*)OSPhysicalToCached(0x3120) = simGddr3Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3120));
        *(u32*)OSPhysicalToCached(0x3128) = simGddr3Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3128));
        *(u32*)OSPhysicalToCached(0x3130) = simGddr3Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3130));
        *(u32*)OSPhysicalToCached(0x3134) = simGddr3Size - (*(u32*)OSPhysicalToCached(0x311C) - *(u32*)OSPhysicalToCached(0x3134));
        *(u32*)OSPhysicalToCached(0x311C) = simGddr3Size;
    }

    if (gddrProtAddr < *(u32*)OSPhysicalToCached(0x3120)) {
        __OSInitMemoryProtection();
    }

    __OSInitIPCBuffer();
    IPCReInit();
    IPCCltReInit();

    DVDLowInit();
    DVDLowIntType = 0;
    DVDLowReadDiskID(&id, callback);

    while (!DVDLowIntType) {
    }

    if (DVDLowIntType != 1) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x44B);
        __OSReturnToMenuForError();
    }

    DVDLowIntType = 0;
    if (__OSLockedFlag == 0x80) {
        DVDLowOpenPartitionWithTmdAndTicketView((u32)bootGameInfo->gamePartition, t2, numTmdBytes, tmd, 0, 0, callback);
    } else {
        DVDLowOpenPartition((u32)bootGameInfo->gamePartition, 0, 0, 0, tmd, callback);
    }

    while (!DVDLowIntType) {
    }

    if (DVDLowIntType != 1) {
        OSReport("\nOSExec(): Failed to exec %d in %d\n", DVDLowIntType, 0x462);
        __OSReturnToMenuForError();
    }
}
