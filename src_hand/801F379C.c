s32 MP_DisconnectMember(u32 aid, s32 timedOut, s32 force);

/* Disconnects a console with the "timed out" reason. Its list entry is only removed when the driver rejects the
 * request. */
s32 MP_DisconnectMemberA(u16 aid) {
    return MP_DisconnectMember(aid, 1, 0);
}
