/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_linklist.c  0x801DCBFC-0x801DCC28. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801DCBFC size 0x2C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

struct LinkListNode {
    /* 0x0 */ LinkListNode *mNext;
    /* 0x4 */ LinkListNode *mPrev;
};
struct LinkListImpl {
    struct Iterator {
        Iterator(LinkListNode *node) : mPointer(node) {}
        LinkListNode *mPointer;
    };
    /* 0x0 */ u32 mSize;
    /* 0x4 */ LinkListNode mNode;
};

/* Inserts node p in front of the place it in a double-linked list and adds 1 to the size. Returns the place of
 * the new node. */
extern "C" LinkListImpl::Iterator Insert__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8IteratorPQ36nw4hbm2ut12LinkListNode(LinkListImpl *self, LinkListImpl::Iterator it, LinkListNode *p) {
    LinkListNode *next = it.mPointer;
    LinkListNode *prev = next->mPrev;

    p->mNext = next;
    p->mPrev = prev;
    next->mPrev = p;
    prev->mNext = p;
    self->mSize++;
    return p;
}

#pragma cplusplus reset
#pragma pop
