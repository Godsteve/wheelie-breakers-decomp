#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

u32 *Bpc_LoadScalarKeyCurve(BpcTrackDef *def, u32 *data);

/* a key curve, then a random range */
u32 *Bpc_LoadScalarRandomKeyCurve(BpcTrackDef *def, u32 *data) {
    f32 *values;

    data = Bpc_LoadScalarKeyCurve(def, data);
    if (data == NULL) {
        return data;
    }
    if ((u32) def->u.keyed.count < 2) {
        return SKIP(data, 0x20);
    }
    values = (f32 *) data;
    def->valueRange.x = Bpc_ReadF32(values[0]);
    def->valueRange.y = Bpc_ReadF32(values[1]);
    def->valueRange.z = Bpc_ReadF32(values[2]);
    def->valueRange.w = Bpc_ReadF32(values[3]);
    def->velocityRange.x = Bpc_ReadF32(values[4]);
    def->velocityRange.y = Bpc_ReadF32(values[5]);
    def->velocityRange.z = Bpc_ReadF32(values[6]);
    def->velocityRange.w = Bpc_ReadF32(values[7]);
    return SKIP(data, 0x20);
}
