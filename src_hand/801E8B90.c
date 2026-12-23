extern s32 lbl_802A21D8[]; /* output lines for each sound id category */

/* Returns the table of output lines, one entry for each id category: bit 0 is the television, the higher bits
 * are the speakers of the Wii Remotes. */
s32 *Sdy_GetOutputLineTable(void) {
    return lbl_802A21D8;
}
