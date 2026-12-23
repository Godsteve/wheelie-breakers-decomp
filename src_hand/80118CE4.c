/* Sets the size of the button help: 3/4 as wide in widescreen, else normal. */
void CButtonGuide_SetWide(CButtonGuide *self, s32 isWide) {
    memset(&self->scale, 0, sizeof(Vec3f));
    if (isWide) {
        f32 width = 0.75f;
        self->scale.z = 1.0f;
        self->scale.x = width;
        self->scale.y = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
}
