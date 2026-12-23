typedef struct CameraBase { u8 unk0[0xC]; Vec3f pos; Vec3f target; Vec3f up; } CameraBase;

/* Returns the position of the active camera. */
Vec3f RaceCamera_GetPos(RaceCamera *self) {
    return ((CameraBase *)self->current)->pos;
}
