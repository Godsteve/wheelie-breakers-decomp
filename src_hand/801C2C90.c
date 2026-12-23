#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* returns the new start of the list */
BpcGenerator *BpcEmitter_Unlink(BpcGenerator *list, BpcGenerator *self) {
    BpcGenerator *previous = list;
    BpcGenerator *generator;

    if (list != self) {
        generator = list->next;
        while (generator != NULL) {
            if (generator == self) {
                previous->next = generator->next;
                self->next = NULL;
                return list;
            }
            previous = generator;
            generator = generator->next;
        }
    } else {
        list = self->next;
        self->next = NULL;
        return list;
    }
    return NULL;
}
