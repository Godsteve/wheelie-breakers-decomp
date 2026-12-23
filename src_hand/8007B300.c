/* Returns 1 when the file of the given font has been loaded. The four numbers are the places of the font files
 * in the font manager. */
s32 FontMgr_IsFontLoaded(void *self, s32 font) {
    switch (font) {
    case 0:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x43814)) != 0) {
            return 1;
        }
        break;
    case 3:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x43838)) != 0) {
            return 1;
        }
        break;
    case 1:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x4384C)) != 0) {
            return 1;
        }
        break;
    case 2:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x43860)) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}
