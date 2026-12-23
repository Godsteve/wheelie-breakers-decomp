extern volatile u8 lbl_803B2808; /* 1 = driver started */
u8 Sdy_GetFileState(void);

/* Returns 1 when the sound driver can take orders: the file thread has finished its start and the main part is
 * ready. */
s32 Sdy_CheckReady(void) {
    return Sdy_GetFileState() != 0 ? lbl_803B2808 : 0;
}
