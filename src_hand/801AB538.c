void *port_find_mcb_dlci_port();
M2C_UNK rfc_port_timer_start(void *, M2C_UNK);
M2C_UNK rfc_send_pn(void *, s32, M2C_UNK, s32, M2C_UNK, u8);

/* Asks the other device to agree on the settings of a Bluetooth serial port. When both sides count free
 * buffers, up to 7 of them are offered at the start. After that a timer of 60 seconds runs. */
void RFCOMM_ParNegReq(void *channel, s32 dlci, s32 mtu) {
    M2C_UNK convergenceLayer;
    u16 maxCredits;
    u16 startCredits;
    u8 flowKind;
    u8 usedFlowKind;
    u8 credits;
    void *serialPort;

    serialPort = port_find_mcb_dlci_port();
    /* the connection (state at +0x6C) must be ready */
    if ((u8) M2C_FIELD(channel, u8 *, 0x6C) != 5) {
        M2C_FIELD(serialPort, s8 *, 0xE) = 0xD;
        return;
    }
    flowKind = M2C_FIELD(channel, u8 *, 0x72);
    /* kind of flow control; 0 is not decided yet and is tried as 2, counting buffers */
    usedFlowKind = ((s32) flowKind != 0) ? flowKind : 2;
    if (usedFlowKind == 2) {
        maxCredits = M2C_FIELD(serialPort, u16 *, 0x9C);
        convergenceLayer = 0xF0;
        startCredits = (maxCredits < 7U) ? maxCredits : 7;
        credits = (u8) startCredits;
        M2C_FIELD(serialPort, s16 *, 0x9A) = (s16) credits;
    } else {
        convergenceLayer = 0;
        credits = 0;
    }
    /* remember that an answer is expected */
    M2C_FIELD(serialPort, u8 *, 0x69) = (u8) (M2C_FIELD(serialPort, u8 *, 0x69) | 1);
    rfc_send_pn(channel, dlci, 1, mtu, convergenceLayer, credits);
    rfc_port_timer_start(serialPort, 0x3C);
}
