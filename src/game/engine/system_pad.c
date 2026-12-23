/* game/engine/system_pad.c  0x80019F1C-0x80019F90. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Pad_ConnectCallback(Pad *self, s32 arg1);
void Pad_Create(void);
void Pad_ExtensionCallback(Pad *self, s32 arg1);
void Pad_GameDataCallback(Pad *self, s32 arg1);
void Pad_OnConnect(Pad *self, s32 arg1, s32 arg2);
void Pad_OnExtension(Pad *self, s32 arg1, s32 arg2);
extern Pad *g_padManager;
s32 operator_new(s32 arg0, s32 arg1);

/* 80019F1C size 0x14 proven: registered with WPADSetExtensionCallback */
void Pad_ExtensionCallback(Pad *self, s32 arg1) {
    Pad_OnExtension(g_padManager, (s32) self, arg1);
}

/* 80019F30 size 0x14 proven: registered with WPADSetConnectCallback */
void Pad_ConnectCallback(Pad *self, s32 arg1) {
    Pad_OnConnect(g_padManager, (s32) self, arg1);
}

/* 80019F44 size 0x14 proven: passed to WPADReadGameData/WriteGameData, stores the result */
#define g_padManager (*(s32 *)&g_padManager)
void Pad_GameDataCallback(Pad *self, s32 arg1) {
    M2C_FIELD((g_padManager + ((s32) self * 4)), s32 *, 0x278) = arg1;
}
#undef g_padManager

/* 80019F58 size 0x38 proven: allocates singleton 803B1EB8 */
#define g_padManager (*(s32 *)&g_padManager)
void Pad_Create(void) {
    if ((s32) g_padManager == 0) {
        g_padManager = operator_new(0x3F90, 0);
    }
}
#undef g_padManager
