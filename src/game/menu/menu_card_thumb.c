/* game/menu/menu_card_thumb.c  0x800D179C-0x800D1AAC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
CCardThumb *CCardThumb_ctor(CCardThumb *self);
CCardThumb *CCardThumb_dtor(CCardThumb *self, s32 flag);
void G3dResource_dtor(void *self, s32 flag);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(void *ptr);
extern s32 gCardThumbRefCount;
extern void *gCardThumbRes;
void *memset(void *dst, s32 value, u32 size);

/* 800D179C size 0x60 proven: zeroes 0x30 object, card id -1 */
/* Constructor of a card picture: no model, no card (id -1), position 0. */
CCardThumb *CCardThumb_ctor(CCardThumb *self) {
    self->model = NULL;
    self->cardId = -1;
    self->unk1E = 0;
    memset(&self->pos, 0, sizeof(Vec3f));
    memset(self->anims, 0, sizeof(self->anims));
    return self;
}

/* 800D17FC size 0xC4 proven: frees model, 4 anims, refcounted shared archive */
/* Destructor of a card picture. All card pictures share one archive; it is freed when the last picture goes.
 * flag > 0 also frees the object itself. */
CCardThumb *CCardThumb_dtor(CCardThumb *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        for (i = 0; i < 4; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        /* last user of the shared archive */
        if (--gCardThumbRefCount <= 0 && gCardThumbRes != NULL) {
            G3dResource_dtor(gCardThumbRes, 1);
            gCardThumbRes = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800D18C0 size 0x1EC proven: builds model e_cd_xx with texture card_xxxx from table lbl_8026F198 */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
typedef struct CardThumbNames {
    const char *model;
    const char *texture;
} CardThumbNames;
extern const CardThumbNames sCardThumbTable[126];
extern s32 gCardThumbRefCount;
extern void *gCardThumbRes;
extern void *gMenuData;
void *operator_new(u32 size, s32 heap);
void *memset(void *dst, s32 value, u32 size);
void *MenuData_GetFile(void *self, s32 index);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_GetResTexByName(void *self, const char *name);
void *Model_ctorResByName(void *self, void *res, const char *name);
void Model_BindTexture(void *self, void **texture);
void Model_SetZTest(void *self, s32 enable);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_Stop(void *self);
void Anm_SetRate(void *self, f32 rate);

static inline void *G3dResource_New(void *menuData) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, MenuData_GetFile(menuData, 0));
    }
    return res;
}

/* Creates the picture of a card. All pictures share one resource file, which is loaded with the first one. */
void CCardThumb_SetCard(CCardThumb *self, u8 card) {
    if (card < 126) {
        void *model;
        void *texture;
        s32 i;

        self->cardId = card;
        if (gCardThumbRefCount <= 0) {
            gCardThumbRes = G3dResource_New(gMenuData);
        }
        gCardThumbRefCount++;
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorResByName(model, gCardThumbRes, sCardThumbTable[card].model);
        }
        self->model = model;
        texture = NULL;
        texture = G3dResource_GetResTexByName(gCardThumbRes, sCardThumbTable[card].texture);
        Model_BindTexture(self->model, &texture);
        Model_SetZTest(self->model, 1);
        {
            const char *names[4] = {"e_cd_01", "e_cd_02", "e_cd_03", "e_cd_04"};
            s32 kinds[4] = {0, 0, 0, 0};

            for (i = 0; i < 4; i++) {
                const char *name = names[i];
                void *anm = operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, gCardThumbRes, self->model, kinds[i], name, 0);
                }
                self->anims[i] = anm;
                Anm_Stop(self->anims[i]);
                Anm_SetRate(self->anims[i], 0.0f);
            }
        }
        memset(&self->scale, 0, sizeof(self->scale));
        if (g_graphics->isWide) {
            self->scale.x = 0.75f;
            self->scale.y = self->scale.z = 1.0f;
        } else {
            self->scale.x = self->scale.y = self->scale.z = 1.0f;
        }
    }
}
#pragma pop
