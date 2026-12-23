/* game/menu/menu_ride_preview__8010CCF0.c: CRidePreview_SetRider. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010CCF0 size 0x114 proven: request rider a1 variant a2 */
#include "wb/menu.h"

s16 CRidePreview_LoadRider(void *self, s16 character, s16 costume);

typedef struct RiderFile {
    void *file;
    s32 unk4;
    s16 character;
    s16 costume;
    s32 isUsed;
} RiderFile;

typedef struct CRidePreview {
    u8 unk0[0x1C8];
    RiderFile riderFiles[4];
    void *riderModels[2];       /* 0x208 */
    void *riderMotions[2];
    s32 shownFile[2];
    s32 riderFile;              /* 0x220 */
    s32 shown;                  /* which of the two models */
    s16 character;              /* 0x228 */
    s16 costume;
    s32 riderState;             /* 0x22C: 0 ready, 1 file known, 2 no free place, 3 hidden */
} CRidePreview;

/* Chooses the rider that the preview shows. character -1 shows nothing. costume only matters for character 0,
 * the player's own one. A rider that is already loaded is used again, otherwise loading starts. */
void CRidePreview_SetRider(CRidePreview *self, s16 character, s16 costume) {
    s32 isFound = 0;
    s32 i;

    self->character = character;
    self->costume = costume;
    /* show nothing: state 3; changing shown lets CRidePreview_Update free the old model */
    if (character == -1) {
        self->riderState = 3;
        if (self->shown == 0) {
            self->shown = 1;
        } else {
            self->shown = 0;
        }
        return;
    }
    /* is the rider already loaded? */
    for (i = 0; i < 4; i++) {
        if (self->riderFiles[i].isUsed != 0) {
            /* the own character also needs the same costume */
            if (character == 0) {
                if (character == self->riderFiles[i].character && costume == self->riderFiles[i].costume) {
                    self->riderFile = i;
                    self->riderState = 1;
                    isFound = 1;
                    break;
                }
            } else if (character == self->riderFiles[i].character) {
                self->riderFile = i;
                self->riderState = 1;
                isFound = 1;
                break;
            }
        }
    }
    /* load it: state 1 = waits for the file, 2 = no free place, try again later */
    if (!isFound) {
        self->riderFile = CRidePreview_LoadRider(self, character, costume);
        if (self->riderFile >= 0) {
            self->riderState = 1;
        } else {
            self->riderState = 2;
        }
    }
}
