/* The small window system of the Home Button menu: components that react to the pointers, and the
 * manager that hands the pointers' movements and buttons to them.
 *
 * The class layouts were compared with the CC0 projects ogws and wii-ipl. This game has a later version
 * of the menu, which can also add and remove a layout while the menu is running; the positions behind the
 * functions are the offsets in the table of virtual functions here.
 * Only the function that builds the menu needs the constructors of the managers; it defines WB_HBM_GUI_CONSTRUCTORS.
 * A file that includes this header needs the wb-flags line of its neighbours, which holds the include folders. */
#ifndef WB_HBM_GUI_H
#define WB_HBM_GUI_H

#include "wb/hbm_lyt.h"

struct KPADStatus;
struct MEMAllocator;

extern "C" {
void *MEMAllocFromAllocator(MEMAllocator *allocator, u32 size);
void MEMFreeToAllocator(MEMAllocator *allocator, void *block);
}

/* This linked list is not part of the menu's private copy of the library: it is the game's own nw4r one,
 * so the renaming of hbm_lyt.h has to end here. */
#undef nw4r
namespace nw4r {
namespace ut {
struct Link {
    /* 0x0 */ void *prev;
    /* 0x4 */ void *next;
};
struct List { /* size 0xC */
    /* 0x0 */ void *first;
    /* 0x4 */ void *last;
    /* 0x8 */ u16 count;
    /* 0xA */ u16 linkOffset;       /* where the Link sits inside an entry */
};
void List_Init(List *list, u16 linkOffset);
void List_Append(List *list, void *entry);
void List_Remove(List *list, void *entry);
void *List_GetNext(const List *list, const void *entry);        /* NULL as entry gives the first one */
void *List_GetNth(const List *list, u16 index);
}
}

namespace homebutton {
namespace gui {

class Manager;
class PaneComponent;

/* what a component reports to the event handler */
enum Event {
    EVENT_PRESS,
    EVENT_POINTER_ENTERS,
    EVENT_POINTER_LEAVES,
    EVENT_POINTER_MOVES,
    EVENT_UNUSED,
    EVENT_RELEASE
};

class Interface {
public:
    virtual void create();                                      /* 0x08 */
    virtual void init();                                        /* 0x0C */
    virtual void calc();                                        /* 0x10 */
    virtual void draw(f32 (&mtx)[3][4]);                        /* 0x14 */
    virtual void draw();                                        /* 0x18 */
    virtual ~Interface() {}                                     /* 0x1C */
};

class EventHandler {
public:
    virtual void onEvent(u32 id, u32 event, void *data);        /* 0x08 */
    virtual void setManager(Manager *manager);                  /* 0x0C */

    /* 0x4 */ Manager *mpManager;
};

class Component : public Interface { /* size 0x2C */
public:
    Component(u32 id)
        : mbDragging(false), muDraggingButton(0), muID(id), mbTriggerTarget(false), mpManager(NULL) {
        init();
    }
    virtual void init();
    virtual ~Component() {}
    virtual u32 getID();                                        /* 0x20 */
    virtual bool isPointed(int pointer);                        /* 0x24 */
    virtual void setPointed(int pointer, bool pointed);         /* 0x28 */
    virtual void onPoint();                                     /* 0x2C */
    virtual void offPoint();                                    /* 0x30 */
    virtual void onDrag(f32 x, f32 y);                          /* 0x34 */
    virtual void onMove(f32 x, f32 y);                          /* 0x38 */
    virtual void onTrig(u32 buttons, Vec &position);            /* 0x3C */
    virtual void setDraggingButton(u32 button);                 /* 0x40 */
    virtual bool update(int pointer, const KPADStatus *kpad, f32 x, f32 y, void *data);     /* 0x44 */
    virtual bool update(int pointer, f32 x, f32 y, u32 pressed, u32 held, u32 released, void *data);    /* 0x48 */
    virtual bool isTriggerTarger();                             /* 0x4C, spelled like this in the game */
    virtual void setTriggerTarget(bool target);                 /* 0x50 */
    virtual void setManager(Manager *manager);                  /* 0x54 */
    virtual bool isVisible();                                   /* 0x58 */
    virtual bool contain(f32 x, f32 y) = 0;                     /* 0x5C */

    /* 0x04 */ bool mabPointed[8];                              /* one for each pointer */
    /* 0x0C */ Vec mDragStart;
    /* 0x18 */ bool mbDragging;
    /* 0x1C */ u32 muDraggingButton;
    /* 0x20 */ u32 muID;
    /* 0x24 */ bool mbTriggerTarget;                            /* can be pressed */
    /* 0x28 */ Manager *mpManager;
};

class Manager : public Interface { /* size 0x18 */
public:
    /* entry of the list of components */
    struct IDToComponent {
        /* 0x0 */ u32 muID;
        /* 0x4 */ Component *mpComponent;
        /* 0x8 */ nw4r::ut::Link mLink;
    };

#ifdef WB_HBM_GUI_CONSTRUCTORS
    Manager(EventHandler *handler, MEMAllocator *allocator) : mpEventHandler(handler), mpAllocator(allocator) {
        if (mpEventHandler != NULL) {
            mpEventHandler->setManager(this);
        }
        nw4r::ut::List_Init(&mIDToComponent, 8);
    }
#endif
    virtual void init();
    virtual void calc();
    virtual void draw();
    virtual ~Manager();
    virtual void addComponent(Component *component);            /* 0x20 */
    virtual void delComponent(Component *component);            /* 0x24 */
    virtual Component *getComponent(u32 index);                 /* 0x28 */
    virtual bool update(int pointer, const KPADStatus *kpad, f32 x, f32 y, void *data);     /* 0x2C */
    virtual bool update(int pointer, f32 x, f32 y, u32 pressed, u32 held, u32 released, void *data);    /* 0x30 */
    virtual void onEvent(u32 id, u32 event, void *data);        /* 0x34 */
    virtual void setAllComponentTriggerTarget(bool target);     /* 0x38 */
    virtual void setEventHandler(EventHandler *handler);        /* 0x3C */

    /* 0x04 */ EventHandler *mpEventHandler;
    /* 0x08 */ nw4r::ut::List mIDToComponent;
    /* 0x14 */ MEMAllocator *mpAllocator;                       /* NULL: memory comes from new */
};

/* a manager whose components belong to the panes of a layout */
class PaneManager : public Manager {
public:
    typedef nw4hbm::ut::LinkList<nw4hbm::lyt::Pane, 4> PaneList;

    /* entry of the list that finds the component of a pane */
    struct PaneToComponent {
        PaneToComponent(nw4hbm::lyt::Pane *pane, PaneComponent *component) : mpPane(pane), mpComponent(component) {}

        /* 0x0 */ nw4hbm::lyt::Pane *mpPane;
        /* 0x4 */ PaneComponent *mpComponent;
        /* 0x8 */ nw4r::ut::Link mLink;
    };

#ifdef WB_HBM_GUI_CONSTRUCTORS
    PaneManager(EventHandler *handler, const nw4hbm::lyt::DrawInfo *drawInfo, MEMAllocator *allocator)
        : Manager(handler, allocator), mpDrawInfo(drawInfo) {
        nw4r::ut::List_Init(&mPaneToComponent, 8);
    }
#endif
    virtual ~PaneManager();
    virtual void createLayoutScene(const nw4hbm::lyt::Layout &layout);      /* 0x40 */
    virtual void addLayoutScene(const nw4hbm::lyt::Layout &layout);         /* 0x44 */
    virtual void delLayoutScene(const nw4hbm::lyt::Layout &layout);         /* 0x48 */
    virtual PaneComponent *getPaneComponentByPane(nw4hbm::lyt::Pane *pane); /* 0x4C */
    virtual const nw4hbm::lyt::DrawInfo *getDrawInfo();                     /* 0x50 */
    virtual void setDrawInfo(const nw4hbm::lyt::DrawInfo *drawInfo);        /* 0x54 */
    virtual void setAllBoundingBoxComponentTriggerTarget(bool target);      /* 0x58 */
    virtual void walkInChildren(PaneList &panes);                           /* 0x5C */
    virtual void walkInChildrenDel(PaneList &panes);                        /* 0x60 */

    static u32 suIDCounter;                                     /* number of the next component */

    /* 0x18 */ nw4r::ut::List mPaneToComponent;
    /* 0x24 */ const nw4hbm::lyt::DrawInfo *mpDrawInfo;
};

class PaneComponent : public Component { /* size 0x30 */
public:
    PaneComponent(u32 id) : Component(id), mpPane(NULL) {}
    virtual ~PaneComponent() {}
    virtual void draw();
    virtual bool isVisible();
    virtual bool contain(f32 x, f32 y);
    virtual void setPane(nw4hbm::lyt::Pane *pane);              /* 0x60 */
    virtual nw4hbm::lyt::Pane *getPane();                       /* 0x64 */

    /* 0x2C */ nw4hbm::lyt::Pane *mpPane;
};

} // namespace gui
} // namespace homebutton

#endif
