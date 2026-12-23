/* lib/libs/nw4r_snd_snd_soundarchiveplayer.c  0x80208AD4-0x80208CBC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
void *__dt__Q44nw4r2ut6detail12LinkListImplFv(void *arg0, s32 arg1);
void nw4r_snd_SeqPlayerList_ctor(void *arg0);
s32 nw4r_snd_SeqPlayerList_dtor(s32 arg0, s32 arg1);
s32 nw4r_snd_SoundArchivePlayer_SeqNoteOnCallback_dtor(s32 arg0, s32 arg1);
s32 nw4r_snd_SoundArchivePlayer_WsdCallback_dtor(s32 arg0, s32 arg1);
void nw4r_snd_StrmPlayerList_ctor(void *arg0);
s32 nw4r_snd_StrmPlayerList_dtor(s32 arg0, s32 arg1);
void nw4r_snd_WsdPlayerList_ctor(void *arg0);
s32 nw4r_snd_WsdPlayerList_dtor(s32 arg0, s32 arg1);

/* 80208AD4 size 0x40 guess: vtable 802A3340, object order */
s32 nw4r_snd_SoundArchivePlayer_SeqNoteOnCallback_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 80208B14 size 0x40 guess: vtable 802A3340, object order */
s32 nw4r_snd_SoundArchivePlayer_WsdCallback_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 80208B54 size 0x20 guess: list array element, list head init or destroy */
void nw4r_snd_SeqPlayerList_ctor(void *arg0) {
    void *temp_r4;

    temp_r4 = arg0 + 4;
    M2C_FIELD(arg0, void **, 4) = NULL;
    M2C_FIELD(arg0, void **, 8) = NULL;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, void **, 4) = temp_r4;
    M2C_FIELD(arg0, void **, 8) = temp_r4;
}

/* 80208B74 size 0x58 guess: list array element, list head init or destroy */
s32 nw4r_snd_SeqPlayerList_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q44nw4r2ut6detail12LinkListImplFv((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80208BCC size 0x20 guess: list array element, list head init or destroy */
void nw4r_snd_StrmPlayerList_ctor(void *arg0) {
    void *temp_r4;

    temp_r4 = arg0 + 4;
    M2C_FIELD(arg0, void **, 4) = NULL;
    M2C_FIELD(arg0, void **, 8) = NULL;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, void **, 4) = temp_r4;
    M2C_FIELD(arg0, void **, 8) = temp_r4;
}

/* 80208BEC size 0x58 guess: list array element, list head init or destroy */
s32 nw4r_snd_StrmPlayerList_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q44nw4r2ut6detail12LinkListImplFv((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80208C44 size 0x20 guess: list array element, list head init or destroy */
void nw4r_snd_WsdPlayerList_ctor(void *arg0) {
    void *temp_r4;

    temp_r4 = arg0 + 4;
    M2C_FIELD(arg0, void **, 4) = NULL;
    M2C_FIELD(arg0, void **, 8) = NULL;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, void **, 4) = temp_r4;
    M2C_FIELD(arg0, void **, 8) = temp_r4;
}

/* 80208C64 size 0x58 guess: list array element, list head init or destroy */
s32 nw4r_snd_WsdPlayerList_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q44nw4r2ut6detail12LinkListImplFv((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
