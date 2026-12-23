void Pad_GameDataCallback(s32 channel, s32 result);
s32 WPADReadGameData(s32 channel, void *buffer, u16 size, u32 offset, void (*callback)(s32, s32));

/* Starts reading data that was stored inside a Wii Remote. Returns 0 when the read has started, otherwise an
 * error code. The callback stores the result when it is done. */
s32 Pad_ReadGameData(PadManager *self, s32 index, void *buffer, u16 size) {
    s32 result;

    self->gameDataError[index] = 1;
    /* State 2 = reading, 5 = finished. */
    self->gameDataState[index] = 2;
    self->gameDataRetry[index] = 0;
    self->gameDataResult[index] = 1;
    result = WPADReadGameData(index, buffer, size, 0, Pad_GameDataCallback);
    if (result != 0) {
        self->gameDataError[index] = result;
        self->gameDataState[index] = 5;
    }
    /* Kept for Pad_Update, which starts a failed read again. */
    self->gameDataBuffer[index] = buffer;
    self->gameDataSize[index] = size;
    return result;
}
