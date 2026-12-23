/* lib/sdk/rvl_enc_encunicode.c  0x80171BCC-0x80171BD4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 ENCConvertStringUtf8ToUtf16(u16 *dst, s32 *dstSize, const u8 *src, s32 *srcSize);
s32 ENCiConvertStringUtf8ToUtf16(u16 *dst, s32 *dstSize, const u8 *src, s32 *srcSize, s32 breakType);

/* 80171BCC size 0x8 likely: convert call with break type 0; BOM EF BB BF in, u16 out */
/* the public form: line ends are kept */
s32 ENCConvertStringUtf8ToUtf16(u16 *dst, s32 *dstSize, const u8 *src, s32 *srcSize) {
    return ENCiConvertStringUtf8ToUtf16(dst, dstSize, src, srcSize, 0);
}
