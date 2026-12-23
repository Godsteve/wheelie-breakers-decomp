/* game/story/story_scriptdata.c  0x800A29F4-0x800A2A58. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

ScriptBgInfo *ScriptData_GetBgInfo(u8 id);
ScriptBgInfo *ScriptData_GetBgSolidInfo(u8 id);
void *ScriptData_GetChrInfo(u32 id);
extern ScriptBgInfo sScriptBgInfo[];
extern ScriptBgInfo sScriptBgSolidInfo[];
extern u8 sScriptChrInfo[][0x6C];

/* 800A29F4 size 0x24 proven: 802693E8 + id*0x6C, id < 22 */
/* Returns the description of a story character (0 to 21), or NULL. */
void *ScriptData_GetChrInfo(u32 id) {
    if (id >= 22) {
        return NULL;
    }
    return sScriptChrInfo[id];
}

/* 800A2A18 size 0x20 proven: 80269CC8 + id*8 */
/* Returns the description of a story background (0 to 13), or NULL. */
ScriptBgInfo *ScriptData_GetBgInfo(u8 id) {
    if (id >= 14) {
        return NULL;
    }
    return &sScriptBgInfo[id];
}

/* 800A2A38 size 0x20 proven: 80269D38 + id*8 */
/* Returns the description of the hologram version of a story background (0 to 13), or NULL. */
ScriptBgInfo *ScriptData_GetBgSolidInfo(u8 id) {
    if (id >= 14) {
        return NULL;
    }
    return &sScriptBgSolidInfo[id];
}
