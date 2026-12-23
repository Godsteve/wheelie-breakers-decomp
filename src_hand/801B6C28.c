extern KPADInside inside_kpads[];

/* Turns the pointer (infrared camera) off for one controller. It only clears the dpdEnabled option at +0x520;
 * KPADiSamplingCallback then changes the camera mode at the next sample. chan is the controller number. */
void KPADDisableDPD(s32 chan) {
    inside_kpads[chan].flags51E[2] = 0;
}
