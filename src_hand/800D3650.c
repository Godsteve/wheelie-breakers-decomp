extern Vec3f lbl_802A6C98;
extern Vec3f lbl_802A6CA4;

/* Start-up code of this source file: fills two constant position offsets for the deck view, for the Destiny
 * Draw mark (0, 3, 0) and the NEW mark on the buttons (-120, 2, 0). */
void __sinit_deck_view(void) {
    lbl_802A6C98.x = 0.0f;
    lbl_802A6C98.y = 3.0f;
    lbl_802A6C98.z = 0.0f;
    lbl_802A6CA4.x = -120.0f;
    lbl_802A6CA4.y = 2.0f;
    lbl_802A6CA4.z = 0.0f;
}
