/* game/race2/system_font_mgr_2_part2.c  0x8007B300-0x8007B520. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_IsLoaded(void *arg0);
void FontMgr_BeginClip(void *arg0);
f32 FontMgr_GetNextLineY(void *arg0);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void FontMgr_SetNextLineY(void *arg0, f32 farg0);
void FontMgr_SetUnk43A9C(void *arg0, f32 farg0);
char *String_ReplaceAll(void *self, char *str, const char *from, const char *to);
void *memmove(void *dst, const void *src, u32 size);
u32 strlen(const char *str);
char *strstr(const char *str, const char *pattern);

/* 8007B300 size 0xB8 proven: polls the font file and ready flag; menus wait on it */
/* Returns 1 when the file of the given font has been loaded. The four numbers are the places of the font files
 * in the font manager. */
s32 FontMgr_IsFontLoaded(void *self, s32 font) {
    switch (font) {
    case 0:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x43814)) != 0) {
            return 1;
        }
        break;
    case 3:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x43838)) != 0) {
            return 1;
        }
        break;
    case 1:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x4384C)) != 0) {
            return 1;
        }
        break;
    case 2:
        if (File_IsLoaded(M2C_FIELD(self, void **, 0x43860)) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 8007B3B8 size 0xC guess: plain setter | live: ran only where expected */
void FontMgr_SetUnk43A9C(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x43A9C) = farg0;
}

/* 8007B3C4 size 0xC guess: plain setter | live: ran only where expected */
void FontMgr_SetNextLineY(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x43AA0) = farg0;
}

/* 8007B3D0 size 0xC guess: plain getter | live: ran only where expected */
f32 FontMgr_GetNextLineY(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x43AA0);
}

/* 8007B3DC size 0xB0 proven: replaces every occurrence of a token in a buffer (used for the player name token) */
/* Replaces every "from" in str by "to", inside the same buffer. The buffer must be large enough, as the text
 * can grow. */
char *String_ReplaceAll(void *self, char *str, const char *from, const char *to) {
    char *found;
    char *tail;
    char *end;
    s32 fromLength;
    s32 toLength = strlen(to);
    s32 growth;
    char *pos;

    fromLength = strlen(from);
    growth = toLength - fromLength;
    pos = str;
    strlen(str);
    while ((found = strstr(pos, from)) != NULL) {
        tail = found + fromLength;
        end = tail + strlen(tail);
        /* Go on searching after the inserted text. */
        pos = tail + growth;
        /* Move the rest including the final zero, then put the new text into the gap. */
        memmove(pos, tail, end - tail + 1);
        memmove(found, to, toLength);
    }
    return str;
}

/* 8007B48C size 0x10 tested: sets clip count 43AD4 for text drawing | live: forced clipped layout: with the function off and start 0 the card name is clipped too */
void FontMgr_BeginClip(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x43AD8) = (s32) M2C_FIELD(arg0, s32 *, 0);
}

/* 8007B49C size 0x84 tested: appends a 0x18 record (max 4) at 43ADC | live: forced clipped layout: off, the text runs unclipped over x=400 */
typedef struct ClipRange {
    s32 end; /* 0x0 */
    s32 start; /* 0x4 */
    s32 x; /* 0x8 */
    s32 y; /* 0xC */
    s32 w; /* 0x10 */
    s32 h; /* 0x14 */
} ClipRange;
typedef struct FontMgrClip {
    s32 printCount; /* 0x0 */
    u8 unk4[0x43AD0];
    s32 clipCount; /* 0x43AD4 */
    s32 clipStart; /* 0x43AD8 */
    ClipRange clip[4]; /* 0x43ADC */
} FontMgrClip;

/* Stores a clip rectangle for the texts printed since clipStart. At most 4 rectangles are kept. */
void FontMgr_AddClipRange(FontMgrClip *self, s32 x, s32 y, s32 w, s32 h) {
    if (self->clipCount < 4) {
        self->clip[self->clipCount].x = x;
        self->clip[self->clipCount].y = y;
        self->clip[self->clipCount].w = w;
        self->clip[self->clipCount].h = h;
        self->clip[self->clipCount].start = self->clipStart;
        self->clip[self->clipCount].end = self->printCount;
        self->clipCount++;
    }
}
