extern void *lbl_80260BD8[3];
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtableIndex;
    void *func;
} MemberFuncPtr;
extern MemberFuncPtr sStoryScriptOpTable[26];

/* Fills in one entry of the command table at program start: the function for command 13. */
void StoryScript_InitOpTable(void) {
    sStoryScriptOpTable[13] = *(MemberFuncPtr *)lbl_80260BD8;
}
