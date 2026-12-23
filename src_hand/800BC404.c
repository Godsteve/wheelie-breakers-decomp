/* Sets the place where the display over the monster is drawn. */
void RaceMonsterHud_SetPos(RaceMonsterHud *self, StoryVec3 *pos) {
    f32 x, y, z;

    z = pos->z;
    y = pos->y;
    x = pos->x;
    self->pos.y = y;
    self->pos.x = x;
    self->pos.z = z;
}
