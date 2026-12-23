/* wb-flags: -ipa file -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSPlayRecord.c */
typedef s64 OSTime;

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OSSecondsToTicks(seconds) ((seconds) * (OS_BUS_CLOCK / 4))

enum { NAND_RESULT_OK = 0, NAND_RESULT_BUSY = -3, NAND_RESULT_MAXFD = -10 };
#define NAND_MAX_PATH 64

typedef struct {
    u32 checkSum;
    u16 titleName[2][21];
    OSTime playStartTime;
    OSTime playTime;
    char gameCode[4];
    char companyCode[2];
    char res[18];
} OSPlayRecord;

typedef struct NANDFileInfo {
    s32 fileDescriptor;
    s32 origFd;
    char origPath[NAND_MAX_PATH];
    char tmpPath[NAND_MAX_PATH];
    u8 accType;
    u8 stage;
    u8 mark;
} NANDFileInfo;

typedef struct NANDCommandBlock {
    void* userData;
    void* callback;
    void* fileInfo;
    void* bytes;
    void* inodes;
    void* status;
    u32 ownerId;
    u16 groupId;
    u8 nextStage;
    u32 attr;
    u32 ownerAcc;
    u32 groupAcc;
    u32 othersAcc;
    u32 num;
    char absPath[NAND_MAX_PATH];
    u32* length;
    u32* pos;
    int state;
    void* copyBuf;
    u32 bufLength;
    u8* type;
    u32 uniqNo;
    u32 reqBlocks;
    u32 reqInodes;
    u32* answer;
    u32 homeBlocks;
    u32 homeInodes;
    u32 userBlocks;
    u32 userInodes;
    u32 workBlocks;
    u32 workInodes;
    const char** dir;
    s32 simpleFlag;
} NANDCommandBlock;

typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

extern s32 PlayRecordGet;
static OSPlayRecord PlayRecord __attribute__((aligned(32))) = {0};
static NANDFileInfo FileInfo;
static NANDCommandBlock Block;
extern s32 PlayRecordState;
static OSAlarm PlayRecordAlarm;
extern s32 PlayRecordError;
extern volatile s32 PlayRecordTerminate;
extern volatile s32 PlayRecordTerminated;
extern s32 PlayRecordRetry;
extern OSTime PlayRecordLastCloseTime;
extern s32 PlayRecordLastError;

void PlayRecordAlarmCallback(OSAlarm *alarm, OSContext *context);
void OSCreateAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, OSTime tick, void (*handler)(OSAlarm *alarm, OSContext *context));
OSTime OSGetTime(void);
s32 NANDOpenAsync(const char *path, NANDFileInfo *info, u8 access, NANDCallback callback, NANDCommandBlock *block);
s32 NANDReadAsync(NANDFileInfo *info, void *buffer, u32 length, NANDCallback callback, NANDCommandBlock *block);
s32 NANDWriteAsync(NANDFileInfo *info, const void *buffer, u32 length, NANDCallback callback, NANDCommandBlock *block);
s32 NANDSeekAsync(NANDFileInfo *info, s32 offset, s32 whence, NANDCallback callback, NANDCommandBlock *block);
s32 NANDCloseAsync(NANDFileInfo *info, NANDCallback callback, NANDCommandBlock *block);

static u32 RecordCheckSum(OSPlayRecord* record) {
    u32 *ptr, i, sum;
    ptr = (u32*)record->titleName;
    sum = 0;

    for (i = 0; i < (sizeof(PlayRecord) - 4) / 4; i++) {
        sum = sum + *ptr;
        ptr++;
    }

    return sum;
}

/* Keeps the play time record in play_rec.dat up to date. Every file operation calls this function when it is
 * done: the first part looks at the result and picks the next state, the second part starts the next operation. */
void PlayRecordCallback(s32 result, NANDCommandBlock* block) {
    s32 ret = 0;
    PlayRecordLastError = result;

    /* the record is being stopped */
    if (PlayRecordTerminate) {
        PlayRecordTerminated = 1;
        return;
    }

    if (!PlayRecordRetry) {
        switch (PlayRecordState) {
            case 0:
                PlayRecordState = 1;
                break;
            /* 1: file opened. If too many files are open, try again after a second */
            case 1:
                if (result == NAND_RESULT_MAXFD) {
                    PlayRecordRetry = 1;
                    OSCreateAlarm(&PlayRecordAlarm);
                    OSSetAlarm(&PlayRecordAlarm, (OSTime)1 * OSSecondsToTicks(1), PlayRecordAlarmCallback);
                    return;
                }
                else if (result == NAND_RESULT_OK) {
                    if (!PlayRecordGet) {
                        PlayRecordState = 2;
                    }
                    else {
                        PlayRecordState = 4;
                    }
                    break;
                }
                else {
                    PlayRecordError = 1;
                    PlayRecordState = 7;
                    return;
                }
            /* 2: old record read */
            case 2:
                if (result == sizeof(OSPlayRecord)) {
                    PlayRecordGet = 1;
                    PlayRecordLastCloseTime = PlayRecord.playTime;
                    PlayRecordState = 3;
                }
                else {
                    PlayRecordError = 1;
                    PlayRecordState = 6;
                }
                break;
            /* 3: file position set back to the start */
            case 3:
                if (result == 0) {
                    PlayRecordState = 4;
                }
                else {
                    PlayRecordError = 1;
                    PlayRecordState = 6;
                }
                break;
            /* 4: one minute has passed */
            case 4:
                PlayRecordState = 5;
                break;
            /* 5: record written. After five minutes the file is closed and opened again, so that the data is really stored */
            case 5:
                if (result == sizeof(OSPlayRecord)) {
                    if (OSGetTime() - PlayRecordLastCloseTime > (OSTime)300 * OSSecondsToTicks(1)) {
                        PlayRecordState = 6;
                    }
                    else {
                        PlayRecordState = 3;
                    }
                }
                else {
                    PlayRecordError = 1;
                    PlayRecordState = 6;
                }
                break;
            /* 6: file closed */
            case 6:
                if (PlayRecordError) {
                    PlayRecordState = 7;
                    return;
                }
                else {
                    if (result == NAND_RESULT_OK) {
                        PlayRecordLastCloseTime = PlayRecord.playTime;
                        PlayRecordState = 1;
                        break;
                    }
                    else {
                        PlayRecordState = 7;
                        PlayRecordError = 1;
                        return;
                    }
                }
            default:
                PlayRecordState = 7;
                PlayRecordError = 1;
                return;
        }
    }

    /* start the operation of the new state; state 7 means stopped */
    PlayRecordRetry = 0;

    switch (PlayRecordState) {
        case 1:
            ret = NANDOpenAsync("/title/00000001/00000002/data/play_rec.dat", &FileInfo, 3, PlayRecordCallback, &Block);
            break;
        case 2:
            ret = NANDReadAsync(&FileInfo, &PlayRecord, sizeof(OSPlayRecord), PlayRecordCallback, &Block);
            break;
        case 3:
            ret = NANDSeekAsync(&FileInfo, 0, 0, PlayRecordCallback, &Block);
            break;
        case 4:
            OSCreateAlarm(&PlayRecordAlarm);
            OSSetAlarm(&PlayRecordAlarm, (OSTime)60 * OSSecondsToTicks(1), PlayRecordAlarmCallback);
            break;
        case 5:
            PlayRecord.playTime = OSGetTime();
            PlayRecord.checkSum = RecordCheckSum(&PlayRecord);
            ret = NANDWriteAsync(&FileInfo, &PlayRecord, sizeof(OSPlayRecord), PlayRecordCallback, &Block);
            break;
        case 6:
            ret = NANDCloseAsync(&FileInfo, PlayRecordCallback, &Block);
            break;
    }

    if (ret != NAND_RESULT_OK) {
        /* the memory is busy: try the same operation again after a second */
        if (ret == NAND_RESULT_BUSY) {
            OSCreateAlarm(&PlayRecordAlarm);
            OSSetAlarm(&PlayRecordAlarm, (OSTime)1 * OSSecondsToTicks(1), PlayRecordAlarmCallback);
            PlayRecordRetry = 1;
        }
        else {
            PlayRecordError = 1;
            switch (PlayRecordState) {
                case 2:
                case 3:
                case 5:
                    PlayRecordState = 6;
                    ret = NANDCloseAsync(&FileInfo, PlayRecordCallback, &Block);

                    if (ret == NAND_RESULT_BUSY) {
                        PlayRecordRetry = 1;
                        OSCreateAlarm(&PlayRecordAlarm);
                        OSSetAlarm(&PlayRecordAlarm, 1 * OSSecondsToTicks(1), PlayRecordAlarmCallback);
                    }
                    break;
                default:
                    PlayRecordState = 7;
            }
        }
    }

    PlayRecordLastError = ret;
}
