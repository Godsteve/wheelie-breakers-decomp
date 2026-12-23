extern s32 lbl_803B2118;   /* the asynchronous read of the disc is done */

/* Marks the running request of OSExec as finished. */
void OSExec_Callback(void) {
    lbl_803B2118 = 1;
}
