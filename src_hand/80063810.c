typedef struct EngineListener {
    /* 0x00 */ u8 used;
    /* 0x04 */ RaceVec3 pos;
} EngineListener; /* size 0x10 */
typedef struct SoundManagerListeners {
    u8 unk0[0xDA4];
    /* 0xDA4 */ EngineListener listeners[4];
} SoundManagerListeners;

/* Stores the position of one engine sound listener and marks it as used. */
void SoundManager_SetEngineListenerPos(SoundManagerListeners *self, s32 listener, const RaceVec3 *pos) {
    self->listeners[listener].used = 1;
    self->listeners[listener].pos.x = pos->x;
    self->listeners[listener].pos.y = pos->y;
    self->listeners[listener].pos.z = pos->z;
}
