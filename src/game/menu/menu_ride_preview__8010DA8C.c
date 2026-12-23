/* game/menu/menu_ride_preview__8010DA8C.c: CRidePreview_LoadRider. Belongs to game/menu/menu_ride_preview.c, kept apart because its declarations differ from its neighbours'. */
/* 8010DA8C size 0x230 proven: /Menu/Select_Anim.brres and rider archive */
#include "wb/menu.h"

typedef struct RiderFile {
    void *file;
    void *buffer;
    s16 character;
    s16 costume;
    s32 isUsed;
} RiderFile;

typedef struct CRidePreview {
    u8 unk0[0x1C4];
    void *motionFile;           /* 0x1C4 */
    RiderFile riderFiles[4];
    void *riderModels[2];       /* 0x208 */
    void *riderMotions[2];
    s32 shownFile[2];
    s32 riderFile;              /* 0x220 */
    u8 unk224[0x1D];
    u8 isLocked;                /* 0x241 */
} CRidePreview;

extern const char lbl_8025C8D8[][64];   /* rider files of the other characters */
extern const char lbl_8025CCD8[];       /* "/OpDemo/c01_Player_EVon%02d.brres" */
extern const char lbl_8025D158[];
void *operator_new(u32 size, s32 heap);
void *File_ctor(void *self, const char *path, s8 heap);
void *File_ctorBuffer(void *self, const char *path, u32 mode, void *buffer, s8 heap);
void *File_dtor(void *self, s32 mode);
void Memory_ProcessFrees(void);
int sprintf(char *buffer, const char *format, ...);

/* Starts loading the model of a rider for the preview. Returns the number of the file place (0-3), or -1 if
 * none is free or loading is locked. costume chooses the file of character 0, the player's own one. */
s16 CRidePreview_LoadRider(CRidePreview *self, s16 character, s16 costume) {
    s32 slot;
    s32 i;

    /* file with the motions of all riders, loaded only once */
    if (self->motionFile == NULL) {
        void *file = operator_new(0x10C, 0);
        if (file) {
            file = File_ctor(file, &lbl_8025D158[0x1F], 1);
        }
        self->motionFile = file;
    }
    if (self->isLocked) {
        return -1;
    }
    /* look for an empty place */
    slot = -1;
    for (i = 0; i < 4; i++) {
        if (self->riderFiles[i].isUsed == 0) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        /* all are in use: free the first one that is not on screen */
        for (i = 0; i < 4; i++) {
            s32 isShown = 0;
            if (i == self->shownFile[0] || i == self->shownFile[1] || i == self->riderFile) {
                isShown = 1;
            }
            /* 1 = still loading, must not be freed */
            if (!isShown && self->riderFiles[i].isUsed != 1) {
                if ((s32)self->riderFiles[i].file != 0) {
                    File_dtor(self->riderFiles[i].file, 1);
                    self->riderFiles[i].file = NULL;
                }
                Memory_ProcessFrees();
                slot = i;
                break;
            }
        }
    }
    if (slot == -1) {
        return -1;
    }
    /* the own character has one file per costume, the others have one fixed file */
    if (character == 0) {
        char path[128];
        void *file;
        sprintf(path, lbl_8025CCD8, costume);
        file = operator_new(0x10C, 0);
        if (file) {
            file = File_ctorBuffer(file, path, 2, self->riderFiles[slot].buffer, 1);
        }
        self->riderFiles[slot].file = file;
    } else {
        void *file = operator_new(0x10C, 0);
        if (file) {
            file = File_ctorBuffer(file, lbl_8025C8D8[character], 2, self->riderFiles[slot].buffer, 1);
        }
        self->riderFiles[slot].file = file;
    }
    /* 1 = loading */
    self->riderFiles[slot].character = character;
    self->riderFiles[slot].costume = costume;
    self->riderFiles[slot].isUsed = 1;
    return slot;
}
