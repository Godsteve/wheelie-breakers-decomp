void Mtx34_ctor(Mtx34f *self);

/* Constructor of an effect. It starts at the origin with scale 1 and no rotation, and uses pos, scale and rot,
 * not a matrix. */
Effect *Effect_ctor(Effect *self, void *instance, void *textures, s32 textureCount) {
    Vec3f pos; Vec3f scale; Vec3f rot;

    Mtx34_ctor(&self->mtx);
    self->instance = instance;
    self->textures = textures;
    self->textureCount = textureCount;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    self->flags = 0;
    return self;
}
