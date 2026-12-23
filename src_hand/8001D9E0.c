void *GetFog__Q34nw4r3g3d7ScnRootFi(void *scnRoot, s32 fogId);

/* Returns a fog object for a layer. The layer number is first turned into a scene root: 6-9, 14-17 and
 * 20-23 have their own, every other number gives the fog of root 0. */
void *SceneManager_GetLayerFog(SceneManager *self, s32 layer, s32 fogId) {
    switch (layer) {
    case 6:
    case 7:
    case 8:
    case 9:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[1], fogId);
    case 20:
    case 21:
    case 22:
    case 23:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[5], fogId);
    case 14:
    case 15:
    case 16:
    case 17:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[8], fogId);
    default:
        return GetFog__Q34nw4r3g3d7ScnRootFi(self->scnRoots[0], fogId);
    }
}
