#pragma cplusplus on
#ifndef SCRIPTOBJ_CLASS
#define SCRIPTOBJ_CLASS
class ScriptObj {
public:
    virtual void init(); /* 0x08 */
    virtual void term(); /* 0x0C */
    virtual void draw(); /* 0x10 */
};
#endif
extern "C" {
void ScriptTextLine_Draw(ScriptTextLine *line);

/* Draws the story scene: characters, up to two backgrounds, the message window and the two extra text lines. */
void StoryScript_Draw(StoryScript *self) {
    s32 i;

    for (i = 0; i < 22; i++) {
        if (self->chrs[i] != NULL) {
            ((ScriptObj *)self->chrs[i])->draw();
        }
    }
    for (i = 0; i < 2; i++) {
        if (self->curBg[i] != NULL) {
            ((ScriptObj *)self->curBg[i])->draw();
        }
    }
    ((ScriptObj *)self->window)->draw();
    for (i = 0; i < 2; i++) {
        ScriptTextLine_Draw(&self->textLines[i]);
    }
}
}
#pragma cplusplus reset
