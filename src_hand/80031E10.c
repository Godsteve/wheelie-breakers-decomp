typedef struct CameraBase { u8 unk0[0xC]; Vec3f pos; Vec3f target; Vec3f up; } CameraBase;

/* Returns the up direction of the active camera. */
Vec3f RaceCamera_GetUp(RaceCamera *self) {
    return ((CameraBase *)self->current)->up;
}
