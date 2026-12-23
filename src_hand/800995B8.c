/* Stores centre and radius of the monster for the action. */
void MonsterAction_SetCenter(MonsterAction *self, Vec3f target, f32 radius) {
    f32 z;
    f32 y;
    f32 x;

    x = target.x;
    y = target.y;
    z = target.z;
    self->unk4C.x = x;
    self->unk4C.y = y;
    self->unk4C.z = z;
    self->unk58 = radius;
}
