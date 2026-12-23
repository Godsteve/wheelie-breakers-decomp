/* Sets the place of the button help. */
void CButtonGuide_SetPos(CButtonGuide *self, const Vec3f *pos) {
    memcpy(&self->pos, pos, sizeof(Vec3f));
}
