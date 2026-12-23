enum { REMOTE_SPEAKER_OFF = 1 };

s32 WPADControlSpeaker(s32 chan, u32 command, void *callback);
void *WPADSetConnectCallback(s32 chan, void *callback);
void *WPADSetExtensionCallback(s32 chan, void *callback);

/* Turns the speaker of the controller off and gives the connect and extension callbacks back to the game. */
void clearCallback__Q210homebutton10ControllerFv(HBMController *self) {
    WPADControlSpeaker(self->chan, REMOTE_SPEAKER_OFF, NULL);
    WPADSetConnectCallback(self->chan, self->old_connect_cb);
    self->old_connect_cb = NULL;
    WPADSetExtensionCallback(self->chan, self->old_ext_cb);
    self->old_ext_cb = NULL;
}
