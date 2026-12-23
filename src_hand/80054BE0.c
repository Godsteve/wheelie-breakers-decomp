u32 strlen(const char *str);
s32 atoi(const char *str);

/* reads "r,g,b" into one of the three bike colours of the stage */
void Stage_ParseBikeColor(Stage *self, s32 colorNo, const char *text) {
    char number[128];
    s32 length = strlen(text) + 1;
    s32 n = 0;
    s32 component = 0;
    s32 i;

    for (i = 0; i < length; i++, text++) {
        if (*text == ',' || *text == '\0') {
            number[n] = '\0';
            self->bikeColor[colorNo][component] = atoi(number);
            n = 0;
            component++;
        } else {
            number[n] = *text;
            n++;
        }
    }
}
