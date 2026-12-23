void CRaceCameraBack_SetEyeOffset(s32 camera);

/* Passes a new eye offset to the back camera, if there is one. A pointer to the offset and the number of the
 * offset set are passed on in registers and are not visible here. */
void RaceCamera_SetBackEyeOffset(RaceCamera *self) {
    void *backCamera;

    backCamera = self->back;
    if (backCamera != NULL) {
        CRaceCameraBack_SetEyeOffset((s32) backCamera);
    }
}
