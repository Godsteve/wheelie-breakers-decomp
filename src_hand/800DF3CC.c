extern Vec3f lbl_802A6CC0;

/* Start-up code of this source file: fills a constant position offset (-80, 0, -28), used to place the NEW mark
 * of the test ride screen. */
void __sinit_test_riding(void) {
    lbl_802A6CC0.x = -80.0f;
    lbl_802A6CC0.y = 0.0f;
    lbl_802A6CC0.z = -28.0f;
}
