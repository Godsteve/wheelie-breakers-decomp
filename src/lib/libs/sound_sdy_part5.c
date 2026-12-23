/* lib/libs/sound_sdy_part5.c  0x801E39A0-0x801E39D0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void Sdy_CanPlay(void);
M2C_UNK Sdy_CheckCanPlay();
M2C_UNK Sdy_CheckStopRequested();
void Sdy_GetPriority(void);
s32 Sdy_GetSoundIdClassPublic(void);
u8 Sdy_GetSoundIdType(void);
void Sdy_IsStopRequested(void);
M2C_UNK Sdy_LookupPriority();

/* 801E39A0 size 0x24 likely: returns the id class of 801EC418 */
u8 Sdy_GetSoundIdType(void) {
    return Sdy_GetSoundIdClassPublic();
}

/* 801E39C4 size 0x4 guess: tail call 801EC4D4, priority check */
void Sdy_CanPlay(void) {
    Sdy_CheckCanPlay();
}

/* 801E39C8 size 0x4 likely: tail call 801EC60C */
void Sdy_IsStopRequested(void) {
    Sdy_CheckStopRequested();
}

/* 801E39CC size 0x4 guess: tail call 801F089C priority table */
void Sdy_GetPriority(void) {
    Sdy_LookupPriority();
}
