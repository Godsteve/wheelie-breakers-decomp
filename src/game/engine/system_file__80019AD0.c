/* game/engine/system_file__80019AD0.c: FileManager_InsertRequest. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 80019AD0 size 0x90 proven: sorted insert by priority */
#include "wb/engine.h"

typedef struct Request Request;
struct Request {
    /* 0x000 */ s32 id; /* -1 free */
    /* 0x004 */ char path[0x100];
    /* 0x104 */ s8 priority; /* smaller first */
    /* 0x105 */ u8 useMEM2;
    /* 0x106 */ u8 option106;
    /* 0x108 */ Request *prev;
    /* 0x10C */ Request *next;
    /* 0x110 */ u8 hasBuffer;
    /* 0x114 */ void *buffer;
    /* 0x118 */ u8 compressed;
};
typedef struct Manager {
    /* 0x00000 */ s32 nextRequestId;
    /* 0x00004 */ s32 nextEntryId;
    /* 0x00008 */ s32 requestCount;
    u8 unkC[0x168];
    /* 0x00174 */ Request requests[512];
    u8 entries[0x2BC00];
    /* 0x4F574 */ Request *requestHead;
} Manager;
s32 FileManager_InsertRequest(Manager *self, Request *request);

/* keeps the list sorted by priority; equal priorities stay in request order */
s32 FileManager_InsertRequest(Manager *self, Request *request) {
    Request *current = self->requestHead;

    if (current == NULL) {
        self->requestHead = request;
        return 1;
    }
    while (1) {
        if (request->priority < current->priority) {
            Request *prev = current->prev;

            if (prev == NULL) {
                self->requestHead = request;
            } else {
                prev->next = request;
                request->prev = prev;
            }
            request->next = current;
            current->prev = request;
            return 1;
        }
        if (request->priority >= current->priority) {
            Request *next = current->next;

            if (next == NULL) {
                request->prev = current;
                current->next = request;
                return 1;
            }
            current = next;
        }
    }
}
