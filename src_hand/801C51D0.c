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
