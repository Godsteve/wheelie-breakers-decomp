extern u8 sScriptChrInfo[][0x6C];

/* Returns the description of a story character (0 to 21), or NULL. */
void *ScriptData_GetChrInfo(u32 id) {
    if (id >= 22) {
        return NULL;
    }
    return sScriptChrInfo[id];
}
