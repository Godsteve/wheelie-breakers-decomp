/* game/menu/menu_text_pane_set__800D3AF8.c: CTextPaneSet_CreateFromNode. Belongs to game/menu/menu_text_pane_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D3AF8 size 0x400 proven: counts child ResNodes, allocates 0x64 panes, reads each */
#include "wb/menu.h"

#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267BF0[]; /* the message for a pointer that is not aligned */
extern const char lbl_80267C18[]; /* "g3d_rescommon.h" */
extern const char lbl_803B1500[4]; /* "ref" */
extern const char lbl_803B1504[4]; /* "ref" */
typedef struct ResNodeData {
    u8 unk0[0x38];
    VEC3 translate;             /* 0x38 */
    u8 unk44[0x1C];
    s32 childOffset;            /* 0x60 relative to this node */
    s32 nextOffset;             /* 0x64 relative to this node */
} ResNodeData;
typedef ResNodeData *ResNode; /* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
extern const char lbl_803B11B0[8]; /* "ResNode" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);

/* the wrapper class only holds the pointer; its methods check it on every use */
static inline ResNodeData *ResNode_ref(ResNode *self, const char *method) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, method);
    }
    return *self;
}
static inline ResNodeData *ResNode_get(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1504);
    }
    return *self;
}
/* the node at an offset from another one; NULL for offset 0 */
static inline ResNode ResNode_FromOffset(ResNodeData *base, s32 offset) {
    ResNodeData *node;

    if (offset != 0) {
        node = (ResNodeData *)((u8 *)base + offset);
        if ((u32)node & 3) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
        }
    } else {
        node = NULL;
    }
    return node;
}
static inline ResNode ResNode_GetChild(ResNode *self) {
    ResNodeData *node = ResNode_get(self);
    return ResNode_FromOffset(node, node->childOffset);
}
static inline ResNode ResNode_GetNext(ResNode *self) {
    ResNodeData *node = ResNode_get(self);
    return ResNode_FromOffset(node, node->nextOffset);
}
extern void *gLayoutText;
void *operator_new_array(u32 size, s32 heap);
void operator_delete_array(void *array);
void *__construct_new_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void *memset(void *dst, s32 value, u32 size);
void *CTextPane_ctor(CTextPane *self);
void CTextPane_InitFromNode(const VEC3 *parentPos, CTextPane *self, ResNode *node);

/* deletes an array that was created with a head of 0x10 bytes and clears the pointer to it */
static inline void CTextPane_DeleteArray(CTextPane *&panes) {
    if (panes != NULL) {
        if (panes != NULL) {
            operator_delete_array((u8 *)panes - 0x10);
        }
        panes = NULL;
    }
}
static inline CTextPane *CTextPane_NewArray(u32 count) {
    return (CTextPane *)__construct_new_array(operator_new_array(count * sizeof(CTextPane) + 0x10, 1), (void *)CTextPane_ctor, NULL, sizeof(CTextPane), count);
}

/* Takes the place of a layout node and makes one text pane for each of its children. */
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node) {
    if (gLayoutText != NULL && *node != NULL) {
        if (self->panes != NULL) {
            CTextPane_DeleteArray(self->panes);
        }
        const VEC3 &translate = ResNode_ref(node, lbl_803B1500)->translate;
        self->pos.x = translate.x;
        self->pos.y = translate.y;
        self->pos.z = translate.z;

        ResNode child = ResNode_GetChild(node);
        if (child != NULL) {
            self->count++;
            while (ResNode_GetNext(&child) != NULL) {
                child = ResNode_GetNext(&child);
                self->count++;
            }
        }
        if (self->count != 0) {
            self->panes = CTextPane_NewArray(self->count);
            memset(self->panes, 0, self->count * sizeof(CTextPane));
            child = ResNode_GetChild(node);
            if (child != NULL) {
                CTextPane_InitFromNode((VEC3 *)&self->pos, self->panes, &child);
                for (s32 i = 1; ResNode_GetNext(&child) != NULL; i++) {
                    child = ResNode_GetNext(&child);
                    CTextPane_InitFromNode((VEC3 *)&self->pos, &self->panes[i], &child);
                }
            }
        }
    }
}
}
#pragma cplusplus reset
