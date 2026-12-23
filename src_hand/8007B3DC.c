u32 strlen(const char *str);
char *strstr(const char *str, const char *pattern);
void *memmove(void *dst, const void *src, u32 size);

/* Replaces every "from" in str by "to", inside the same buffer. The buffer must be large enough, as the text
 * can grow. */
char *String_ReplaceAll(void *self, char *str, const char *from, const char *to) {
    char *found;
    char *tail;
    char *end;
    s32 fromLength;
    s32 toLength = strlen(to);
    s32 growth;
    char *pos;

    fromLength = strlen(from);
    growth = toLength - fromLength;
    pos = str;
    strlen(str);
    while ((found = strstr(pos, from)) != NULL) {
        tail = found + fromLength;
        end = tail + strlen(tail);
        /* Go on searching after the inserted text. */
        pos = tail + growth;
        /* Move the rest including the final zero, then put the new text into the gap. */
        memmove(pos, tail, end - tail + 1);
        memmove(found, to, toLength);
    }
    return str;
}
