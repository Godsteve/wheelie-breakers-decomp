/* Puts an effect into the list of 2D effects to draw this frame. When 16 are waiting, it is ignored. */
void EffectManager_AddDraw2D(EffectManager *self, Effect *effect) {
    if ((u32)self->drawCount2D < 16) {
        self->drawList2D[self->drawCount2D++] = effect;
    }
}
