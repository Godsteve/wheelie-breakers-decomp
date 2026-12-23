extern Vec3f lbl_802A6C78;

/* Start-up code of this source file: fills a constant position offset (-80, 0, -16) used by the Duel Runner
 * tuning view. */
void __sinit_dwhell_tune_view(void) {
    lbl_802A6C78.x = -80.0f;
    lbl_802A6C78.y = 0.0f;
    lbl_802A6C78.z = -16.0f;
}
