/* game/menu/menu_ride_preview__8010CBA8.c: CRidePreview_SetBike. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010CBA8 size 0x148 proven: request bike a2 variant a3 for view a1 */
#include "wb/menu.h"

s16 CRidePreview_LoadBike(void *self, s16 bike, s16 colour);

typedef struct BikeFile {
    s16 bike;
    s16 colour;
    s32 isUsed;
    u8 unk8[0x10];
} BikeFile;

typedef struct BikeView {
    s32 file;
    s32 shown;      /* which of the two models */
    s16 bike;
    s16 colour;
    s32 state;      /* 0 ready, 1 file known, 2 no free place, 3 hidden */
    u8 unk10[0x38];
} BikeView;

typedef struct CRidePreview {
    u8 unk0[0x20];
    BikeFile bikeFiles[6];
    u8 unkB0[0x28];
    BikeView bikes[3];          /* 0xD8 */
} CRidePreview;

/* Chooses the Duel Runner that one view of the preview shows. bike -1 shows nothing. colour only matters for
 * bike 0, the player's own one. A bike that is already loaded is used again, otherwise loading starts. */
void CRidePreview_SetBike(CRidePreview *self, s32 view, s16 bike, s16 colour) {
    s32 isFound = 0;
    s32 i;

    self->bikes[view].bike = bike;
    self->bikes[view].colour = colour;
    /* show nothing: state 3; changing shown lets CRidePreview_Update free the old model */
    if (bike == -1) {
        self->bikes[view].state = 3;
        if (self->bikes[view].shown == 0) {
            self->bikes[view].shown = 1;
        } else {
            self->bikes[view].shown = 0;
        }
        return;
    }
    /* is the bike already loaded? */
    for (i = 0; i < 6; i++) {
        if (self->bikeFiles[i].isUsed != 0) {
            /* the own bike also needs the same colour */
            if (bike == 0) {
                if (bike == self->bikeFiles[i].bike && colour == self->bikeFiles[i].colour) {
                    self->bikes[view].state = 1;
                    self->bikes[view].file = i;
                    isFound = 1;
                    break;
                }
            } else if (bike == self->bikeFiles[i].bike) {
                self->bikes[view].state = 1;
                self->bikes[view].file = i;
                isFound = 1;
                break;
            }
        }
    }
    /* load it: state 1 = waits for the file, 2 = no free place, try again later */
    if (!isFound) {
        self->bikes[view].file = CRidePreview_LoadBike(self, bike, colour);
        if (self->bikes[view].file >= 0) {
            self->bikes[view].state = 1;
        } else {
            self->bikes[view].state = 2;
        }
    }
}
