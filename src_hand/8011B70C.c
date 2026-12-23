/* Sets the size of the NEW mark: 3/4 as wide in widescreen, else normal. */
void CNewMark_SetWide(CNewMark *self, s32 isWide) {
    Vec3f *scale = &self->scale;

    if (isWide) {
        f32 width = 0.75f;
        scale->z = 1.0f;
        scale->x = width;
        scale->y = 1.0f;
    } else {
        scale->x = scale->y = scale->z = 1.0f;
    }
}
