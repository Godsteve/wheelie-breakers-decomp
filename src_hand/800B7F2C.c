extern StoryVec3 lbl_802A6A30;

/* Runs at program start and sets the offset between a button and its NEW mark. The vector is used by the
 * tune-up menu, not by the story menu. */
void TuneUpView_sinit(void) {
    lbl_802A6A30.x = -140.0f;
    lbl_802A6A30.y = 0.0f;
    lbl_802A6A30.z = 0.0f;
}
