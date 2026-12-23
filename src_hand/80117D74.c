extern Vec3f lbl_802A7D70;

/* Runs once at program start: sets the offset of the NEW mark in the Duel Runner design list to 20 pixels left
 * of the row. */
void __sinit_dwhell_edit(void) {
    lbl_802A7D70.x = -20.0f;
    lbl_802A7D70.y = 0.0f;
    lbl_802A7D70.z = 0.0f;
}
