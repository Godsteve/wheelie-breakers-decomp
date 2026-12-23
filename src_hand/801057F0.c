/* Destructor of the race status display for three or four views: frees four panels and rank pictures, the frame
 * picture, their animations and the resource. Frees the object too if destroy is above 0. */
void *RacerStatusHud4P_dtor(RacerStatusHud4P *self, s32 destroy) {
    RacerStatusHud4P *entry;
    RacerStatusHud4P *entry2;
    RacerStatusHud4P *entry3;
    s32 n;
    s32 n2;
    s32 n3;
    void *panel;
    void *rankModel;
    void *frame;
    void *panelAnim;
    void *rankAnim;
    void *resource;

    if (self != NULL) {
        /* the pointer moves on by 4 bytes per round, so index 0 always means the next array entry */
        entry = self;
        n = 0;
        do {
            panel = entry->panelModels[0];
            if (panel != NULL) {
                Model_dtor(panel, 1);
                entry->panelModels[0] = NULL;
            }
            rankModel = entry->rankModels[0];
            if (rankModel != NULL) {
                Model_dtor(rankModel, 1);
                entry->rankModels[0] = NULL;
            }
            n += 1;
            entry = (RacerStatusHud4P *)((s8 *)entry + 4);
        } while (n < 4);
        /* picture that is shared by all panels */
        frame = self->frameModel;
        if (frame != NULL) {
            Model_dtor(frame, 1);
            self->frameModel = NULL;
        }
        /* panel animations */
        entry2 = self;
        n2 = 0;
        do {
            panelAnim = entry2->panelAnims[0];
            if (panelAnim != NULL) {
                Anm_dtor(panelAnim, 1);
                entry2->panelAnims[0] = NULL;
            }
            n2 += 1;
            entry2 = (RacerStatusHud4P *)((s8 *)entry2 + 4);
        } while (n2 < 4);
        /* rank animations */
        entry3 = self;
        n3 = 0;
        do {
            rankAnim = entry3->rankAnims[0];
            if (rankAnim != NULL) {
                Anm_dtor(rankAnim, 1);
                entry3->rankAnims[0] = NULL;
            }
            n3 += 1;
            entry3 = (RacerStatusHud4P *)((s8 *)entry3 + 4);
        } while (n3 < 4);
        /* resource with the animations */
        resource = self->res;
        if (resource != NULL) {
            G3dResource_dtor((s32 *) resource, 1);
            self->res = NULL;
        }
        if (destroy > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
