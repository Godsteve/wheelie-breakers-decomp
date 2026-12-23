void StoryScript_Draw(void *script);

typedef struct StoryScriptTaskView {
    u8 unk0[0x18];
    s32 state;      /* 0x18 2: script is running */
    u8 unk1C[0xCA7C];
    void *script;   /* 0xCA98 */
} StoryScriptTaskView;

/* Draws the story scene. There is only something to draw while the script plays (state 2). */
s32 CStoryScriptTask_Draw(StoryScriptTaskView *self) {
    switch (self->state) {
    case 2:
        StoryScript_Draw(self->script);
        break;
    case 0:
        break;
    }
    return 0;
}
