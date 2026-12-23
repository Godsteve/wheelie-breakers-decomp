/* game/engine/system_file_part4.c  0x80019B60-0x80019D30. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void FileManager_AddEntry(FileManager *self, char *path, s32 size, void *data, s32 ownsData, s32 requestId);
void FileManager_RemoveRequest(FileManager *self, s32 id);
char *strcpy(char *dst, char *src);

/* 80019B60 size 0xF4 proven: unlinks and clears a request */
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

/* 80019C54 size 0xDC proven: fills one of 640 entries */
/* Stores a file that has been read in a free entry, with a new id and a use count of 1. */
void FileManager_AddEntry(FileManager *self, char *path, s32 size, void *data, s32 ownsData, s32 requestId) {
    FileEntry *entry = NULL;
    s32 i;
    s32 newId;

    self->entryCount++;
    for (i = 0; i < 640; i++) {
        if (self->entries[i].id == -1) {
            entry = &self->entries[i];
            break;
        }
    }
    /* Keep the running ids positive after an overflow. */
    if (self->nextEntryId < 0) {
        self->nextEntryId = 0;
    }
    newId = self->nextEntryId;
    self->nextEntryId = newId + 1;
    entry->id = newId;
    entry->requestId = requestId;
    strcpy(entry->path, path);
    entry->size = size;
    entry->refCount = 1;
    entry->data = data;
    entry->ownsData = ownsData;
}
