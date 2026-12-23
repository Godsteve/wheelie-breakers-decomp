/* lib/libs/revoex_mp_mp_util.c  0x801F5574-0x801F569C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void *MPiRemoveListData(void *arg0);

/* 801F5574 size 0xAC likely: list / memory helper by behaviour */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

void *NETMemSet(void *dst, s32 value, u32 size);

static inline void InsertListData(MPListNode *position, MPListNode *node) {
    MPListNode *next;

    if (position != NULL && node != NULL) {
        next = position->next;
        node->prev = position;
        node->next = next;
        node->list = position->list;
        position->next = node;
        next->prev = node;
    }
}

/* makes an empty ring and puts the nodes in it */
void MPiInitList(MPListNode *list, MPListNode *nodes, u32 count) {
    MPListNode *last;
    u32 i;

    if (list == NULL) {
        return;
    }
    NETMemSet(list, 0, sizeof(MPListNode));
    list->prev = list;
    list->next = list;
    list->list = list;
    if (nodes != NULL) {
        for (i = 0; i < count; i++) {
            last = list->prev;
            InsertListData(last, &nodes[i]);
        }
    }
}
#pragma pop

/* 801F5620 size 0x34 likely: list / memory helper by behaviour */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

/* Inserts a node in a linked list directly behind position. */
void MPiInsertListData(MPListNode *position, MPListNode *node) {
    MPListNode *next;

    if (position == NULL || node == NULL) {
        return;
    }
    next = position->next;
    node->prev = position;
    node->next = next;
    node->list = position->list;
    position->next = node;
    next->prev = node;
}

/* 801F5654 size 0x48 likely: list / memory helper by behaviour */
void *MPiRemoveListData(void *arg0) {
    void **temp_r4;
    void *temp_r5;

    if (arg0 == NULL) {
        return NULL;
    }
    if ((u32) arg0 == (u32) M2C_FIELD(arg0, u32 *, 8)) {
        return NULL;
    }
    temp_r4 = M2C_FIELD(arg0, void ***, 4);
    temp_r5 = M2C_FIELD(arg0, void **, 0);
    M2C_FIELD(arg0, void ***, 4) = NULL;
    M2C_FIELD(arg0, void **, 0) = NULL;
    M2C_FIELD(arg0, u32 *, 8) = 0U;
    *temp_r4 = temp_r5;
    M2C_FIELD(temp_r5, void ***, 4) = temp_r4;
    return arg0;
}
