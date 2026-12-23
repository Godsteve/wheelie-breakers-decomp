/* Changes the 8 child numbers from the file into pointers. A negative number means there is no child. */
void HitNode_LinkChildren(HitNode *self, HitNode *nodes) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (self->box->child[i] >= 0) {
            self->child[i] = &nodes[self->box->child[i]];
        } else {
            self->child[i] = NULL;
        }
    }
}
