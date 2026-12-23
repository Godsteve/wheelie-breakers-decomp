extern CLwGraphics *g_graphics;

/* Returns how far effects move on per frame: 100 at 60 frames per second, 200 at 30 and 300 at 20. This keeps
 * their speed the same. */
s32 EffectManager_GetTickStep(EffectManager *self) {
    s32 step = 100;

    if (g_graphics->halfRate) {
        step = 200;
    } else if (g_graphics->thirdRate) {
        step = 300;
    }
    return step;
}
