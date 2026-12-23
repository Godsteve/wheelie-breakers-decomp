/* lib/libs/nw4r_snd_snd_mmlseqtrack.c  0x80201270-0x802012DC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
M2C_UNK nw4r_snd_MmlParser_Parse(s32, void *, s32);
void nw4r_snd_MmlSeqTrack_Parse(void *arg0, s32 arg1);
s32 nw4r_snd_MmlSeqTrack_dtor(s32 arg0, s32 arg1);
void *nw4r_snd_SeqTrack_dtor(void *arg0, s32 arg1);

/* 80201270 size 0x14 likely: SeqTrack subclass, object order */
void nw4r_snd_MmlSeqTrack_Parse(void *arg0, s32 arg1) {
    nw4r_snd_MmlParser_Parse(M2C_FIELD(arg0, s32 *, 0xF4), arg0, arg1);
}

/* 80201284 size 0x58 likely: SeqTrack subclass, object order */
s32 nw4r_snd_MmlSeqTrack_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        nw4r_snd_SeqTrack_dtor((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
