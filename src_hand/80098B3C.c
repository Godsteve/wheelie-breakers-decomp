extern void *CRaceCameraRound_vtable[];
typedef struct CRaceCameraRound {
    void **vtable; /* 0x0 */
    u8 unk4[0x44];
    f32 mtx[3][4]; /* 0x48 */
    f32 distance; /* 0x78 */
    f32 angleX; /* 0x7C */
    f32 angleY; /* 0x80 */
    Vec3f offset; /* 0x84 */
} CRaceCameraRound;
void *CRaceCameraBase_ctor(void *self);
void CRaceCameraBase_Reset(void *self);
void Mtx34_ctor(void *mtx);

/* Constructor of the camera that can be turned around the racer (probably for debugging). It starts 10 units
 * away, without rotation. */
CRaceCameraRound *CRaceCameraRound_ctor(CRaceCameraRound *self) {
    Vec3f offset;

    CRaceCameraBase_ctor(self);
    self->vtable = CRaceCameraRound_vtable;
    Mtx34_ctor(self->mtx);
    self->distance = 10.0f;
    self->angleX = 0.0f;
    self->angleY = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    self->offset.x = offset.x;
    self->offset.y = offset.y;
    self->offset.z = offset.z;
    CRaceCameraBase_Reset(self);
    return self;
}
