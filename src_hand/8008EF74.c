extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void RaceResultHud_DrawMenu(RaceResultHud *self, void *layer);
void RaceResultHud_DrawRanking(RaceResultHud *self, void *layer);
void RaceResultHud_DrawReward(RaceResultHud *self, void *layer);

/* Draws the page of the result screen that fits the state: 1 to 9 ranking, 10 and 11 reward list, 12 to 14 the
 * buttons. */
void RaceResultHud_Draw(RaceResultHud *self) {
    if (self->visible != 0) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);

        switch (self->state) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
            RaceResultHud_DrawRanking(self, layer);
            break;
        case 10: case 11:
            RaceResultHud_DrawReward(self, layer);
            break;
        case 12: case 13: case 14:
            RaceResultHud_DrawMenu(self, layer);
            break;
        }
    }
}
