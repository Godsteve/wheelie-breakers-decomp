extern Vec3f lbl_802A6CD0;

/* Start-up code of this source file: sets a constant position offset of the "write to Wii Remote" screen to
 * zero. */
void __sinit_wii_remote_save(void) {
    lbl_802A6CD0.x = 0.0f;
    lbl_802A6CD0.y = 0.0f;
    lbl_802A6CD0.z = 0.0f;
}
