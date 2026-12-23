/* Decides whether the user of a Bluetooth serial port may send more data. Returns 0 when nothing has changed,
 * 0x10000 when sending must stop, and 0x30000 when it may go on. */
s32 port_flow_control_user(void *serialPort) {
    void *channel;
    u8 mustStop;

    mustStop = 0;
    /* stop when the other side asked for it (+0x24), there is no ready connection, or more than 8000 bytes or 16 buffers are waiting */
    if (((s32) M2C_FIELD(serialPort, u8 *, 0x24) != 0) || (channel = M2C_FIELD(serialPort, void **, 0x6C), ((channel == NULL) != 0)) || ((s32) M2C_FIELD(channel, u8 *, 0x71) == 0) || ((u32) M2C_FIELD(serialPort, u32 *, 0x28) > 0x1F40U) || ((u16) M2C_FIELD(serialPort, u16 *, 0x20) > 0x10U)) {
        mustStop = 1;
    }
    /* +0x25 is the answer from last time */
    if ((u8) M2C_FIELD(serialPort, u8 *, 0x25) == mustStop) {
        return 0;
    }
    M2C_FIELD(serialPort, u8 *, 0x25) = mustStop;
    if ((s32) mustStop != 0) {
        return 0x10000;
    }
    return 0x30000;
}
