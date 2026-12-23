/* Calculates the checksum of a profile (the sum of its first 0x868 bytes) and stores it behind them. */
void Profile_SetChecksum(void *self, u8 *profile) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 0x868; i++) {
        sum += profile[i];
    }
    *(s32 *) &profile[0x868] = sum;
}
