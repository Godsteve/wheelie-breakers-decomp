/* game/race2/story_script_chr__8009F618.c: CScriptChr_Draw. Belongs to game/race2/story_script_chr.c, kept apart because its declarations differ from its neighbours'. */
/* 8009F618 size 0x90 proven: CScriptChr vtable+10 */
#include "wb/race2.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 flags);
void *SceneManager_GetLayer(void *self, s32 layer);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *scaleVec);
extern void *g_sceneManager;
extern u8 sScriptDrawOffset[];

/* Draws the character if it is visible. sScriptDrawOffset is used as a scale: 0.75 in x on a wide screen. */
void CScriptChr_Draw(CScriptChr *self) {
    if (self->visible != 0) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, &self->pos);
        Mtx34_Scale(&mtx, (Vec3f *) sScriptDrawOffset);
        Model_DrawMtx(self->model, layer, &mtx, 0);
        Mtx34_dtor(&mtx, -1);
    }
}
