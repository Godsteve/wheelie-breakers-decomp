/* Reads a bike settings text line by line and stores every value. Lines that start with // are skipped. */
void BikeParam_Parse(BikeParam *self, const char *text, s32 size) {
    const char *pos = text;
    const char *end = pos + size;

    while (pos < end) {
        s32 isComment = 0;

        /* Comment line. */
        if (pos[0] == '/' && pos[1] == '/') {
            isComment = 1;
        }
        if (!isComment) {
            char key[256];
            char value[256];

            /* Split the line into key and value and store it. */
            BikeParam_SplitLine(pos, key, value);
            BikeParam_ParseLine(self, key, value);
        }
        /* Go on to the start of the next line. */
        while (pos < end) {
            s32 isNewline = 0;

            if (*pos == '\n') {
                isNewline = 1;
            }
            pos++;
            if (isNewline) {
                break;
            }
        }
    }
}
