extern KPADInside inside_kpads[];

/* Turns the pointer (infrared camera) on for one controller. It only sets the dpdEnabled option at +0x520;
 * KPADiSamplingCallback then changes the camera mode at the next sample. chan is the controller number. */
void KPADEnableDPD(s32 chan) {
    inside_kpads[chan].flags51E[2] = 1;
}
