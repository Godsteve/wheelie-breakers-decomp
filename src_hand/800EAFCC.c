u32 strlen(const char *text);

/* splits "key: value" and returns the start of the value */
char *COpening_ParseLine(char *line, char *key, char *value) {
    s32 length;
    s32 n;
    s32 inValue;
    char *valueStart;
    s32 i;
    length = strlen(line);
    valueStart = line;
    n = 0;

    inValue = 0;
    for (i = 0; i < length; i++) {
        if (inValue == 0) {
            if (line[i] == '\0') {
                key[n] = '\0';
                value[0] = '\0';
                break;
            } else if (line[i] == ':') {
                key[n] = '\0';
                valueStart = &line[i + 1];
                inValue = 1;
                n = 0;
            } else if (line[i] != ' ') {
                key[n] = line[i];
                n++;
            }
        } else {
            if (line[i] == '\0' || line[i] == '\n') {
                value[n] = '\0';
                line[i] = '\0';
                break;
            } else if (line[i] == ' ') {
                if (n != 0) {
                    value[n] = line[i];
                    n++;
                }
            } else {
                value[n] = line[i];
                n++;
            }
        }
    }
    if (inValue == 0) {
        key[n] = '\0';
    } else if (inValue == 1) {
        value[n] = '\0';
    }
    return valueStart;
}
