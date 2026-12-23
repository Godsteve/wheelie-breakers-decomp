#include "wb/lib_r4f.h"

/* true if somebody else still uses the texture; takes one user away in that case */
#define DROP_REFERENCE(texture) ((texture)->references > 0 ? ((texture)->references--, 1) : 0)

/* Gives a texture back. As long as others share it only its counter goes down; the last user
   moves it from the list of used textures to the front of the free ones.
   Not finished: behind the test of the counter the original has a jump and a return that are never reached. */
void BpcTexture_Release(BpcViewSlot *view, BpcTexture *texture) {
    BpcTexture *previous;
    BpcTexture *current;

    if (DROP_REFERENCE(texture)) {
        return;
    }
    /* The texture is the first of the used ones. */
    previous = view->usedTextures;
    current = previous->next;
    if (previous == texture) {
        view->usedTextures = current;
        previous->next = view->freeTextures;
        view->freeTextures = previous;
        return;
    }
    /* Otherwise look for it, and remember the one before it to close the gap. */
    while (current != NULL) {
        if (current == texture) {
            previous->next = current->next;
            current->next = view->freeTextures;
            view->freeTextures = current;
            return;
        }
        previous = current;
        current = current->next;
    }
}
