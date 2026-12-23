/* lib/libs/revoex_mp_mp_member_part3.c  0x801F373C-0x801F37B4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 MP_DisconnectMember(u32 aid, s32 timedOut, s32 force);
s32 MP_DisconnectMemberA(u16 aid);
u32 MP_IsMemberTimedOut(s32 arg0, s32 arg1);
void MP_UpdateMemberTick(s32 arg0);
extern s32 MP_Work;
s32 OSGetTick(void);
s32 fn_801F37A8(u16 aid);

/* 801F373C size 0x40 likely: stores OSGetTick */
void MP_UpdateMemberTick(s32 arg0) {
    M2C_FIELD((MP_Work + 0x10000 + (arg0 * 4)), s32 *, -0x2600) = OSGetTick();
}

/* 801F377C size 0x20 guess: sign of tick difference */
u32 MP_IsMemberTimedOut(s32 arg0, s32 arg1) {
    return (u32) (M2C_FIELD((MP_Work + 0x10000 + (arg0 * 4)), s32 *, -0x2600) - arg1) >> 0x1FU;
}

/* 801F379C size 0xC guess: MP_DisconnectMember(1, 0) wrapper */
/* Disconnects a console with the "timed out" reason. Its list entry is only removed when the driver rejects the
 * request. */
s32 MP_DisconnectMemberA(u16 aid) {
    return MP_DisconnectMember(aid, 1, 0);
}

/* 801F37A8 size 0xC none:  */
/* Disconnects a console with the "timed out" reason and always removes its list entry. */
s32 fn_801F37A8(u16 aid) {
    return MP_DisconnectMember(aid, 1, 1);
}
