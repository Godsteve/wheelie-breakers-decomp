/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_linklist__801DCBB4.c: Erase__Q46nw4hbm2ut6detail12LinkListImplFQ56nw4hbm2ut6detail12LinkListImpl8Iterator. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_linklist.c, kept apart because its declarations differ from its neighbours'. */
/* 801DCBB4 size 0x48 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
/* The two links that every element of a list carries. */
struct LinkListNode {
    LinkListNode* mNext;
    LinkListNode* mPrev;
};

namespace detail {
/* Doubly linked ring. mNode is the anchor: it stands behind the last and before the first element. */
class LinkListImpl {
public:
    /* A position in the list. */
    class Iterator {
    public:
        explicit Iterator(LinkListNode* node) : mPointer(node) {}

        Iterator& operator++() {
            mPointer = mPointer->mNext;
            return *this;
        }

        LinkListNode* mPointer;
    };

    ~LinkListImpl();

    Iterator GetBeginIter() { return Iterator(mNode.mNext); }
    Iterator GetEndIter() { return Iterator(&mNode); }

    Iterator Erase(Iterator it);
    Iterator Erase(Iterator first, Iterator last);
    Iterator Erase(LinkListNode* node);
    void Clear();

    /* 0x0 */ u32 mSize;
    /* 0x4 */ LinkListNode mNode;
};

/* Takes one element out of the ring and returns the position behind it. */
inline LinkListImpl::Iterator LinkListImpl::Erase(LinkListNode* node) {
    LinkListNode* next = node->mNext;
    LinkListNode* prev = node->mPrev;

    next->mPrev = prev;
    prev->mNext = next;
    mSize--;

    /* the element no longer belongs to any list */
    node->mNext = NULL;
    node->mPrev = NULL;
    return Iterator(next);
}

/* Takes out all elements from first up to, but not including, last. */
inline LinkListImpl::Iterator LinkListImpl::Erase(Iterator first, Iterator last) {
    LinkListNode* node = first.mPointer;
    LinkListNode* end = last.mPointer;

    while (node != end) {
        /* read the link before it is cleared */
        LinkListNode* next = node->mNext;
        Erase(node);
        node = next;
    }
    return Iterator(end);
}

/* Takes out the element at a position and returns the position behind it. */
LinkListImpl::Iterator LinkListImpl::Erase(Iterator it) {
    Iterator next = it;
    ++next;
    return Erase(it, next);
}
} // namespace detail
} // namespace ut
} // namespace nw4hbm
