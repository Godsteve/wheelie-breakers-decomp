/* Prepares one node of the box tree: finds its triangle strips and turns the box corners into a centre and half
 * sizes. */
void HitNode_Init(HitNode *self, HitBox *box, HitStrip *strips, HitVertex *vertices) {
    self->box = box;
    self->strips = &strips[box->firstStrip];
    self->vertices = vertices;
    self->center.x = 0.5f * (box->max.x + box->min.x);
    self->center.y = 0.5f * (box->max.y + box->min.y);
    self->center.z = 0.5f * (box->max.z + box->min.z);
    self->half.x = box->max.x - self->center.x;
    self->half.y = box->max.y - self->center.y;
    self->half.z = box->max.z - self->center.z;
}
