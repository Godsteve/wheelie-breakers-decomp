/* Takes the request with this id out of the queue and marks it as free. Does nothing when id is -1. */
void FileManager_RemoveRequest(FileManager *self, s32 id) {
    FileRequest *request = self->requestHead;

    if (request == NULL) {
        return;
    }
    if (id == -1) {
        return;
    }
    for (;;) {
        if (request->id == id) {
            /* Unlink it: in the middle, at the end, at the start, or as the only one. */
            if (request->prev != NULL && request->next != NULL) {
                request->prev->next = request->next;
                request->next->prev = request->prev;
            } else if (request->prev != NULL && request->next == NULL) {
                request->prev->next = NULL;
            } else if (request->prev == NULL && request->next != NULL) {
                request->next->prev = NULL;
                self->requestHead = request->next;
            } else if (request->prev == NULL && request->next == NULL) {
                self->requestHead = NULL;
            }
            request->id = -1;
            request->path[0] = 0;
            request->priority = -1;
            request->prev = NULL;
            request->next = NULL;
            request->unk110[0] = 0;
            request->buffer = NULL;
            self->requestCount--;
        }
        /* The next pointer was just cleared for a removed request, so the search also ends here. */
        if (request->next == NULL) {
            return;
        }
        request = request->next;
    }
}
