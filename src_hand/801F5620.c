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
