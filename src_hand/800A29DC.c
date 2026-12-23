void *memcpy(void *dst, const void *src, u32 size);

/* Moves a script object: copies the new position over the stored one.
   The position sits right behind the first three words of the object. */
void CScriptObjBase_SetPos(CScriptObjBase *self, const StoryVec3 *pos) {
    memcpy(&self->pos, pos, sizeof(StoryVec3));
}
