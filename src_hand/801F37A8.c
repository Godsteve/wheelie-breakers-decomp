s32 MP_DisconnectMember(u32 aid, s32 timedOut, s32 force);

/* Disconnects a console with the "timed out" reason and always removes its list entry. */
s32 fn_801F37A8(u16 aid) {
    return MP_DisconnectMember(aid, 1, 1);
}
