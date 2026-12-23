extern char lbl_802A6CF0[];
extern char lbl_802A6CFC[];
extern f32 lbl_803B4CE8;

/* Sets the start values of two vectors when the program starts. They are the distances of the NEW marks from
 * the setting rows (first vector) and from the music title (second vector). */
void __sinit_match_up_race_settings(void) {
    M2C_FIELD(lbl_802A6CF0, f32 *, 0) = -80.0f;
    M2C_FIELD(lbl_802A6CF0, f32 *, 4) = 0.0f;
    M2C_FIELD(lbl_802A6CF0, f32 *, 8) = -16.0f;
    M2C_FIELD(lbl_802A6CFC, f32 *, 0) = (f32) lbl_803B4CE8;
    M2C_FIELD(lbl_802A6CFC, f32 *, 4) = 0.0f;
    M2C_FIELD(lbl_802A6CFC, f32 *, 8) = 0.0f;
}
