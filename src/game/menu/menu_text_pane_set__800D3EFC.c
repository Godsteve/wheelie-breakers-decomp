/* game/menu/menu_text_pane_set__800D3EFC.c: CTextPane_InitFromNode. Belongs to game/menu/menu_text_pane_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D3EFC size 0x200 tested: reads translate, scale and parses node name font_18_C_a | live: off: all texts of the shop lose their places */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;          /* offsets are relative to the node */
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ VEC3 scale;
    /* 0x2C */ VEC3 rotate;
    /* 0x38 */ VEC3 translate;
} ResNodeData;
typedef ResNodeData *ResNode;
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1500[4]; /* "ref" */
extern void *gLayoutText;
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
void LayoutText_ParseName(void *self, char *name, s32 *fontSize, s32 *align);

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1500);
    }
    return *self;
}
static inline void ResNode_GetTranslate(ResNode *self, VEC3 *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}
static inline const char *ResNode_GetName(ResNode *self) {
    ResNodeData *data = ResNode_ref(self);

    return data->toName != 0 ? (const char *)data + data->toName : NULL;
}
typedef struct TextPane {
    VEC3 pos;                       /* 0x00 */
    VEC3 scale;                     /* 0x0C */
    s32 align;                      /* 0x18: 0 left, 1 right, 2 centre */
    s32 fontSize;                   /* 0x1C */
    char name[0x40];                /* 0x20 */
    s32 nameLength;                 /* 0x60 */
} TextPane; /* size 0x64 */

/* Takes position, size and name of a text field from a node of a layout model. parentPos is the position of the pane set. */
void CTextPane_InitFromNode(const VEC3 *parentPos, TextPane *self, ResNode *node) {
    char layoutName[0x40];
    const char *name;

    {
        VEC3 pos;

        ResNode_GetTranslate(node, &pos);
        memcpy(&self->pos, &pos, sizeof(pos));
    }
    self->pos = *parentPos + self->pos;
    {
        VEC3 scale = ResNode_ref(node)->scale;

        memcpy(&self->scale, &scale, sizeof(scale));
    }
    name = ResNode_GetName(node);
    memset(layoutName, 0, sizeof(layoutName));
    memcpy(layoutName, name, sizeof(layoutName));
    memset(self->name, 0, sizeof(self->name));
    memcpy(self->name, name, sizeof(self->name));
    self->nameLength = 0;
    if (name != NULL) {
        for (;;) {
            if (self->name[self->nameLength] == 0) {
                break;
            }
            self->nameLength++;
        }
        LayoutText_ParseName(gLayoutText, layoutName, &self->fontSize, &self->align);
    }
}
}
#pragma cplusplus reset
