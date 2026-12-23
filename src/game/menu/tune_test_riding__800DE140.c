/* game/menu/tune_test_riding__800DE140.c: CTestRiding_Load. Belongs to game/menu/tune_test_riding.c, kept apart because its declarations differ from its neighbours'. */
/* 800DE140 size 0x78 proven: starts loads */
#include "wb/menu.h"

typedef struct TestRiding {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 done;
    /* 0x02 */ u8 next;
    /* 0x03 */ u8 busy;
    /* 0x04 */ void *menuData;
} TestRiding;

extern void *gFontMgr;
extern void *gMenuData;
void MenuData_Load(void *self);

/* Starts loading what the test ride screen needs: texts, two fonts and the common menu data. Does nothing if it
 * was already started. */
void CTestRiding_Load(TestRiding *self) {
    void *fontMgr;

    if (self->state == 0) {
        TextData_Create();
        fontMgr = gFontMgr;
        FontMgr_LoadFont(fontMgr, 1);
        FontMgr_LoadFont(fontMgr, 2);
        MenuData_Create();
        self->menuData = gMenuData;
        MenuData_Load(self->menuData);
        LayoutText_CreateInstance();
        self->state = 1;
    }
}
