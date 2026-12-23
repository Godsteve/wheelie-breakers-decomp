extern char lbl_80254430[];
typedef struct ScriptTextCmd {
    u8 op;
    u8 unk1[3];
    s32 args[3]; /* 0x4 */
} ScriptTextCmd;

void *CTextPaneSet_FindPane(void *textData, const char *name);
void ScriptTextLine_Set(ScriptTextLine *line, void *pane, s32 text, s32 textSub, s32 textNo, s32 r, s32 g, s32 b, f32 width, s32 alpha, s32 typing);

/* Story command: sets the second extra text line, in black, 640 wide. The three arguments are the numbers of
 * the text. */
s32 StoryScript_OpSetText1(StoryScript *self, ScriptTextCmd *cmd) {
    ScriptTextLine_Set(&self->textLines[1], CTextPaneSet_FindPane(self->textData, lbl_80254430 + 0x13), cmd->args[0], cmd->args[1],
                       cmd->args[2], 0, 0, 0, 640.0f, 255, 0);
    return 1;
}
