/* game/menu/menu_keyboard_task_part4.c  0x800EE374-0x800EE3A4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800EE374 size 0x30 proven: vtable slot +34 of RTTI class CKeybordTask */
#pragma cplusplus on
class Obj10 {
public:
    u8 data[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
};
extern "C" {


/* Loading step of the player name task: goes to the running step at once (call f1C); the waiting is done there. */
s32 CKeybordTask_WaitLoad(void *self) {
    ((Obj10 *) self)->f1C();
    return 0;
}
}
#pragma cplusplus reset
