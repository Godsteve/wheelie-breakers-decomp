f64 ceil(f64 x);

/* Returns how many blocks of the Wii memory the save needs for dataSize bytes plus the banner, rounded up. */
s32 SaveDataManager_CalcBlocks(SaveDataManager *self, s32 dataSize) {
    /* One block is 128 KB. */
    f32 blockSize = 131072.0f;
    /* Size of banner.bin (0xF0A0 bytes). */
    f32 bannerSize = 61600.0f;

    return (f32)ceil((dataSize + bannerSize) / blockSize);
}
