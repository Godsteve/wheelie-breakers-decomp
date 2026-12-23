/* story command with the number of a background */
typedef struct ScriptBgCmd {
    u8 op;
    u8 unk1;
    u8 id; /* 0x2 */
} ScriptBgCmd;
void *memset(void *dst, s32 value, u32 size);
void Model_SetAlpha(void *model, s32 alpha);
void CScriptObjBase_SetPos(void *self, StoryVec3 *pos);
#pragma cplusplus on
extern "C" {
/* Story command 0x0C: shows the hologram version (Solid Vision, bgSolids) of a background, or the normal one if
 * there is no such version. All others are hidden. Always returns 1.
 * Not finished: the command and the loop counter are in each other's registers (r30 and r29). */
s32 StoryScript_OpShowBgSolid(StoryScript *self, ScriptBgCmd *cmd) {
    /* A wrong number is ignored. */
    if (cmd->id >= 14) {
        return 1;
    }
    memset(self->curBg, 0, sizeof(self->curBg));
    for (s32 i = 0; i < 14; i++) {
        /* Hide both versions and make them solid again (alpha 255), in case they were faded. */
        if (((CScriptObjBase *)self->bgs[i]) != NULL) {
            ((CScriptObjBase *)self->bgs[i])->visible = 0;
            Model_SetAlpha(((CScriptObjBase *)self->bgs[i])->model, 255);
        }
        if (((CScriptObjBase *)self->bgSolids[i]) != NULL) {
            ((CScriptObjBase *)self->bgSolids[i])->visible = 0;
            Model_SetAlpha(((CScriptObjBase *)self->bgSolids[i])->model, 255);
        }
        /* The wanted one is put in its place, shown and remembered. */
        if (i == cmd->id) {
            if (((CScriptObjBase *)self->bgSolids[i]) != NULL) {
                CScriptObjBase_SetPos(((CScriptObjBase *)self->bgSolids[i]), &self->bgPos);
                ((CScriptObjBase *)self->bgSolids[i])->visible = 1;
                self->curBg[0] = ((CScriptObjBase *)self->bgSolids[i]);
            } else if (((CScriptObjBase *)self->bgs[i]) != NULL) {
                CScriptObjBase_SetPos(((CScriptObjBase *)self->bgs[i]), &self->bgPos);
                ((CScriptObjBase *)self->bgs[i])->visible = 1;
                self->curBg[0] = ((CScriptObjBase *)self->bgs[i]);
            }
        }
    }
    return 1;
}
}
#pragma cplusplus reset
