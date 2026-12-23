extern void *gCardInfoWindow;

/* Draws the shop: the list, the card window or the dialog, depending on the state, and always the menu frame. */
void CCardShop_Draw(CCardShop *self) {
    switch (self->state) {
    case 2:
        CCardShop_DrawList(self);
        break;
    case 3:
        CCardInfoWindow_Draw(gCardInfoWindow);
        break;
    case 4:
    case 5:
    case 6:
        CYesNoWindow_Draw(self->dialog);
        break;
    }
    MenuData_Draw(self->menuCommon);
}
