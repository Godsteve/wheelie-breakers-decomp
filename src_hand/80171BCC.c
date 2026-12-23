s32 ENCiConvertStringUtf8ToUtf16(u16 *dst, s32 *dstSize, const u8 *src, s32 *srcSize, s32 breakType);

/* the public form: line ends are kept */
s32 ENCConvertStringUtf8ToUtf16(u16 *dst, s32 *dstSize, const u8 *src, s32 *srcSize) {
    return ENCiConvertStringUtf8ToUtf16(dst, dstSize, src, srcSize, 0);
}
