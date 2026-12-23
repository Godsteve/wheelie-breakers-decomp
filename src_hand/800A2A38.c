extern ScriptBgInfo sScriptBgSolidInfo[];

/* Returns the description of the hologram version of a story background (0 to 13), or NULL. */
ScriptBgInfo *ScriptData_GetBgSolidInfo(u8 id) {
    if (id >= 14) {
        return NULL;
    }
    return &sScriptBgSolidInfo[id];
}
