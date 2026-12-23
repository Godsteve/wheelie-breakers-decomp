/* lib/libs/homebuttonminilib_hbmguimanager_2.c  0x801C51CC-0x801C51F0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void create__Q310homebutton3gui9InterfaceFv(void);
s32 getPane__Q310homebutton3gui13PaneComponentFv(void *arg0);
void onDrag__Q310homebutton3gui9ComponentFff(void);
void setDraggingButton__Q310homebutton3gui9ComponentFUl(void *arg0, s32 arg1);
s32 update__Q310homebutton3gui9ComponentFiPC10KPADStatusffPv(void);

/* 801C51CC size 0x4 exact match: empty */
void create__Q310homebutton3gui9InterfaceFv(void) {

}

/* 801C51D0 size 0x4 exact match: empty */
#pragma cplusplus on
namespace homebutton {
namespace gui {
class Interface {
public:
    virtual void create();
};
} // namespace gui
} // namespace homebutton

/* empty: a component or manager that has something to do brings its own */
extern "C" void create__Q310homebutton3gui9InterfaceFv_801C51D0(homebutton::gui::Interface *) {}
#pragma cplusplus reset

/* 801C51D4 size 0x8 exact match: returns 0 */
s32 update__Q310homebutton3gui9ComponentFiPC10KPADStatusffPv(void) {
    return 0;
}

/* 801C51DC size 0x8 exact match: position in the library object order, behaviour and call structure */
void setDraggingButton__Q310homebutton3gui9ComponentFUl(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x1C) = arg1;
}

/* 801C51E4 size 0x4 exact match: empty */
void onDrag__Q310homebutton3gui9ComponentFff(void) {

}

/* 801C51E8 size 0x8 exact match: position in the library object order, behaviour and call structure */
s32 getPane__Q310homebutton3gui13PaneComponentFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x2C);
}
