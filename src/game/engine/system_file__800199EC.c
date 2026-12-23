/* game/engine/system_file__800199EC.c: FileManager_AddRequest. Belongs to game/engine/system_file.c, kept apart because its declarations differ from its neighbours'. */
/* 800199EC size 0xE4 proven: fills one of 512 request slots */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
char *strcpy(char *dst, const char *src);

static inline Request *FileManager_AllocRequest(Manager *self) {
    Request *request = NULL;
    s32 i;

    self->requestCount++;
    for (i = 0; i < 512; i++) {
        if (self->requests[i].id == -1) {
            request = &self->requests[i];
            break;
        }
    }
    return request;
}

static inline s32 FileManager_NextRequestId(Manager *self) {
    if (self->nextRequestId < 0) {
        self->nextRequestId = 0;
    }
    return self->nextRequestId++;
}

/* Fills in a new load request and puts it into the queue. Returns its id. buffer may be NULL; then memory is
 * allocated when the file is read. */
s32 FileManager_AddRequest(Manager *self, const char *path, void *buffer, s8 priority, u8 useMEM2, u8 option106, u8 compressed) {
    Request *request = FileManager_AllocRequest(self);

    request->id = FileManager_NextRequestId(self);
    strcpy(request->path, path);
    request->priority = priority;
    request->useMEM2 = useMEM2;
    request->option106 = option106;
    request->compressed = compressed;
    if (buffer != NULL) {
        request->hasBuffer = 1;
        request->buffer = buffer;
    }
    FileManager_InsertRequest(self, request);
    return request->id;
}
