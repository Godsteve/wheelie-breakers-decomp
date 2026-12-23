/* lib/sdk/rvl_enc_encunicode__80171BD4.c: ENCiConvertStringUtf8ToUtf16. Belongs to lib/sdk/rvl_enc_encunicode.c, kept apart because its declarations differ from its neighbours'. */
/* 80171BD4 size 0x314 proven: UTF-8 in, u16 out with surrogate pairs 0xD7C0 and 0xDC00 */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto,level=3 -use_lmw_stmw off */

enum { ENC_OK = 0, ENC_ERR_NO_BUF_LEFT = -1, ENC_ERR_INVALID_FORMAT = -4 };

s32 ENCiCheckParameters(s32 hasDst, s32 *dstSize, s32 *dstLimit, s32 *dstValid, s32 hasSrc, s32 *srcSize, s32 *srcLimit, s32 *srcLimited);
int ENCiCheckBreakType(unsigned int first, unsigned int second);
int ENCiWriteBreakType(void *dst, int width, s32 breakType, s32 dstValid);
u32 ENCiConvertUtf8To32(const u8 *src, int length);

/* writes one character as one or two UTF-16 units */
static void ENCiConvertUtf32To16(u16 *dst, int length, u32 c32) {
    if (length == 1) {
        *dst = c32;
    }
    if (length == 2) {
        dst[0] = 0xD7C0 + (c32 >> 10);
        dst[1] = 0xDC00 + (c32 & 0x3FF);
    }
}

/* breakType above 0: line ends are changed to that kind */
s32 ENCiConvertStringUtf8ToUtf16(u16 *dst, s32 *dstSize, const u8 *src, s32 *srcSize, s32 breakType) {
    s32 srcCnt = 0;
    s32 dstCnt = 0;
    s32 srcLimit = -1;
    s32 dstLimit = -1;
    s32 dstValid = 1;           /* 0: only count */
    s32 srcLimited = 1;         /* 0: src ends with a zero */
    s32 result;

    result = ENCiCheckParameters(dst != NULL, dstSize, &dstLimit, &dstValid, src != NULL, srcSize, &srcLimit, &srcLimited);
    if (result != ENC_OK) {
        return result;
    }

    if (srcLimit >= 3 && srcLimited) {
        if (src[0] == 0xEF && src[1] == 0xBB && src[2] == 0xBF) {       /* byte order mark */
            srcCnt += 3;
            src += 3;
        }
    }

    while (*src && (srcCnt < srcLimit || !srcLimited)) {
        u8 c = *src;

        if (dstCnt >= dstLimit && dstValid) {
            result = ENC_ERR_NO_BUF_LEFT;
            break;
        }

        if (breakType > 0) {
            int srcBreakLen = ENCiCheckBreakType(c, srcLimit - srcCnt > 1 || !srcLimited ? src[1] : 0);

            if (srcBreakLen > 0) {
                int dstBreakLen = ENCiWriteBreakType(dst, sizeof(*dst), breakType, dstValid);

                if (dstLimit - dstCnt < dstBreakLen && dstValid) {
                    result = ENC_ERR_NO_BUF_LEFT;
                    break;
                }
                src += srcBreakLen;
                srcCnt += srcBreakLen;
                dstCnt += dstBreakLen;
                if (dstValid) {
                    dst += dstBreakLen;
                }
                continue;
            }
        }

        if (c < 0x80) {
            if (dstValid) {
                *dst = c;
                dst++;
            }
            dstCnt++;
            src++;
            srcCnt++;
        } else {
            s32 srcCharLen = 0;
            s32 dstCharLen = 0;
            u32 c32;

            if ((u32)(c & 0xE0) == 0xC0) {
                srcCharLen = 2;
                dstCharLen = 1;
            } else if ((u32)(c & 0xF0) == 0xE0) {
                srcCharLen = 3;
                dstCharLen = 1;
            } else if ((u32)(c & 0xF8) == 0xF0) {
                srcCharLen = 4;
                dstCharLen = 2;
            } else {
                result = ENC_ERR_INVALID_FORMAT;
                break;
            }

            if (srcLimit - srcCnt < srcCharLen && srcLimited) {
                break;
            }

            c32 = ENCiConvertUtf8To32(src, srcCharLen);
            if (!c32) {
                result = ENC_ERR_INVALID_FORMAT;
                break;
            }

            if (dstValid) {
                if (dstLimit - dstCnt < dstCharLen) {
                    result = ENC_ERR_NO_BUF_LEFT;
                    break;
                }
                ENCiConvertUtf32To16(dst, dstCharLen, c32);
                dst += dstCharLen;
            }
            dstCnt += dstCharLen;
            src += srcCharLen;
            srcCnt += srcCharLen;
        }
    }

    if (srcSize) {
        *srcSize = srcCnt;
    }
    if (dstSize) {
        *dstSize = dstCnt;
    }
    return result;
}
