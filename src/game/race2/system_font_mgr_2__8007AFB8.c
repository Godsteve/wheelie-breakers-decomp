/* game/race2/system_font_mgr_2__8007AFB8.c: FontMgr_ReleaseFont. Belongs to game/race2/system_font_mgr_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8007AFB8 size 0x348 proven: frees writer/font/file of one font slot */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* nw4r::ut::ResFont, seen here only through its virtual destructor */
struct ResFont {
    virtual ~ResFont();
};
typedef struct FontMgrSlot {
    void *writer; /* 0x0 */
    ResFont *resFont; /* 0x4 */
    void *file; /* 0x8 */
    void *buf; /* 0xC */
    u8 ready; /* 0x10 */
} FontMgrSlot; /* size 0x14 */
typedef struct FontMgr {
    u8 unk0[0x4380C]; /* collected lines */
    FontMgrSlot mainSlot; /* 0x4380C */
    void *debugFont[4]; /* 0x43820 */
    FontMgrSlot slot3; /* 0x43830 */
    FontMgrSlot slot1; /* 0x43844 */
    FontMgrSlot slot2; /* 0x43858 */
} FontMgr;
void *File_dtor(void *self, s32 flags);
void *nw4r_ut_TextWriterBase_dtor(void *self, s32 flags);
void operator_delete_array(void *p);

#define RELEASE_SLOT(slot)                             \
    if ((slot).file != NULL) {                         \
        if ((slot).file != NULL) {                     \
            File_dtor((slot).file, 1);                 \
            (slot).file = NULL;                        \
        }                                              \
        if ((slot).resFont != NULL) {                  \
            delete (slot).resFont;                     \
            (slot).resFont = NULL;                     \
        }                                              \
        if ((slot).writer != NULL) {                   \
            nw4r_ut_TextWriterBase_dtor((slot).writer, 1); \
            (slot).writer = NULL;                      \
        }                                              \
        if ((slot).buf != NULL) {                      \
            operator_delete_array((slot).buf);         \
            (slot).buf = NULL;                         \
        }                                              \
        (slot).file = NULL;                            \
        (slot).resFont = NULL;                         \
        (slot).writer = NULL;                          \
        (slot).ready = 0;                              \
    }

/* frees one of the fonts; the font of kind 1 takes kind 3 with it */
void FontMgr_ReleaseFont(FontMgr *self, s32 kind) {
    switch (kind) {
    case 0:
        RELEASE_SLOT(self->mainSlot);
        break;
    case 3:
        RELEASE_SLOT(self->slot3);
        break;
    case 1:
        RELEASE_SLOT(self->slot1);
        FontMgr_ReleaseFont(self, 3);
        break;
    case 2:
        RELEASE_SLOT(self->slot2);
        break;
    }
}
}
#pragma cplusplus reset
