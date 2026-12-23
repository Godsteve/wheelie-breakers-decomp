extern Vec3f lbl_802A7D20;

/* Sets the distance between the message window and the controller number when the program starts. */
void __sinit_match_up_entry(void) {
    lbl_802A7D20.x = 0.0f;
    lbl_802A7D20.y = 0.0f;
    lbl_802A7D20.z = -180.0f;
}
