extern StoryVec3 lbl_802A6AA0;

/* Runs at program start and sets a constant offset vector of the Grand Prix menu. */
void GrandprixView_sinit(void) {
    lbl_802A6AA0.x = -20.0f;
    lbl_802A6AA0.y = 0.5f;
    lbl_802A6AA0.z = -10.0f;
}
