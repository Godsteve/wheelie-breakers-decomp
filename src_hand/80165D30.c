/* wb-cc: GC/2.7 */
/* wb-flags: -inline on,deferred,auto -str readonly -sdata 8 -sdata2 0 -Cpp_exceptions off */

#define s32 long                /* s32 and u32 are long in the SDK */
#define u32 unsigned long

#define GDEV_BUF_SIZE 0x500

typedef struct CircleBuffer CircleBuffer;
extern CircleBuffer gRecvCB;
extern s32 lbl_803B2640;          /* gIsInitialized */

u32 CBGetBytesAvailableForRead(CircleBuffer *buffer);
int CircleBufferReadBytes(CircleBuffer *buffer, u8 *dst, u32 size);
int CircleBufferWriteBytes(CircleBuffer *buffer, const u8 *src, u32 size);
u32 DBQueryData(void);
int DBRead(void *dst, u32 size);

/* Reads size bytes from the PC over the link of the development console and waits until they are there. Returns
 * 0, or an error when the link is not open. */
int gdev_cc_read(u8 *data, int size) {
    u8 buff[GDEV_BUF_SIZE];
    u32 result = 0;
    s32 wanted;
    u32 available;

    if (!lbl_803B2640) {
        return -10001;
    }
    wanted = size;
    /* collect data in a ring buffer until there is enough */
    while (CBGetBytesAvailableForRead(&gRecvCB) < wanted) {
        result = 0;
        available = DBQueryData();
        if (available != 0) {
            result = DBRead(buff, wanted);
            if (result == 0) {
                CircleBufferWriteBytes(&gRecvCB, buff, available);
            }
        }
    }
    if (result == 0) {
        CircleBufferReadBytes(&gRecvCB, data, wanted);
    }
    return result;
}
