extern f32 Sdy_AuxLevels[3];

/* Sets the send levels of the three effect channels to 0. */
void Sdy_InitAuxLevels(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Sdy_AuxLevels[i] = 0.0f;
    }
}
