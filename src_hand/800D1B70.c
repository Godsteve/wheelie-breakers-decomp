void Model_SetAnim(void *model, void *animObj);
void *Anm_GetObj(void *anim);

/* Chooses the size of the card picture by playing one of four animations: 0 and 1 small, 2 medium, 3 large.
 * Size 4 and above are ignored. */
void CCardThumb_SetSize(CCardThumb *self, u32 size) {
    if (size < 5 && size != 4) {
        Model_SetAnim(self->model, Anm_GetObj(self->anims[(u8)size]));
    }
}
