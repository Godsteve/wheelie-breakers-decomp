extern void *gCardInfoWindow;
void *CCardInfoWindow_dtor(void *self, s32 flag);

/* Deletes the single Card Details page object (gCardInfoWindow), if there is one. */
void CCardInfoWindow_DeleteInstance(void) {
    if (gCardInfoWindow != NULL) {
        if (gCardInfoWindow != NULL) {
            CCardInfoWindow_dtor(gCardInfoWindow, 1);
            gCardInfoWindow = NULL;
        }
    }
}
