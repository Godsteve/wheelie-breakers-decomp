u32 strlen(const char *s);

/* splits "key: value"; spaces are dropped from the key and before the value */
void AIDifficulty_ParseLine(const char *line, char *key, char *value) {
    s32 length = strlen(line);
    s32 count = 0;
    s32 isValue = 0;
    s32 i;

    for (i = 0; i < length; i++) {
        if (isValue == 0) {
            if (line[i] == '\0') {
                key[count] = '\0';
                value[0] = '\0';
                break;
            }
            if (line[i] == ':') {
                key[count] = '\0';
                isValue = 1;
                count = 0;
            } else if (line[i] != '\r' && line[i] != ' ') {
                key[count++] = line[i];
            }
        } else {
            if (line[i] == '\0' || line[i] == '\n') {
                value[count] = '\0';
                break;
            }
            if (line[i] == ' ') {
                if (count != 0) {
                    value[count++] = line[i];
                }
            } else if (line[i] != '\r') {
                value[count++] = line[i];
            }
        }
    }
    if (isValue == 0) {
        key[count] = '\0';
    } else if (isValue == 1) {
        value[count] = '\0';
    }
}
