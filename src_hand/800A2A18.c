extern ScriptBgInfo sScriptBgInfo[];

/* Returns the description of a story background (0 to 13), or NULL. */
ScriptBgInfo *ScriptData_GetBgInfo(u8 id) {
    if (id >= 14) {
        return NULL;
    }
    return &sScriptBgInfo[id];
}
