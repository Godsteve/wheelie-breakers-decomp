extern s32 __AI_init_flag;

/* Tells whether the audio interface was started. */
s32 AICheckInit(void) {
    return __AI_init_flag;
}
