/* game/story/story_storyscript__800A10BC.c: StoryScript_OpLoadChr. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A10BC size 0xE4 proven: op 00; Request(id,0), creates CScriptChr when loaded */
#include "wb/story.h"

typedef struct ScriptLoadCmd {
    u8 op;
    u8 unk1;
    u8 id; /* 0x2 */
} ScriptLoadCmd;

s32 ScriptResource_Request(ScriptResource *self, u32 id, s32 kind);
u32 ScriptResource_IsLoaded(ScriptResource *self, u8 id, s32 kind);
void *ScriptResource_GetChrData(ScriptResource *self, u8 id);
void **ScriptData_GetChrInfo(u32 id);
CScriptObjBase *CScriptChr_Create(void **info, void *data, void *name);
void CScriptObjBase_SetPos(CScriptObjBase *self, StoryVec3 *pos);

/* Story command: loads a character. Step 0 asks for the file, step 1 waits for it and creates the character,
 * still hidden, in the centre. */
s32 StoryScript_OpLoadChr(StoryScript *self, ScriptLoadCmd *cmd) {
    void **info;
    CScriptObjBase *chr;

    switch (self->cmdStep) {
    case 0:
        ScriptResource_Request(self->resource, cmd->id, 0);
        self->cmdStep = 1;
        break;
    case 1:
        if (ScriptResource_IsLoaded(self->resource, cmd->id, 0) == 1) {
            info = ScriptData_GetChrInfo(cmd->id);
            chr = CScriptChr_Create(info, ScriptResource_GetChrData(self->resource, cmd->id), *info);
            if (chr != NULL) {
                CScriptObjBase_SetPos(chr, &self->slotCenter);
                self->chrs[cmd->id] = chr;
            }
            return 1;
        }
        break;
    }
    return 0;
}
