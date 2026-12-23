void Connect__Q210homebutton9RemoteSpkFl(HBMRemoteSpk *self, s32 chan);

/* Connects the speaker of this controller to the remote speaker player. */
void connect__Q210homebutton10ControllerFv(HBMController *self) {
    Connect__Q210homebutton9RemoteSpkFl(self->speaker, self->chan);
}
