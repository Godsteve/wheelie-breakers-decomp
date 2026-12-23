void Anm_LoadName(Anm *self, void *model, const char *kind, s32 name);

/* Constructor of an animation that opens its own resource from resData and looks the animation up by name. The
 * resource is deleted together with the animation. kind: 0 joints, 1 visibility, 2 colours, 3 texture patterns,
 * 4 texture movement. */
Anm *Anm_ctorOwnName(Anm *self, s32 resData, void *model, s32 kind, s32 name, s32 attach) {
    self->res = NULL;
    self->anmObj[0] = NULL;
    self->anmObj[1] = NULL;
    self->anmObj[2] = NULL;
    self->anmObj[3] = NULL;
    self->anmObj[4] = NULL;
    self->kind = kind;
    {
        /* 4 is the size of the resource object. */
        void *res = (void *) operator_new(4, 0);
        if (res != NULL) {
            res = (void *) G3dResource_ctor(res, resData);
        }
        self->res = res;
        if (G3dResource_IsValid(res) != 0) {
            Anm_LoadName(self, model, name, attach);
        }
    }
    /* Remember that the resource belongs to this object. */
    self->ownsRes = 1;
    return self;
}
