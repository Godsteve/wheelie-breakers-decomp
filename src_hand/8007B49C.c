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
