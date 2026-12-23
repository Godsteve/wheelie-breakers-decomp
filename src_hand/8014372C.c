extern u16 __AXAuxBVolume;

/* Returns the volume of the second effect bus (AUX B) in the final mix. */
u16 AXGetAuxBReturnVolume(void) {
    return __AXAuxBVolume;
}
