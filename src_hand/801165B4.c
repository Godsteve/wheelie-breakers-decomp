extern Vec3f lbl_802A7D60;

/* Runs once at program start: sets the offset of the NEW mark in the character design list to 20 pixels left of
 * the row. */
void __sinit_player_edit(void) {
    lbl_802A7D60.x = -20.0f;
    lbl_802A7D60.y = 0.0f;
    lbl_802A7D60.z = 0.0f;
}
