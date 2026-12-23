/* game/engine/system_pad__8001B0F8.c: Pad_GetAccel. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001B0F8 size 0xA4 proven: copies KPAD acc vector */
#include "wb/engine.h"

typedef struct PadManagerA { struct { u8 a[0x18]; Vec3f acc; u8 b[0x6C]; } pads[4]; } PadManagerA;
s32 Pad_HasFeature(PadManager *self, s32 index, s32 feature);

/* Gives the acceleration measured by the remote, or zero when the pad does not deliver it. */
void Pad_GetAccel(Vec3f *out, PadManager *self, s32 index) {
    Vec3f acc;

    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (index >= 0 && index < 4) {
        /* Feature 0x102 = motion data of the remote. */
        if (Pad_HasFeature(self, index, 0x102)) {
            acc.x = self->pads[index].acc.x;
            acc.y = self->pads[index].acc.y;
            acc.z = self->pads[index].acc.z;
            out->x = acc.x;
            out->y = acc.y;
            out->z = acc.z;
        }
    }
}
