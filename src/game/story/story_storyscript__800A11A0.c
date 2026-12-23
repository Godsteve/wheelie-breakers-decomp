/* game/story/story_storyscript__800A11A0.c: StoryScript_OpLoadBg. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A11A0 size 0x184 proven: op 01; Request(id,1), creates CScriptBg and CScriptBgSolid */
#include "wb/story.h"

typedef struct ScriptLoadCmd {
    u8 op;
    u8 unk1;
    u8 id; /* 0x2 */
} ScriptLoadCmd;

s32 ScriptResource_Request(ScriptResource *self, u32 id, s32 kind);
u32 ScriptResource_IsLoaded(ScriptResource *self, u8 id, s32 kind);
void *ScriptResource_GetBgData(ScriptResource *self, u8 id);
void *ScriptResource_GetBgSolidData(ScriptResource *self, u8 id);
ScriptBgInfo *ScriptData_GetBgInfo(u8 id);
ScriptBgInfo *ScriptData_GetBgSolidInfo(u8 id);
CScriptObjBase *CScriptBg_Create(void *data, void *name, u8 isLast);
CScriptObjBase *CScriptBgSolid_Create(void *data, void *name);
void CScriptObjBase_SetPos(CScriptObjBase *self, StoryVec3 *pos);

/* Story command: loads a background and, if there is one, its hologram version. Step 0 asks for the files, step
 * 1 waits for both and creates the objects. */
s32 StoryScript_OpLoadBg(StoryScript *self, ScriptLoadCmd *cmd) {
    ScriptBgInfo *info;
    s32 isLast;
    CScriptObjBase *bg;
    CScriptObjBase *solid;

    switch (self->cmdStep) {
    case 0:
        ScriptResource_Request(self->resource, cmd->id, 1);
        self->cmdStep = 1;
        break;
    case 1:
        if (ScriptResource_IsLoaded(self->resource, cmd->id, 1) == 0) {
            return 0;
        }
        if (ScriptResource_IsLoaded(self->resource, cmd->id, 2) == 0) {
            return 0;
        }
        info = ScriptData_GetBgInfo(cmd->id);
        isLast = 0;
        /* Only the last background has a moving texture. */
        if (cmd->id == 13) {
            isLast = 1;
        }
        bg = CScriptBg_Create(ScriptResource_GetBgData(self->resource, cmd->id), info->name, isLast);
        if (bg != NULL) {
            CScriptObjBase_SetPos(bg, &self->bgInitPos);
            self->bgs[cmd->id] = bg;
        }
        /* The hologram version is optional. */
        info = ScriptData_GetBgSolidInfo(cmd->id);
        if (info->file != NULL && ScriptResource_GetBgSolidData(self->resource, cmd->id) != NULL) {
            solid = CScriptBgSolid_Create(ScriptResource_GetBgSolidData(self->resource, cmd->id), info->name);
            if (solid != NULL) {
                CScriptObjBase_SetPos(solid, &self->bgInitPos);
                self->bgSolids[cmd->id] = solid;
            }
        }
        return 1;
    }
    return 0;
}
