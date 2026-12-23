/* Adds at most n characters of src to the end of dst and always writes an end mark. Returns dst. */
char *strncat(char *dst, const char *src, u32 n) {
    const u8 *p = (const u8 *)src - 1;
    u8 *q = (u8 *)dst - 1;

    /* find the end of dst */
    while (*++q) {
    }
    q--;
    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            q--;
            break;
        }
    }
    *++q = 0;
    return dst;
}
