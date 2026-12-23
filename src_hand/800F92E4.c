#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
};
extern "C" {


/* Draws the one player recipe select screen by calling its virtual function at slot 10. */
void CMatchUpTask_DrawRecipeSelect1P(CMatchUpTask *self) {
    void *screen;

    screen = (void *) (self->recipeSelect1P);
    ((Obj0 *) screen)->f10();
}
}
#pragma cplusplus reset
