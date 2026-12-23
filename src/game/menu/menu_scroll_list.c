/* game/menu/menu_scroll_list.c  0x800D368C-0x800D3984. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CScrollList_Down(CScrollList *self);
s16 CScrollList_GetCursorIndex(CScrollList *self);
s32 CScrollList_GetCursorItem(CScrollList *self);
s32 CScrollList_NextVisible(CScrollList *self);
void CScrollList_Set(CScrollList *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void CScrollList_SetCursor(CScrollList *self, s16 arg1, s16 arg2);
void CScrollList_Up(CScrollList *self);
CScrollList *CScrollList_ctor(CScrollList *self);
s32 CScrollList_dtor(CScrollList *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800D368C size 0x24 proven: clears top, iter, cursor */
CScrollList *CScrollList_ctor(CScrollList *self) {
    self->top = 0;
    self->iter = 0;
    self->cursor = 0;
    self->items = NULL;
    self->count = 0;
    self->emptyValue = 0xFF;
    return self;
}

/* 800D36B0 size 0x40 proven: delete only */
s32 CScrollList_dtor(CScrollList *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 800D36F0 size 0x48 proven: array, count, visible rows */
void CScrollList_Set(CScrollList *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->top = 0;
    self->iter = 0;
    self->cursor = 0;
    self->items = NULL;
    self->count = 0;
    self->emptyValue = 0xFF;
    if (arg1 != 0) {
        self->items = (void *) arg1;
        self->count = arg2;
        self->visible = arg3;
        if (arg2 < arg3) {
            self->visible = arg2;
        }
        self->emptyValue = arg4;
    }
}

/* 800D3738 size 0x68 proven: cursor/top advance with wrap */
/* Moves the cursor of a scrolling list one line down. At the last visible row the list scrolls instead, and
 * after the last item it starts again at the top. */
void CScrollList_Down(CScrollList *self) {
    if (self->count == 0) {
        return;
    }
    if (self->visible == 0) {
        return;
    }
    /* below the last visible row: scroll */
    if (++self->cursor >= self->visible) {
        self->cursor = self->visible - 1;
        self->top++;
        /* past the last item: back to the first */
        if (self->top + self->cursor >= self->count) {
            self->cursor = 0;
            self->top = 0;
        }
    }
}

/* 800D37A0 size 0x8C proven: cursor/top back with wrap */
/* Moves the cursor of a scrolling list one line up. At the first visible row the list scrolls instead, and
 * before the first item it jumps to the end. */
void CScrollList_Up(CScrollList *self) {
    if (self->count == 0) {
        return;
    }
    if (self->visible == 0) {
        return;
    }
    if (--self->cursor < 0) {
        /* everything fits on the screen: jump to the last row */
        if (self->count <= self->visible) {
            self->cursor = self->visible - 1;
        } else {
            self->cursor = 0;
        }
        /* above the first item: show the end of the list, cursor on the last row */
        if (--self->top < 0) {
            self->top = self->count - self->visible;
            if (self->top < 0) {
                self->top = 0;
            }
            self->cursor = self->visible - 1;
        }
    }
}

/* 800D382C size 0x64 proven: iterator +2 over visible rows, -1 at end */
/* Returns the next visible item of the list and moves the reading position on, or -1 after the last visible
 * item. The caller sets iter to the top line before the first call. */
s32 CScrollList_NextVisible(CScrollList *self) {
    CScrollList *list = self;
    s32 index = list->iter;

    if (index < 0) {
        return -1;
    }
    /* below the visible part of the list */
    if (index >= (s16)(self->top + self->visible)) {
        return -1;
    }
    if (index >= self->count) {
        return -1;
    }
    {
    s32 *items = self->items;
    s32 item = items[index];
    self->iter = index + 1;
    return item;
    }
}

/* 800D3890 size 0x88 tested: live test: Repeated live: (9,0), (9,3) and (2,1) give top 9, 6, 1 and row 0, 3, 1, and CScrollList_GetCursorIndex returns 9, 9, 2. It pairs with CScrollList_GetCursorIndex. | was CScrollList_SetTop */
void CScrollList_SetCursor(CScrollList *self, s16 arg1, s16 arg2) {
    s16 temp_r0;
    s16 var_r4;
    s16 var_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;

    var_r4 = arg1;
    var_r5 = arg2;
    temp_r6 = self->count;
    if (temp_r6 != 0) {
        temp_r7 = self->visible;
        if (temp_r7 != 0) {
            if (var_r4 >= temp_r6) {
                var_r4 = temp_r6 - 1;
                if (var_r4 < 0) {
                    var_r4 = 0;
                }
            }
            if (var_r5 >= temp_r7) {
                var_r5 = temp_r7 - 1;
                if (var_r5 < 0) {
                    var_r5 = 0;
                }
            }
            temp_r0 = var_r4 - var_r5;
            self->top = temp_r0;
            if (temp_r0 < 0) {
                self->top = 0;
            } else {
                temp_r6_2 = self->visible;
                temp_r7_2 = self->count;
                if ((s32) (temp_r0 + temp_r6_2) >= temp_r7_2) {
                    self->top = temp_r7_2 - temp_r6_2;
                }
            }
            self->cursor = var_r5;
        }
    }
}

/* 800D3918 size 0x44 proven: returns array[top+cursor] */
/* Returns the item at the cursor. For an empty list it returns the first value of the item array, or 0 if there
 * is no array. */
s32 CScrollList_GetCursorItem(CScrollList *self) {
    s32 *items;

    if (self->count == 0) {
        items = self->items;
        if (items != NULL) {
            return items[0];
        }
        return 0;
    }
    return ((s32 *)self->items)[self->top + self->cursor];
}

/* 800D395C size 0x28 proven: returns top+cursor */
s16 CScrollList_GetCursorIndex(CScrollList *self) {
    if ((s32) self->count == 0) {
        return 0;
    }
    return (s16) (self->top + self->cursor);
}
