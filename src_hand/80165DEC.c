enum { GDEV_ERROR_ALREADY_OPEN = -10005 };

extern s32 lbl_803B2640;   /* the connection is open */

/* Opens the link to the PC of the development console. Returns an error when it is open already. */
int gdev_cc_open(void) {
    if (lbl_803B2640) {
        return GDEV_ERROR_ALREADY_OPEN;
    }
    lbl_803B2640 = 1;
    return 0;
}
