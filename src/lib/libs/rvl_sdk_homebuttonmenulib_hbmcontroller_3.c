/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3.c  0x801C58A4-0x801C58C0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void Connect__Q210homebutton9RemoteSpkFl(HBMRemoteSpk *self, s32 chan);
void connect__Q210homebutton10ControllerFv(HBMController *self);
void disconnect__Q210homebutton10ControllerFv(void);
void setSpeakerVol__Q210homebutton10ControllerFf(void *arg0, f32 farg0);

/* 801C58A4 size 0x10 likely: position in the library object order, behaviour and call structure */
/* Connects the speaker of this controller to the remote speaker player. */
void connect__Q210homebutton10ControllerFv(HBMController *self) {
    Connect__Q210homebutton9RemoteSpkFl(self->speaker, self->chan);
}

/* 801C58B4 size 0x4 likely: empty */
void disconnect__Q210homebutton10ControllerFv(void) {

}

/* 801C58B8 size 0x8 likely: position in the library object order, behaviour and call structure */
void setSpeakerVol__Q210homebutton10ControllerFf(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 4) = farg0;
}
