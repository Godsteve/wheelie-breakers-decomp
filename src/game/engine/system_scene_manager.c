/* game/engine/system_scene_manager.c  0x8001C808-0x8001C854. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void SceneManager_Create(void);
extern s32 g_sceneManager;
s32 operator_new(s32 arg0, s32 arg1);

/* 8001C808 size 0x4C proven: allocates singleton 803B1EC0 */
void SceneManager_Create(void) {
    s32 temp_r3;

    if ((s32) g_sceneManager == 0) {
        temp_r3 = operator_new(0x40, 0);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s32 *, 0) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x28) = 0;
        }
        g_sceneManager = temp_r3;
    }
}
