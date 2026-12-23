extern f32 Sdy_AuxLevels[3];

/* Returns the stored send level of one effect channel (0 to 2). */
f32 Sdy_GetAuxLevel(s32 bus) {
    return Sdy_AuxLevels[bus];
}
