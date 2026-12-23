/* Returns 1 when the checksum of a profile is right. */
s32 Profile_CheckChecksum(void *self, u8 *profile) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 0x868; i++) {
        sum += profile[i];
    }
    return *(s32 *) &profile[0x868] == sum;
}
