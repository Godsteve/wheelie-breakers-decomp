/* game/race2/menu_title_task__80089E8C.c: TitleDisp_Draw. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80089E8C size 0x98 proven: draws title */
#include "wb/race2.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
typedef struct TitleDispPart {
    void *model; /* 0x0 */
    u8 unk4[8];
    Vec3f pos; /* 0xC */
} TitleDispPart;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *scaleVec);
extern void *g_graphics;

/* Draws the title picture. On a wide screen it is 25% narrower, because the picture is stretched later. */
void TitleDisp_Draw(TitleDispPart *self, void *layer) {
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    if (M2C_FIELD(g_graphics, u8 *, 0x18) != 0) {
        Vec3f scale;
        scale.x = 0.75f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        Mtx34_Scale(&mtx, &scale);
    }
    Model_DrawMtx(self->model, layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}
