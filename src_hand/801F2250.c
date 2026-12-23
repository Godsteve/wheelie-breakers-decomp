#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 WD_DisAssoc(MACAddress *macAddress);

/* Ends the connection to one DS. Translates the parameter error of the driver to the one of this library; other
 * results stay as they are. */
s32 MPiDisAssoc(MACAddress *macAddress) {
    s32 result = WD_DisAssoc(macAddress);

    return result == WD_RESULT_ILLEGAL_PARAMETER ? MP_RESULT_ILLEGAL_PARAMETER : result;
}
