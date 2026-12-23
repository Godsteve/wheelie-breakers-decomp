u32 strlen(const char *str);

/* splits "key:value"; spaces are dropped from the key and from the start of the value */
void BikeParam_SplitLine(const char *line, char *key, char *value) {
    s32 length = strlen(line);
    s32 n = 0;
    s32 part = 0;
    s32 i;

    for (i = 0; i < length; i++, line++) {
        if (part == 0) {
            if (*line == '\0') {
                key[n] = '\0';
                value[0] = '\0';
                break;
            }
            if (*line == ':') {
                key[n] = '\0';
                part = 1;
                n = 0;
            } else if (*line != ' ') {
                key[n] = *line;
                n++;
            }
        } else {
            if (*line == '\0' || *line == '\n') {
                value[n] = '\0';
                break;
            }
            if (*line == ' ') {
                if (n != 0) {
                    value[n] = *line;
                    n++;
                }
            } else {
                value[n] = *line;
                n++;
            }
        }
    }
    if (part == 0) {
        key[n] = '\0';
    } else if (part == 1) {
        value[n] = '\0';
    }
}
