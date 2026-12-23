typedef struct ScriptSeCmd {
    u8 op;
    u8 unk1[3];
    s32 soundId; /* 0x4 */
    s32 delay;   /* 0x8 */
} ScriptSeCmd;

/* Story command: plays a sound after a delay, without holding up the script. The list has room for 16 sounds. */
s32 StoryScript_OpQueueSe(StoryScript *self, ScriptSeCmd *cmd) {
    ScriptSeEntry *entry;
    s32 i;

    /* No sound. This returns 0, so the command would be called again and again. */
    if (cmd->soundId == -1) {
        return 0;
    }
    entry = self->seQueue;
    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            entry->active = 1;
            entry->soundId = cmd->soundId;
            entry->delay = cmd->delay;
            break;
        }
    }
    return 1;
}
