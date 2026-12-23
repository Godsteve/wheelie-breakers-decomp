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
