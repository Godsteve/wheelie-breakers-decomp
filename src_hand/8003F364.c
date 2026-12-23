extern SceneManager *g_sceneManager;
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
void RaceCamera_UpdateFinal(RaceCamera *camera);
void RaceCamera_ApplyToLayers(RaceCamera *camera, SceneLayer *a, SceneLayer *b, SceneLayer *c, SceneLayer *d, SceneLayer *e);
void Racer_UpdateDisplay(Racer *racer);
void Shot_CalcEffect(void *shot);

/* Prepares the picture after the race logic: final camera step, cameras to their scene layers, then racers and
 * projectiles. */
void RaceManager_UpdateDisplay(RaceManager *self) {
    s32 j;
    s32 applyCameras;
    s32 i;

    applyCameras = 1;
    switch (self->state) {
    /* The intro states, the result and the tutorial messages set the camera themselves. */
    case 1:
    case 2:
    case 3:
    case 9:
    case 10:
    case 11:
        applyCameras = 0;
        break;
    /* In the race and in the pause the back camera is moved here. */
    case 6:
    case 7:
        for (i = 0; i < self->viewCount; i++) {
            RaceCamera_UpdateFinal(self->cameras[i]);
        }
        break;
    case 8:
        break;
    }
    if (applyCameras) {
        {
            s32 i;

            {
                s16 i;

                {
                    s32 i;

                    {
                        s32 i;

                        for (i = 0; i < self->viewCount; i++) {
                            /* Each view (split screen) has its own set of five layers. */
                            SceneLayer *mainLayer = SceneManager_GetLayer(g_sceneManager, i + 10);
                            SceneLayer *stageLayer = SceneManager_GetLayer(g_sceneManager, i + 6);
                            SceneLayer *skyLayer = SceneManager_GetLayer(g_sceneManager, i + 2);
                            SceneLayer *effectLayer = SceneManager_GetLayer(g_sceneManager, i + 20);
                            SceneLayer *lastLayer = SceneManager_GetLayer(g_sceneManager, i + 14);

                            if (self->unk114[0]) {
                                RaceCamera_ApplyToLayers(self->cameras[i], mainLayer, stageLayer, skyLayer, effectLayer, lastLayer);
                            }
                        }
                    }
                }
            }
        }
    }
    {
        s32 j;

        for (j = 0; j < self->racerCount; j++) {
            /* Racers. */
            Racer_UpdateDisplay(self->racers[j]);
        }
    }
    {
        s32 j;

        {
            s32 j;

            {
                s32 j;

                for (j = 0; j < 50; j++) {
                    /* The 50 places for projectiles. */
                    Shot_CalcEffect((u8 *)self->projectiles + j * 0x140);
                }
            }
        }
    }
}
