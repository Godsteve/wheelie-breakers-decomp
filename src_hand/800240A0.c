/* Puts an effect into the list of 3D effects to draw this frame. When 512 are waiting, it is ignored. */
void EffectManager_AddDraw(EffectManager *self, Effect *effect) {
    if ((u32)self->drawCount < 512) {
        self->drawList[self->drawCount++] = effect;
    }
}
